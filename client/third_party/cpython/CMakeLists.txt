# CPython 2.5.2 interpreter core as a static library. See PROVENANCE.txt.
# Use from a parent that has C enabled: add_subdirectory(third_party/cpython),
# then link the PythonCore target. Configures on its own as well.
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    cmake_minimum_required(VERSION 3.20)
    project(PythonCore LANGUAGES C)
    set(CMAKE_MSVC_RUNTIME_LIBRARY MultiThreaded)
endif()
if(NOT MSVC OR NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "PythonCore uses the 32-bit MSVC configuration in PC/pyconfig.h")
endif()

# The vendored C is ANSI Win32 code: no parent definitions or options apply to it.
set_directory_properties(PROPERTIES COMPILE_DEFINITIONS "" COMPILE_OPTIONS "")

add_library(PythonCore STATIC
    skyrace_config.c
    Modules/_randommodule.c Modules/gcmodule.c Modules/getbuildinfo.c Modules/mathmodule.c
    Objects/abstract.c Objects/boolobject.c Objects/bufferobject.c Objects/cellobject.c
    Objects/classobject.c Objects/cobject.c Objects/codeobject.c Objects/complexobject.c
    Objects/descrobject.c Objects/dictobject.c Objects/enumobject.c Objects/exceptions.c
    Objects/fileobject.c Objects/floatobject.c Objects/frameobject.c Objects/funcobject.c
    Objects/genobject.c Objects/intobject.c Objects/iterobject.c Objects/listobject.c
    Objects/longobject.c Objects/methodobject.c Objects/moduleobject.c Objects/object.c
    Objects/obmalloc.c Objects/rangeobject.c Objects/setobject.c Objects/sliceobject.c
    Objects/stringobject.c Objects/structseq.c Objects/tupleobject.c Objects/typeobject.c
    Objects/unicodectype.c Objects/unicodeobject.c Objects/weakrefobject.c
    Parser/acceler.c Parser/bitset.c Parser/grammar1.c Parser/intrcheck.c Parser/listnode.c
    Parser/myreadline.c Parser/node.c Parser/parser.c Parser/parsetok.c Parser/tokenizer.c
    Python/Python-ast.c Python/asdl.c Python/ast.c Python/bltinmodule.c Python/ceval.c
    Python/codecs.c Python/compile.c Python/dynload_stub.c Python/errors.c Python/future.c
    Python/getargs.c Python/getcompiler.c Python/getcopyright.c Python/getmtime.c
    Python/getplatform.c Python/getversion.c Python/graminit.c Python/import.c Python/marshal.c
    Python/modsupport.c Python/mysnprintf.c Python/mystrtoul.c Python/pyarena.c Python/pyfpe.c
    Python/pystate.c Python/pystrtod.c Python/pythonrun.c Python/sigcheck.c
    Python/structmember.c Python/symtable.c Python/sysmodule.c Python/traceback.c)
target_include_directories(PythonCore SYSTEM PUBLIC Include PC)
# CharPrevA for the "mbcs" codec; everything else is kernel32 and the static CRT.
target_link_libraries(PythonCore PUBLIC user32)
# Py_NO_ENABLE_SHARED selects the static (non-DLL) declarations in Python.h.
target_compile_definitions(PythonCore PUBLIC Py_NO_ENABLE_SHARED PRIVATE Py_BUILD_CORE)
target_compile_definitions(PythonCore PRIVATE _CRT_SECURE_NO_WARNINGS _CRT_NONSTDC_NO_WARNINGS)
target_compile_options(PythonCore PRIVATE /W3 /MP)
# A fixed build stamp keeps the library reproducible and marks sys.version as this build.
set_source_files_properties(Modules/getbuildinfo.c PROPERTIES
    COMPILE_DEFINITIONS "DATE=\"SkyRace\";TIME=\"static\"")
