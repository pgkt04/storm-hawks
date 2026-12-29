cmake_minimum_required(VERSION 3.20)
project(skyrace_lift LANGUAGES CXX)
include(CTest)

add_library(lift INTERFACE)
target_compile_features(lift INTERFACE cxx_std_20)
target_include_directories(lift INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}")
if(MSVC)
    target_compile_options(lift INTERFACE /W4 /WX /fp:strict)
else()
    target_compile_options(lift INTERFACE -Wall -Wextra -Wpedantic -Werror -ffp-contract=off)
endif()

# CTest runs only synthetic fixtures. The recovered client is never a test.
if(BUILD_TESTING)
    foreach(case CheckedHost FlagSem FpArith FpCodec FpStack FpStatus FpVerify GuestRam GuestHeap HeapReview
                 IntOps PlatformGate ReviewInt ExtendedRound RoundWitness)
        add_executable(test_${case} "../../tests/lift/test_${case}.cpp")
        target_link_libraries(test_${case} PRIVATE lift)
        add_test(NAME ${case} COMMAND test_${case})
    endforeach()
    foreach(case WordOps Predicates ShiftOps FlagTrack OpProof CallPolicy CallReview BranchCases GuestBoundary Machine)
        add_executable(test_${case} "../../tests/lift/integer/test_${case}.cpp")
        target_include_directories(test_${case} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/integer")
        target_link_libraries(test_${case} PRIVATE lift)
        add_test(NAME ${case} COMMAND test_${case})
    endforeach()
    foreach(case GprSse AtomicAbi ClockBoundary StringServices TextCalls VfsGate ReturnFrame HostAudit HostAudit_shift
                 InitOrder X87Codec LeadByteAscii InlineCold ImageHeaders FiniteX87 X87Review FrameFidelity
                 StartupC CommandGuard TlsShape RuntimeProof InitProof VirtualTime CoreCrt ShadowReview VfsReview
                 FlagPair CpuView PrecisionHost PrecisionHostCall ByteControl FrameIntegration
                 SseSingle SseCases ModeFlags SimdCompare DivideLane WinPaths Allocation StringStep CommandCrt
                 PathScope PathRules PathMirror FileOpen CarryOps FpMemory FpRegister
                 AnonMutex StreamGuard StreamReview FileFrame LdivBody FlagInspect ConditionWords
                 ExtendedHost ExtendedReview ControlGuard CompareX87 StatusWord FloatConvert IntegerRotate DoubleShift
                 HeapEnds LifetimeProof GprAudit VolatileGpr WideInteger ConditionalMove
                 DivideX87 IntegerStore SquareRoot RootReview ScaleWitness CursorAsset ClassWindow
                 WindowFlow CallbackPath WindowServices AppStrchr bounded_strchr ReceiptLife
                 PeriodModel TickSource LiveSlash MoveSecure VectorFrame
                 MixedX87 RoundX87 RoundShape LogLiterals PackedMove SingleString CarryRing
                 LockWord ScanSwap PackedMath TruncDouble TimeStamp CtorPair
                 IntervalCases IntervalProof AngleBounds AngleOracle TrigBounds TrigOracle
                 LogBounds LogOracle ScaleBinary TransHost TransShape
                 AbiFloat FloatReceipt RoundService ServiceRound
                 ArenaFamily FamilyProof CrtReserve ReserveProof
                 AliasStamp StampProof MutexTable TableProof CreateFrame CreateProof
                 MatrixWire WireProof MatrixBoundary MatrixReview JumpTargets CaseTargets
                 ExactProduct ProductBounds ProductFrame AliasProduct
                 SyncIssuer IssuerProof SyncFrame FrameCheck ThreadValue ThreadControl
                 NposPage SentinelGuard aligned_bits lane_control)
        if(case STREQUAL "GprSse")
            set(group integer)
        else()
            set(group whole)
        endif()
        add_executable(test_${case} "../../tests/lift/${group}/test_${case}.cpp")
        target_include_directories(test_${case} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/whole" "${CMAKE_CURRENT_SOURCE_DIR}/integer")
        target_link_libraries(test_${case} PRIVATE lift)
        add_test(NAME ${case} COMMAND test_${case})
    endforeach()
    target_sources(test_CommandGuard PRIVATE whole/program.cpp whole/loader.cpp)
    target_sources(test_FrameIntegration PRIVATE whole/program.cpp)
    target_sources(test_PathMirror PRIVATE whole/service.cpp whole/loader.cpp whole/program.cpp)
    foreach(case PrecisionHostCall Allocation PathScope PathRules LdivBody ScaleWitness AppStrchr LiveSlash VectorFrame
                 CtorPair AbiFloat FloatReceipt ReserveProof CreateProof MatrixReview AliasProduct FrameCheck ThreadControl)
        target_sources(test_${case} PRIVATE whole/service.cpp)
    endforeach()
    target_include_directories(test_ByteControl PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../tests/lift/whole/synthetic")
    foreach(case HostAudit RuntimeProof CoreCrt VirtualTime TextCalls WindowServices TickSource PeriodModel TimeStamp)
        target_sources(test_${case} PRIVATE whole/service.cpp whole/program.cpp)
    endforeach()
    foreach(case RuntimeProof CoreCrt)
        target_sources(test_${case} PRIVATE whole/local_input.cpp)
    endforeach()
    foreach(case image program)
        add_executable(test_${case} "../../tests/lift/whole/test_${case}.cpp" "whole/${case}.cpp")
        target_include_directories(test_${case} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/whole")
        target_link_libraries(test_${case} PRIVATE lift)
        add_test(NAME ${case} COMMAND test_${case})
    endforeach()
endif()

set(CLIENT_SOURCE "" CACHE PATH "Private whole-client C++ output from whole/generate.py")
if(CLIENT_SOURCE)
    include("${CLIENT_SOURCE}/sources.cmake")
    add_executable(skyrace-offline whole/main.cpp whole/program.cpp whole/image.cpp whole/loader.cpp
                   whole/local_input.cpp whole/service.cpp ${WHOLE_SOURCES})
    target_include_directories(skyrace-offline PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/whole" "${CLIENT_SOURCE}")
    target_link_libraries(skyrace-offline PRIVATE lift)
    if(MSVC)
        target_compile_options(skyrace-offline PRIVATE /Od /bigobj)
        target_link_options(skyrace-offline PRIVATE /MAP)
    else()
        target_compile_options(skyrace-offline PRIVATE -O0 -g0)
        target_link_options(skyrace-offline PRIVATE "-Wl,-Map,${CMAKE_CURRENT_BINARY_DIR}/skyrace-offline.map")
    endif()
    if(MINGW)
        # Match the isolated C++ build byte-for-byte, including the PE debug directory.
        target_link_options(skyrace-offline PRIVATE -static -Wl,--no-insert-timestamp)
    endif()
endif()

set(INTEGER_REGIONS "" CACHE PATH "Integer shard directory produced by integer/emit.py")
if(INTEGER_REGIONS)
    include("${INTEGER_REGIONS}/sources.cmake")
    add_library(integer_regions OBJECT ${GUEST_SOURCES})
    target_include_directories(integer_regions PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/integer")
    target_link_libraries(integer_regions PRIVATE lift)
    # This gate checks all translations, not the optimizer. Never link them into tests.
    if(MSVC)
        target_compile_options(integer_regions PRIVATE /Od /bigobj)
    else()
        target_compile_options(integer_regions PRIVATE -O0 -g0)
    endif()
endif()

set(LIFT_REGIONS "" CACHE PATH "Directory containing machine-generated compile-only probes")
if(LIFT_REGIONS)
    foreach(unit integer x87 selected)
        add_library(${unit}_probe OBJECT "${LIFT_REGIONS}/${unit}/checked_probe.cpp")
        target_link_libraries(${unit}_probe PRIVATE lift)
    endforeach()
endif()
