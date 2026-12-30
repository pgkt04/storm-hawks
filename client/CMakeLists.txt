cmake_minimum_required(VERSION 3.20)
project(StormHawksOffline LANGUAGES CXX)
if(NOT MSVC OR NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "Configure with Visual Studio 2022 and -A Win32")
endif()

set(CMAKE_MSVC_RUNTIME_LIBRARY MultiThreaded)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_definitions(UNICODE _UNICODE STRICT NOMINMAX _WIN32_WINNT=0x0A00)
add_compile_options(/W4 /permissive- /utf-8 /EHsc /Zc:__cplusplus /MP)

get_filename_component(output "${CMAKE_BINARY_DIR}/../client" ABSOLUTE)
if(output STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    message(FATAL_ERROR "Use -B out/build-client to keep staged files outside the source tree")
endif()
set(app "${output}/app")
include(stage.cmake)
stage_assets("${app}/data")
configure_file(../runtime/initial.dat "${app}/data/initial.dat" COPYONLY)
configure_file(../assets/offline/artwork.bin "${app}/data/artwork.bin" COPYONLY)
configure_file(../LICENSE "${app}/LICENSE.txt" COPYONLY)

add_executable(SkyRace launcher.cpp)
target_link_libraries(SkyRace PRIVATE advapi32 userenv)
set_target_properties(SkyRace PROPERTIES RUNTIME_OUTPUT_DIRECTORY_RELEASE "${output}")
add_executable(SkyGuard guard.cpp)
target_link_libraries(SkyGuard PRIVATE advapi32)

set(imgui third_party/imgui)
add_library(DearImGui STATIC
    ${imgui}/imgui.cpp ${imgui}/imgui_draw.cpp ${imgui}/imgui_tables.cpp ${imgui}/imgui_widgets.cpp
    ${imgui}/backends/imgui_impl_win32.cpp ${imgui}/backends/imgui_impl_dx11.cpp)
target_include_directories(DearImGui SYSTEM PUBLIC ${imgui})
target_compile_definitions(DearImGui PUBLIC IMGUI_DISABLE_DEMO_WINDOWS IMGUI_DISABLE_DEBUG_TOOLS
    IMGUI_DISABLE_FILE_FUNCTIONS IMGUI_DISABLE_WIN32_FUNCTIONS IMGUI_IMPL_WIN32_DISABLE_GAMEPAD)
target_link_libraries(DearImGui PRIVATE dwmapi d3dcompiler)
configure_file(${imgui}/LICENSE.txt "${app}/imgui-LICENSE.txt" COPYONLY)

add_library(SkyWorld STATIC scene.cpp collision.cpp map_document.cpp rivalry.cpp)
add_library(SkyGameplay STATIC
    audio.cpp profile_store.cpp save_codec.cpp catalogue.cpp roster_logic.cpp outfit_logic.cpp trade_logic.cpp
    ride_motion.cpp pose_logic.cpp track_data.cpp triggers.cpp race_flow.cpp course_logic.cpp
    rivals.cpp rival_drive.cpp rival_menu.cpp townsfolk.cpp npc_lines.cpp)
target_link_libraries(SkyGameplay PUBLIC SkyWorld PRIVATE winmm)
add_library(SkyView STATIC
    renderer.cpp animation.cpp hud.cpp effects.cpp dust.cpp lighting.cpp scenery.cpp artwork.cpp
    canvas.cpp canvas_input.cpp debug_menu.cpp name_tags.cpp)
target_link_libraries(SkyView PRIVATE DearImGui gdi32 gdiplus)
add_executable(SkyClient WIN32 client.cpp game.cpp play_ui.cpp pilots.cpp wardrobe.cpp
    town.cpp social.cpp rivalry_ui.cpp map_studio.cpp track.cpp)
target_link_libraries(SkyClient PRIVATE SkyGameplay SkyView advapi32)
target_link_options(SkyClient PRIVATE /LARGEADDRESSAWARE /STACK:2000000)
set_target_properties(SkyClient SkyGuard PROPERTIES RUNTIME_OUTPUT_DIRECTORY_RELEASE "${app}")

include(CTest)
if(BUILD_TESTING)
    foreach(name IN ITEMS WorldCollision SceneDraw Cockpit SoundEvents WorldEffects Dust MapDocument MapStudio
            Rivalry ActorClips Lighting SaveCodec RosterLogic OutfitLogic TradeLogic CourseLogic PoseLogic Triggers
            NpcLines RivalRace)
        add_executable(check_${name} ../tests/client/test_${name}.cpp)
        target_link_libraries(check_${name} PRIVATE SkyGameplay SkyView winmm)
        add_test(NAME ${name} COMMAND check_${name})
    endforeach()
    # These ride and walk through the shipped maps.
    foreach(name IN ITEMS RivalDrive TownLife)
        add_executable(check_${name} ../tests/client/test_${name}.cpp)
        target_link_libraries(check_${name} PRIVATE SkyGameplay)
        add_test(NAME ${name} COMMAND check_${name} "${app}/data")
    endforeach()
    target_sources(check_MapStudio PRIVATE map_studio.cpp)
    target_sources(check_Rivalry PRIVATE rivalry_ui.cpp)
    add_test(NAME PackageImports COMMAND powershell.exe -NoProfile -NonInteractive
        -File "${CMAKE_CURRENT_SOURCE_DIR}/../tests/client/test_PackageImports.ps1")
endif()
