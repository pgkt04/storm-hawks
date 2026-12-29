cmake_minimum_required(VERSION 3.20)
project(StormHawksOffline LANGUAGES C CXX)
if(NOT MSVC OR NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "Use MSVC -A Win32 for the built-in 32-bit CPython 2.5.2")
endif()
set(CMAKE_MSVC_RUNTIME_LIBRARY MultiThreaded)
# Before the options below: UNICODE, /W4 and /permissive- are for this client, not for CPython.
add_subdirectory(third_party/cpython)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_definitions(UNICODE _UNICODE STRICT NOMINMAX _WIN32_WINNT=0x0A00)
add_compile_options(/W4 /permissive- /utf-8 /EHsc /Zc:__cplusplus /MP)
set(output "${CMAKE_BINARY_DIR}/../client")
add_executable(SkyRace launcher.cpp)
target_link_libraries(SkyRace PRIVATE advapi32 userenv)
set_target_properties(SkyRace PROPERTIES RUNTIME_OUTPUT_DIRECTORY_RELEASE "${output}")
add_executable(SkyGuard guard.cpp)
target_link_libraries(SkyGuard PRIVATE PythonCore advapi32)
target_link_options(SkyGuard PRIVATE /STACK:2000000)  # python.exe's own reserve
set_target_properties(SkyGuard PROPERTIES RUNTIME_OUTPUT_DIRECTORY_RELEASE "${output}/app")

# Dear ImGui v1.92.5, ocornut/imgui@6d910d5487d11ca567b61c7824b0c78c569d62f0.
# Keep the isolated client self-contained, including the two platform backends.
set(imgui third_party/imgui)
add_library(DearImGui STATIC
    ${imgui}/imgui.cpp ${imgui}/imgui_draw.cpp ${imgui}/imgui_tables.cpp ${imgui}/imgui_widgets.cpp
    ${imgui}/backends/imgui_impl_win32.cpp ${imgui}/backends/imgui_impl_dx11.cpp)
target_include_directories(DearImGui SYSTEM PUBLIC ${imgui})
target_compile_definitions(DearImGui PUBLIC IMGUI_DISABLE_DEMO_WINDOWS IMGUI_DISABLE_DEBUG_TOOLS
    IMGUI_DISABLE_FILE_FUNCTIONS IMGUI_DISABLE_WIN32_FUNCTIONS IMGUI_IMPL_WIN32_DISABLE_GAMEPAD)
target_link_libraries(DearImGui PRIVATE dwmapi d3dcompiler)

add_library(SkyView STATIC renderer.cpp animation.cpp hud.cpp debug_menu.cpp effects.cpp lighting.cpp scenery.cpp)
target_link_libraries(SkyView PRIVATE DearImGui gdi32)
add_library(SkyWorld STATIC scene.cpp collision.cpp map_document.cpp rivalry.cpp)
add_executable(SkyClient WIN32 client.cpp game.cpp audio.cpp play_ui.cpp pilots.cpp wardrobe.cpp
    town.cpp social.cpp rivalry_ui.cpp map_studio.cpp track.cpp artwork.cpp)
configure_file(${imgui}/LICENSE.txt "${output}/app/imgui-LICENSE.txt" COPYONLY)
configure_file(third_party/cpython/LICENSE "${output}/app/python-LICENSE.txt" COPYONLY)
configure_file(third_party/cpython/NOTICE.txt "${output}/app/python-NOTICE.txt" COPYONLY)
configure_file(../LICENSE "${output}/app/LICENSE.txt" COPYONLY)
target_include_directories(SkyClient PRIVATE "${CMAKE_BINARY_DIR}/generated")
target_link_libraries(SkyClient PRIVATE PythonCore SkyView SkyWorld DearImGui advapi32 winmm)
target_link_options(SkyClient PRIVATE /LARGEADDRESSAWARE /STACK:2000000)
set_target_properties(SkyClient PROPERTIES RUNTIME_OUTPUT_DIRECTORY_RELEASE "${output}/app")

include(CTest)
if(BUILD_TESTING)
    foreach(check WorldCollision SceneDraw Cockpit SoundEvents WorldEffects MapDocument MapStudio Rivalry ActorClips Lighting)
        add_executable(check_${check} ../tests/client/test_${check}.cpp)
        target_link_libraries(check_${check} PRIVATE SkyWorld SkyView DearImGui winmm)
        add_test(NAME ${check} COMMAND check_${check})
    endforeach()
    target_sources(check_MapStudio PRIVATE map_studio.cpp)
endif()
