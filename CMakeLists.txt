cmake_minimum_required(VERSION 3.24)
project(BeebEmMint LANGUAGES C CXX)
include(CTest)
option(BEEBEMMINT_QT "Build the optional Qt 6 Widgets frontend" OFF)
option(BEEBEMMINT_DESKTOP "Require X11 and Wayland support" ON)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "")
set(SDL_TESTS OFF CACHE BOOL "")
set(SDL_SHARED OFF CACHE BOOL "")
set(SDL_STATIC ON CACHE BOOL "")
set(SDL_UNIX_CONSOLE_BUILD ON CACHE BOOL "")
if(BEEBEMMINT_DESKTOP)
    set(SDL_X11 ON CACHE BOOL "")
    set(SDL_WAYLAND ON CACHE BOOL "")
endif()
set(SDL_SOURCE "${CMAKE_BINARY_DIR}/vendor/SDL3-3.4.16")
if(NOT EXISTS "${SDL_SOURCE}/CMakeLists.txt")
    file(ARCHIVE_EXTRACT INPUT "${CMAKE_CURRENT_SOURCE_DIR}/sdl3/SDL3-3.4.16.zip"
         DESTINATION "${CMAKE_BINARY_DIR}/vendor")
endif()
if(NOT EXISTS "${SDL_SOURCE}/.beebemmint-patched")
    find_program(PATCH_EXECUTABLE patch REQUIRED)
    execute_process(COMMAND "${PATCH_EXECUTABLE}" --batch -p1
                    -i "${CMAKE_CURRENT_SOURCE_DIR}/sdl3/wayland-older-headers.patch"
                    WORKING_DIRECTORY "${SDL_SOURCE}" COMMAND_ERROR_IS_FATAL ANY)
    file(TOUCH "${SDL_SOURCE}/.beebemmint-patched")
endif()
add_subdirectory("${SDL_SOURCE}" sdl3 EXCLUDE_FROM_ALL)
if(BEEBEMMINT_DESKTOP)
    get_directory_property(SDL_HAS_X11 DIRECTORY "${SDL_SOURCE}" DEFINITION HAVE_X11)
    get_directory_property(SDL_HAS_WAYLAND DIRECTORY "${SDL_SOURCE}" DEFINITION HAVE_WAYLAND)
    if(NOT SDL_HAS_X11 OR NOT SDL_HAS_WAYLAND)
        message(FATAL_ERROR "Install the X11 and Wayland development packages listed in README.md.")
    endif()
endif()
set(CORE_SOURCES 6502core BeebMem Video SysVia UserVia Via Bcd IC32Latch PALRom
    Rtc UserPortRTC AtoDConv Disc8271 Disc1770 Tube Master512CoPro Arm ArmDisassembler SprowCoPro Z80 Z80Support Z80Disassembler Econet Socket Scsi Sasi Ide DiscInfo DiscEdit Model RomConfigFile FileUtils StringUtils Sound Music5000 Speech Teletext Serial Uef Csw TapeMap)
list(TRANSFORM CORE_SOURCES PREPEND "core/")
list(TRANSFORM CORE_SOURCES APPEND ".cpp")
set(ARMULATOR_SOURCES core/ARMulator/armdis.cpp core/ARMulator/armemu.cpp
    core/ARMulator/arminit.cpp core/ARMulator/armsupp.cpp core/ARMulator/thumbemu.cpp)
set_source_files_properties(${ARMULATOR_SOURCES} core/SprowCoPro.cpp linux/ArmTube.cpp
    PROPERTIES COMPILE_DEFINITIONS "MODET;MODE32;BEEBEM")
add_library(BeebEmMintCore OBJECT linux/Machine.cpp linux/ArmTube.cpp ${ARMULATOR_SOURCES} linux/Platform.cpp linux/Audio.cpp
    linux/UnavailableDevices.cpp linux/PosixSerial.cpp
    core/zlib/adler32.c core/zlib/crc32.c core/zlib/deflate.c core/zlib/gzclose.c
    core/zlib/gzlib.c core/zlib/gzread.c core/zlib/gzwrite.c core/zlib/inffast.c
    core/zlib/inflate.c core/zlib/inftrees.c core/zlib/trees.c core/zlib/uncompr.c core/zlib/zutil.c
    ${CORE_SOURCES})
target_compile_definitions(BeebEmMintCore PRIVATE HAVE_UNISTD_H)
target_include_directories(BeebEmMintCore PUBLIC linux core)
target_compile_features(BeebEmMintCore PUBLIC cxx_std_17)
target_compile_options(BeebEmMintCore PRIVATE -ffunction-sections -fdata-sections)
target_link_options(BeebEmMintCore INTERFACE -Wl,--gc-sections)
target_link_libraries(BeebEmMintCore PUBLIC SDL3::SDL3)

function(add_beebemmint_frontend target source)
    add_executable(${target} ${source})
    target_link_libraries(${target} PRIVATE BeebEmMintCore)
    add_dependencies(${target} BeebEmMintData)
endfunction()

# The source UserData tree may include local media. Stage only shipped defaults.
set(user_data_defaults
    "${CMAKE_CURRENT_SOURCE_DIR}/UserData/Econet.cfg"
    "${CMAKE_CURRENT_SOURCE_DIR}/UserData/AUNMap"
    "${CMAKE_CURRENT_SOURCE_DIR}/UserData/Phroms.cfg")
set(default_keymaps "${CMAKE_CURRENT_SOURCE_DIR}/UserData/Keyboard")

add_custom_target(BeebEmMintData
    COMMAND "${CMAKE_COMMAND}" -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/data" "$<TARGET_FILE_DIR:BeebEmMint>/data"
    COMMAND "${CMAKE_COMMAND}" -E copy_directory
        "${default_keymaps}" "$<TARGET_FILE_DIR:BeebEmMint>/data/UserData/Keyboard"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        ${user_data_defaults} "$<TARGET_FILE_DIR:BeebEmMint>/data/UserData/"
    COMMAND "${CMAKE_COMMAND}" -E rm -f
        "$<TARGET_FILE_DIR:BeebEmMint>/data/zip_media.py"
        "$<TARGET_FILE_DIR:BeebEmMint>/data/import_scsi.py"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/COPYRIGHT.txt"
        "$<TARGET_FILE_DIR:BeebEmMint>/data/Notices/COPYRIGHT.txt"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/packaging/BeebEmMint.png"
        "$<TARGET_FILE_DIR:BeebEmMint>/data"
    VERBATIM)
add_beebemmint_frontend(BeebEmMint linux/Main.cpp)
function(add_model_b_boot_test name target environment)
    add_test(NAME "${name}" COMMAND "${CMAKE_COMMAND}"
        "-DEXECUTABLE=$<TARGET_FILE:${target}>"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/linux/RunModelBBootTest.cmake")
    set_tests_properties("${name}" PROPERTIES
        ENVIRONMENT "${environment}"
        SKIP_REGULAR_EXPRESSION "BeebEmMint boot test skipped: missing Model B ROM fixtures"
        TIMEOUT 15)
endfunction()
if(BEEBEMMINT_QT)
    find_package(Qt6 6.2 REQUIRED COMPONENTS Widgets)
    find_package(LibArchive REQUIRED)
    add_beebemmint_frontend(BeebEmMintQt linux/QtMain.cpp)

    # Reconfigure and rebuild the Qt frontend whenever the release number changes.
    set(version_file "${CMAKE_CURRENT_SOURCE_DIR}/Version.txt")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${version_file}")
    file(READ "${version_file}" release_version)
    string(STRIP "${release_version}" release_version)
    if(NOT release_version MATCHES "^([0-9]+[.][0-9]+)-[0-9]+$")
        message(FATAL_ERROR "Version.txt must contain a BeebEm version and a numeric BeebEmMint revision, for example 4.23-5.")
    endif()
    target_compile_definitions(BeebEmMintQt PRIVATE
        BEEBEMMINT_VERSION="${release_version}"
        BEEBEM_UPSTREAM_VERSION="${CMAKE_MATCH_1}")

    # Embed the same notice for terminal help before Qt or the runtime data loads.
    set(command_line_notice "${CMAKE_CURRENT_SOURCE_DIR}/data/Notices/CommandLineOptions.txt")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${command_line_notice}")
    file(READ "${command_line_notice}" command_line_help)
    file(GENERATE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/CommandLineOptions.inc"
        CONTENT "R\"MintOptions(${command_line_help})MintOptions\"\n")
    set(menu_data "${CMAKE_CURRENT_BINARY_DIR}/BeebEmMenu.inc")
    add_custom_command(OUTPUT "${menu_data}"
        COMMAND "${CMAKE_COMMAND}" "-DRESOURCE=${CMAKE_CURRENT_SOURCE_DIR}/core/BeebEm.rc"
            "-DOUTPUT=${menu_data}" -P "${CMAKE_CURRENT_SOURCE_DIR}/linux/GenerateMenu.cmake"
        DEPENDS core/BeebEm.rc linux/GenerateMenu.cmake
        VERBATIM)
    target_sources(BeebEmMintQt PRIVATE linux/Disasm6502.cpp core/UefState.cpp linux/QtDisc.cpp linux/QtState.cpp linux/QtTape.cpp linux/QtZipMedia.cpp linux/ZipMedia.cpp linux/QtKeyboard.cpp linux/QtMenus.cpp "${menu_data}")
    target_include_directories(BeebEmMintQt PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
    target_link_libraries(BeebEmMintQt PRIVATE Qt6::Widgets LibArchive::LibArchive)
    function(install_beebemmint_package component data_directory)
        install(TARGETS BeebEmMintQt RUNTIME DESTINATION bin COMPONENT ${component})
        install(DIRECTORY data/ DESTINATION "${data_directory}" COMPONENT ${component}
            PATTERN "BeebFile" EXCLUDE
            PATTERN "BeebState" EXCLUDE
            PATTERN "DiscIms" EXCLUDE
            PATTERN "Tapes" EXCLUDE
            PATTERN "Phroms" EXCLUDE
            PATTERN "zip_media.py" EXCLUDE
            PATTERN "import_scsi.py" EXCLUDE
            PATTERN "__pycache__" EXCLUDE)
        install(DIRECTORY "${default_keymaps}/" DESTINATION "${data_directory}/UserData/Keyboard"
            COMPONENT ${component} FILES_MATCHING PATTERN "*.kmap")
        install(FILES ${user_data_defaults} DESTINATION "${data_directory}/UserData"
            COMPONENT ${component})
        install(FILES packaging/BeebEmMint.desktop DESTINATION share/applications COMPONENT ${component})
        install(FILES packaging/BeebEmMint.png DESTINATION share/icons/hicolor/32x32/apps COMPONENT ${component})
        install(FILES packaging/BeebEmMint.png DESTINATION "${data_directory}" COMPONENT ${component})
        install(FILES COPYRIGHT.txt DESTINATION "${data_directory}/Notices" COMPONENT ${component})
        install(FILES COPYRIGHT.txt DESTINATION share/doc/BeebEmMint COMPONENT ${component})
    endfunction()
    install_beebemmint_package(AppImage bin/data)
    install_beebemmint_package(Deb share/BeebEmMint)

    if(BUILD_TESTING)
        add_model_b_boot_test(qt-model-b-boot BeebEmMintQt
            "QT_QPA_PLATFORM=offscreen;SDL_AUDIO_DRIVER=dummy")
    endif()
endif()
if(BUILD_TESTING)
    add_model_b_boot_test(model-b-boot BeebEmMint
        "SDL_VIDEO_DRIVER=dummy;SDL_RENDER_DRIVER=software;SDL_AUDIO_DRIVER=dummy")
endif()
