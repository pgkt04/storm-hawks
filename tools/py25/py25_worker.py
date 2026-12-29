# Runs inside the operator's CPython 2.5 (and only parses on 3.x for transport controls).
# Builtin modules only. The source text is compiled, never executed.
import sys

sys.path[:] = []


def hexed(s):
    return ''.join(['%02x' % ord(c) for c in s])


def probe():
    import marshal
    try:
        import imp
        magic = hexed(imp.get_magic())
    except ImportError:
        magic = 'absent'
    loaded = [n for n, m in sys.modules.items() if n != '__main__' and getattr(m, '__file__', None)]
    loaded.sort()
    banned = [n for n in ('_socket', 'socket', '_ssl', 'ctypes', '_ctypes', 'subprocess', 'site') if n in sys.modules]
    for k, v in (
        ('version', '%d.%d.%d' % tuple(sys.version_info[:3])),
        ('release', sys.version_info[3]),
        ('build', getattr(sys, 'subversion', ('absent',))[0]),
        ('magic', magic),
        ('marshal', marshal.version),
        ('debug', __debug__),
        ('maxunicode', sys.maxunicode),
        ('byteorder', sys.byteorder),
        ('file_modules', ','.join(loaded)),
        ('banned', ','.join(banned)),
    ):
        sys.stdout.write('%s=%s\n' % (k, v))


def build(source, target, filename):
    import marshal
    f = open(source, 'rb')
    text = f.read()
    f.close()
    try:
        code = compile(text, filename, 'exec', 0, 1)
    except SyntaxError:
        e = sys.exc_info()[1]
        sys.stdout.write('status=syntax_error\nline=%s\n' % (e.lineno or 0))
        return
    data = marshal.dumps(code)
    f = open(target, 'wb')
    f.write(data)
    f.close()
    sys.stdout.write('status=compiled\nbytes=%d\n' % len(data))


probe()
if sys.argv[1] == 'compile':
    build(*sys.argv[2:])
sys.stdout.write('end=1\n')
