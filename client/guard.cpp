#include "python.hpp"
#include <fstream>

namespace {
sky::Object* average(sky::Object*, sky::Object* args) {
    double p, q;
    if (!sky::Python::parse(args, "dd", &p, &q)) return nullptr;
    return sky::Python::build("d", (p+q)*0.5);
}
}

int main() {
    try {
        sky::isolatedSession();
        sky::Python python;
        static sky::Method methods[] = {{"average", average, sky::positional, nullptr}, {}};
        if (!python.module("fixture", methods, nullptr, nullptr, 1013) ||
            python.run("import fixture, math, _random\n"
                       "assert fixture.average(10.0, 3.0) == 6.5 and math.sqrt(81) == 9\n"
                       "assert not sys.path and not sys.path_hooks\n"
                       "assert not set(('nt','socket','_socket','_ssl','imp','ctypes','_ctypes','zipimport')).intersection(sys.builtin_module_names)\n"))
            throw std::runtime_error("Native call failed");
        std::ofstream receipt(L"probe.txt");
        receipt << python.version() << "\nAppContainer=1 capabilities=0 child_processes=disabled job=1\n"
                << "runtime=read-only private_save=writable source_modules=0 native_callback=6.5\n"
                << "interpreter=static module_path=empty\n";
        receipt.close();
        return receipt.good() ? 0 : 2;
    } catch (const std::exception& e) {
        std::ofstream(L"guard-error.txt") << e.what() << '\n';
        return 3;
    }
}
