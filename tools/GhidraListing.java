import java.io.ByteArrayOutputStream;
import java.io.BufferedWriter;
import java.io.IOException;
import java.io.OutputStream;
import java.io.OutputStreamWriter;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.StandardOpenOption;
import java.util.Map;
import java.util.TreeMap;
import java.util.Locale;
import java.util.zip.Deflater;
import java.util.zip.GZIPOutputStream;

import ghidra.program.model.address.AddressSpace;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.Program;
import ghidra.program.model.pcode.PcodeOp;
import ghidra.program.model.pcode.Varnode;

/** Read-only Ghidra listing transport. One JSON array per instruction; one gzip member per address band. */
public final class GhidraListing {
    private static final int BAND_BYTES = 1 << 16;
    private static final int BUFFER = 1 << 17;
    private final Program program;
    private final StringBuilder line = new StringBuilder(1024);
    private final Map<Long, String> registers = new TreeMap<>();
    private final ByteArrayOutputStream widths = new ByteArrayOutputStream();
    private long instructions, bytes, operations, empty;

    private GhidraListing(Program program) {
        this.program = program;
    }

    private static final class Segment extends GZIPOutputStream {
        Segment(OutputStream stream) throws IOException {
            super(stream, BUFFER);
            def.setLevel(Deflater.BEST_SPEED);
        }
    }

    private void label(String value) {
        // Only language and P-Code identifiers, never user-assigned program names.
        line.append('"');
        for (int i = 0; i < value.length(); ++i) {
            char c = value.charAt(i);
            if (c < ' ' || c > '~') throw new IllegalArgumentException("invalid identifier");
            if (c == '"' || c == '\\') line.append('\\');
            line.append(c);
        }
        line.append('"');
    }

    private void node(Varnode var) {
        if (var == null) {
            line.append("null");
            return;
        }
        line.append('[');
        label(var.getAddress().getAddressSpace().getName());
        long offset = var.getOffset();
        if (var.isRegister()) {
            long key = (offset << 16) | var.getSize();
            registers.computeIfAbsent(key, k -> {
                var reg = program.getLanguage().getRegister(var.getAddress(), var.getSize());
                return reg == null ? "" : reg.getName();
            });
        }
        line.append(',');
        if (offset >= 0) line.append(offset);
        else line.append(Long.toUnsignedString(offset));
        line.append(',').append(var.getSize()).append(']');
    }

    private void instruction(Instruction insn, BufferedWriter dest) throws IOException {
        var ops = insn.getPcode();
        line.setLength(0);
        line.append('[').append(insn.getAddress().getOffset()).append(',').append(insn.getLength()).append(',');
        label(insn.getMnemonicString());
        line.append(",[");
        for (int j = 0; j < ops.length; ++j) {
            PcodeOp op = ops[j];
            if (j != 0) line.append(',');
            line.append('[');
            label(op.getMnemonic());
            line.append(',');
            node(op.getOutput());
            line.append(",[");
            for (int k = 0; k < op.getNumInputs(); ++k) {
                if (k != 0) line.append(',');
                var v = op.getInput(k);
                if (k == 0 && (op.getOpcode() == PcodeOp.LOAD || op.getOpcode() == PcodeOp.STORE)) {
                    AddressSpace space = program.getAddressFactory().getAddressSpace((int) v.getOffset());
                    if (!v.isConstant() || space == null || v.getSize() <= 0 || v.getSize() > Long.BYTES)
                        throw new IllegalStateException("invalid memory-space operand");
                    widths.write(v.getSize());
                    line.append("[\"space\",");
                    label(space.getName());
                    line.append(",0]");
                } else {
                    node(v);
                }
            }
            line.append("]]");
        }
        line.append("]]\n");
        dest.append(line);
        ++instructions;
        bytes += insn.getLength();
        operations += ops.length;
        if (ops.length == 0) ++empty;
    }

    private long[] stream(Path path, long start, long limit) throws Exception {
        var space = program.getAddressFactory().getDefaultAddressSpace();
        var it = program.getListing().getInstructions(space.getAddress(start), true);
        long previousEnd = start;
        long totalBands = 0;
        var index = path.resolveSibling(path.getFileName() + ".tsv");
        try (var idx = Files.newBufferedWriter(index, StandardCharsets.US_ASCII, StandardOpenOption.CREATE_NEW);
             var sizes = Files.newOutputStream(path.resolveSibling(path.getFileName() + ".widths"), StandardOpenOption.CREATE_NEW);
             var out = Files.newOutputStream(path, StandardOpenOption.CREATE_NEW)) {
            idx.write("band_va\tfile_offset\tcompressed_bytes\tinstructions\tdecoded_bytes\tops\tempty_ops\twidths_offset\twidths_bytes\n");
            long sizeOffset = 0;
            Instruction next = it.hasNext() ? it.next() : null;
            while (next != null && next.getAddress().getOffset() < limit) {
                long band = next.getAddress().getOffset() & -((long) BAND_BYTES);
                long offset = Files.size(path);
                long count0 = instructions, bytes0 = bytes, ops0 = operations, empty0 = empty;
                // Each member must finish independently without closing the shared file.
                var sink = new java.io.FilterOutputStream(out) {
                    @Override public void write(byte[] b, int off, int n) throws IOException { out.write(b, off, n); }
                    @Override public void close() throws IOException { out.flush(); }
                };
                try (var dest = new BufferedWriter(new OutputStreamWriter(new Segment(sink), StandardCharsets.US_ASCII), BUFFER)) {
                    do {
                        previousEnd = validate(next, previousEnd, limit);
                        instruction(next, dest);
                        next = it.hasNext() ? it.next() : null;
                    } while (next != null && next.getAddress().getOffset() < Math.min(limit, band + BAND_BYTES));
                }
                idx.write(String.format(Locale.ROOT, "0x%08x\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d%n", band, offset,
                    Files.size(path) - offset, instructions - count0, bytes - bytes0, operations - ops0, empty - empty0,
                    sizeOffset, widths.size()));
                widths.writeTo(sizes);
                sizeOffset += widths.size();
                widths.reset();
                totalBands++;
            }
        }
        if (instructions == 0) throw new IllegalArgumentException("no listing instructions in range");
        try (var regs = Files.newBufferedWriter(path.resolveSibling(path.getFileName() + ".registers.tsv"),
                                                StandardCharsets.US_ASCII, StandardOpenOption.CREATE_NEW)) {
            regs.write("offset\tbytes\tname\n");
            for (var e : registers.entrySet()) {
                long k = e.getKey();
                regs.write(String.format(Locale.ROOT, "0x%x\t%d\t%s%n", k >>> 16, k & 65535, e.getValue()));
            }
        }
        return new long[] {instructions, bytes, operations, empty, totalBands};
    }

    private static long validate(Instruction i, long min, long limit) {
        long va = i.getAddress().getOffset();
        long end = va + i.getLength();
        if (va < min || end > limit || end <= va) throw new IllegalArgumentException("invalid instruction at " + i.getAddress());
        return end;
    }

    public static long[] write(Program program, String filename, String sha256, long start, long limit) throws Exception {
        if (!sha256.equals(program.getExecutableSHA256()) || !program.getLanguageID().toString().equals("x86:LE:32:default"))
            throw new IllegalArgumentException("wrong image or language");
        var block = program.getMemory().getBlock(".text");
        if (block == null || !block.isExecute() || start < block.getStart().getOffset() ||
            limit > block.getEnd().getOffset() + 1 || start >= limit) throw new IllegalArgumentException("invalid .text interval");
        return new GhidraListing(program).stream(Path.of(filename), start, limit);
    }
}
