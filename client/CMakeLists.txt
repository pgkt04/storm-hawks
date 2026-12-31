cmake_minimum_required(VERSION 3.20)
project(StormHawksOffline LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(APPLE)
    enable_language(OBJCXX)
    set(CMAKE_OBJCXX_STANDARD 20)
    set(CMAKE_OBJCXX_STANDARD_REQUIRED ON)
    add_compile_options($<$<COMPILE_LANGUAGE:OBJCXX>:-fobjc-arc>)
    add_compile_definitions(__ASSERT_MACROS_DEFINE_VERSIONS_WITHOUT_UNDERSCORES=0)
    set_source_files_properties(lighting.cpp ../tests/client/test_Lighting.cpp PROPERTIES LANGUAGE OBJCXX)
elseif(MSVC AND CMAKE_SIZEOF_VOID_P EQUAL 4)
    set(CMAKE_MSVC_RUNTIME_LIBRARY MultiThreaded)
    add_compile_definitions(UNICODE _UNICODE STRICT NOMINMAX _WIN32_WINNT=0x0A00)
    add_compile_options(/W4 /permissive- /utf-8 /EHsc /Zc:__cplusplus /MP)
else()
    message(FATAL_ERROR "Configure on macOS or with Visual Studio 2022 and -A Win32")
endif()

get_filename_component(output "${CMAKE_BINARY_DIR}/../client" ABSOLUTE)
if(output STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    message(FATAL_ERROR "Use -B out/build-client to keep staged files outside the source tree")
endif()
if(APPLE)
    set(app "${output}/SkyRace.app/Contents/Resources")
else()
    set(app "${output}/app")
endif()
include(stage.cmake)
stage_assets("${app}/data")
configure_file(../runtime/initial.dat "${app}/data/initial.dat" COPYONLY)
configure_file(../assets/offline/artwork.bin "${app}/data/artwork.bin" COPYONLY)
configure_file(../LICENSE "${app}/LICENSE.txt" COPYONLY)

set(imgui third_party/imgui)
add_library(DearImGui STATIC
    ${imgui}/imgui.cpp ${imgui}/imgui_draw.cpp ${imgui}/imgui_tables.cpp ${imgui}/imgui_widgets.cpp)
target_include_directories(DearImGui SYSTEM PUBLIC ${imgui})
target_compile_definitions(DearImGui PUBLIC IMGUI_DISABLE_DEMO_WINDOWS IMGUI_DISABLE_DEBUG_TOOLS
    IMGUI_DISABLE_FILE_FUNCTIONS IMGUI_DISABLE_WIN32_FUNCTIONS)
configure_file(${imgui}/LICENSE.txt "${app}/imgui-LICENSE.txt" COPYONLY)

add_library(SkyWorld STATIC scene.cpp collision.cpp map_document.cpp rivalry.cpp)
add_library(SkyGameplay STATIC
    audio.cpp profile_store.cpp save_codec.cpp catalogue.cpp roster_logic.cpp outfit_logic.cpp trade_logic.cpp
    ride_motion.cpp pose_logic.cpp track_data.cpp triggers.cpp race_flow.cpp course_logic.cpp
    rivals.cpp rival_drive.cpp rival_menu.cpp townsfolk.cpp npc_lines.cpp)
target_link_libraries(SkyGameplay PUBLIC SkyWorld)
add_library(SkyView STATIC
    animation.cpp merb.cpp wallop.cpp hud.cpp effects.cpp dust.cpp lighting.cpp scenery.cpp artwork.cpp
    canvas.cpp canvas_input.cpp debug_menu.cpp name_tags.cpp)
target_link_libraries(SkyView PRIVATE DearImGui)
set(game client.cpp game.cpp play_ui.cpp pilots.cpp wardrobe.cpp town.cpp social.cpp rivalry_ui.cpp map_studio.cpp track.cpp)

if(APPLE)
    target_compile_definitions(DearImGui PUBLIC IMGUI_DISABLE_DEFAULT_SHELL_FUNCTIONS)
    target_link_libraries(SkyWorld PRIVATE "-framework CoreFoundation")
    target_link_libraries(SkyGameplay PRIVATE "-framework AudioToolbox")
    target_sources(SkyView PRIVATE mac_renderer.mm mac_texture.mm mac_lighting.mm mac_debug.mm)
    target_link_libraries(SkyView PRIVATE "-framework Metal" "-framework QuartzCore" "-framework AppKit"
        "-framework Foundation" "-framework CoreGraphics" "-framework CoreText")
    add_executable(SkyRace MACOSX_BUNDLE mac_main.mm mac_window.mm ${game})
    target_link_libraries(SkyRace PRIVATE SkyGameplay SkyView "-framework Security")
    set_target_properties(SkyRace PROPERTIES
        MACOSX_BUNDLE_GUI_IDENTIFIER org.stormhawks.SkyRace
        MACOSX_BUNDLE_BUNDLE_NAME "Sky Race"
        MACOSX_BUNDLE_BUNDLE_VERSION 1
        MACOSX_BUNDLE_SHORT_VERSION_STRING 1.0
        XCODE_ATTRIBUTE_CODE_SIGNING_ALLOWED NO
        RUNTIME_OUTPUT_DIRECTORY "${output}/$<0:>")
    set(entitlements "${CMAKE_CURRENT_SOURCE_DIR}/SkyRace.entitlements")
    set_property(TARGET SkyRace APPEND PROPERTY LINK_DEPENDS "${entitlements}" "${app}/data/initial.dat"
        "${app}/data/artwork.bin" "${app}/LICENSE.txt" "${app}/imgui-LICENSE.txt"
        "${CMAKE_CURRENT_SOURCE_DIR}/../assets/offline/manifest.txt")
    add_custom_command(TARGET SkyRace POST_BUILD VERBATIM
        COMMAND /usr/bin/codesign --force --sign - --entitlements "${entitlements}" "$<TARGET_BUNDLE_DIR:SkyRace>")
else()
    add_executable(SkyRace launcher.cpp)
    target_link_libraries(SkyRace PRIVATE advapi32 userenv)
    set_target_properties(SkyRace PROPERTIES RUNTIME_OUTPUT_DIRECTORY_RELEASE "${output}")
    add_executable(SkyGuard guard.cpp)
    target_link_libraries(SkyGuard PRIVATE advapi32)
    target_sources(DearImGui PRIVATE ${imgui}/backends/imgui_impl_win32.cpp ${imgui}/backends/imgui_impl_dx11.cpp)
    target_compile_definitions(DearImGui PUBLIC IMGUI_IMPL_WIN32_DISABLE_GAMEPAD)
    target_link_libraries(DearImGui PRIVATE dwmapi d3dcompiler)
    target_link_libraries(SkyGameplay PRIVATE winmm)
    target_sources(SkyView PRIVATE renderer.cpp)
    target_link_libraries(SkyView PRIVATE gdi32 gdiplus)
    add_executable(SkyClient WIN32 ${game})
    target_link_libraries(SkyClient PRIVATE SkyGameplay SkyView advapi32)
    target_link_options(SkyClient PRIVATE /LARGEADDRESSAWARE /STACK:2000000)
    set_target_properties(SkyClient SkyGuard PROPERTIES RUNTIME_OUTPUT_DIRECTORY_RELEASE "${app}")
endif()

include(CTest)
if(BUILD_TESTING)
    foreach(name IN ITEMS WorldCollision SceneDraw Cockpit SoundEvents WorldEffects Dust MapDocument MapStudio
            Rivalry ActorClips Lighting SaveCodec RosterLogic OutfitLogic TradeLogic CourseLogic PoseLogic Triggers
            NpcLines RivalRace)
        add_executable(check_${name} ../tests/client/test_${name}.cpp)
        target_link_libraries(check_${name} PRIVATE SkyGameplay SkyView)
        add_test(NAME ${name} COMMAND check_${name})
    endforeach()
    # These ride and walk through the shipped maps.
    foreach(name IN ITEMS RivalDrive TownLife)
        add_executable(check_${name} ../tests/client/test_${name}.cpp)
        target_link_libraries(check_${name} PRIVATE SkyGameplay)
        add_test(NAME ${name} COMMAND check_${name} "${app}/data")
    endforeach()
    add_executable(check_PilotModels ../tests/client/test_PilotModels.cpp)
    target_link_libraries(check_PilotModels PRIVATE SkyView)
    add_test(NAME PilotModels COMMAND check_PilotModels "${app}/data/actors.anim")
    target_sources(check_MapStudio PRIVATE map_studio.cpp)
    target_sources(check_Rivalry PRIVATE rivalry_ui.cpp)
    if(WIN32)
        add_test(NAME PackageImports COMMAND powershell.exe -NoProfile -NonInteractive
            -File "${CMAKE_CURRENT_SOURCE_DIR}/../tests/client/test_PackageImports.ps1")
    endif()
endif()
