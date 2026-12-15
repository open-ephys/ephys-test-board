# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Initialise pico_sdk from installed location
# (note this can come from environment, CMake cache etc)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.1.0)
set(toolchainVersion 13_3_Rel1)
set(picotoolVersion 2.1.0)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

project(ephys-tester C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# Add executable. Default name is the project name, version 0.1

add_executable(ephys-tester)

pico_generate_pio_header(ephys-tester  ${CMAKE_CURRENT_LIST_DIR}/spi.pio)
pico_generate_pio_header(ephys-tester  ${CMAKE_CURRENT_LIST_DIR}/quadrature.pio)
pico_set_program_name(ephys-tester "ephys-tester")

# Firmware version, from the most recent fw-vMAJOR.MINOR.PATCH tag. A build of
# a tagged commit gets MAJOR.MINOR.PATCH; a later commit gets git describe's
# suffix, for example 1.0.0-3-gabc1234-dirty. With no fw-v tag in the history,
# the version is 0.0.0 with the commit, for example 0.0.0-gabc1234. Without
# git, for example from a zip download, it is 0.0.0-unknown.
set(FIRMWARE_VERSION "0.0.0-unknown")
find_package(Git QUIET)
if(GIT_FOUND)
    execute_process(
        COMMAND ${GIT_EXECUTABLE} describe --tags --match "fw-v*" --dirty --always --abbrev=7
        WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}
        OUTPUT_VARIABLE git_describe
        OUTPUT_STRIP_TRAILING_WHITESPACE
        RESULT_VARIABLE git_result
        ERROR_QUIET)
    if(git_result EQUAL 0)
        if(git_describe MATCHES "^fw-v([0-9]+\\.[0-9]+\\.[0-9]+)(-.*)?$")
            set(FIRMWARE_VERSION "${CMAKE_MATCH_1}${CMAKE_MATCH_2}")
        elseif(git_describe MATCHES "^([0-9a-f]+)(-dirty)?$")
            # --always gives only the commit when no fw-v tag is found
            set(FIRMWARE_VERSION "0.0.0-g${CMAKE_MATCH_1}${CMAKE_MATCH_2}")
        endif()
    endif()

    # CMake reads git only when it configures. Configure again when HEAD or
    # the current branch moves, so a new commit or checkout updates the
    # version. A new tag or uncommitted changes still need a manual configure.
    execute_process(
        COMMAND ${GIT_EXECUTABLE} rev-parse --symbolic-full-name HEAD
        WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}
        OUTPUT_VARIABLE git_branch
        OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_QUIET)
    set(git_refs HEAD)
    if(git_branch MATCHES "^refs/")
        list(APPEND git_refs ${git_branch})
    endif()
    foreach(ref ${git_refs})
        execute_process(
            COMMAND ${GIT_EXECUTABLE} rev-parse --git-path ${ref}
            WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}
            OUTPUT_VARIABLE git_file
            OUTPUT_STRIP_TRAILING_WHITESPACE
            ERROR_QUIET)
        get_filename_component(git_file "${git_file}" ABSOLUTE BASE_DIR ${CMAKE_CURRENT_LIST_DIR})
        if(EXISTS "${git_file}")
            set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${git_file}")
        endif()
    endforeach()
endif()

# Short form for the splash screen, which has room for about 10 characters:
# 1.0.0, 1.0.0+3 for three commits after the tag, ?abc1234 for a commit with no
# fw-v tag before it, and a trailing * for uncommitted changes. The full
# version is in the binary info.
if(FIRMWARE_VERSION MATCHES "^0\\.0\\.0-g([0-9a-f]+)(-dirty)?$")
    string(SUBSTRING "${CMAKE_MATCH_1}" 0 7 git_hash)
    set(FIRMWARE_VERSION_SHORT "?${git_hash}")
    if(CMAKE_MATCH_2)
        string(APPEND FIRMWARE_VERSION_SHORT "*")
    endif()
elseif(FIRMWARE_VERSION MATCHES "^([0-9]+\\.[0-9]+\\.[0-9]+)(-([0-9]+)-g[0-9a-f]+)?(-dirty)?$")
    set(FIRMWARE_VERSION_SHORT "${CMAKE_MATCH_1}")
    if(CMAKE_MATCH_3)
        string(APPEND FIRMWARE_VERSION_SHORT "+${CMAKE_MATCH_3}")
    endif()
    if(CMAKE_MATCH_4)
        string(APPEND FIRMWARE_VERSION_SHORT "*")
    endif()
else()
    set(FIRMWARE_VERSION_SHORT "?")
endif()
message(STATUS "Firmware version: ${FIRMWARE_VERSION} (splash: v${FIRMWARE_VERSION_SHORT})")
file(WRITE ${CMAKE_BINARY_DIR}/firmware-version.txt "${FIRMWARE_VERSION}")

pico_set_program_version(ephys-tester "${FIRMWARE_VERSION}")
target_compile_definitions(ephys-tester PRIVATE
    FIRMWARE_VERSION_SHORT="${FIRMWARE_VERSION_SHORT}")

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(ephys-tester  0)
pico_enable_stdio_usb(ephys-tester 0)

# Add the standard library to the build
target_link_libraries(ephys-tester
        pico_stdlib)

# Add the standard include files to the build
target_include_directories(ephys-tester PRIVATE
  ${CMAKE_CURRENT_LIST_DIR}
  ${CMAKE_CURRENT_LIST_DIR}/Adafruit_SH110x
)

target_sources(ephys-tester PRIVATE
        main.cpp
        mode.c
        oled.cpp
        channels.c
        eeprom.c
        sr.c
        ad5683.c
        quadrature.c
        battmon.c
        Adafruit_SH110x/Adafruit_SH110X.cpp
        Adafruit_SH110x/Adafruit_SH1106G.cpp
        Adafruit_SH110x/Adafruit_GrayOLED_PicoSPI.cpp
        Adafruit_SH110x/Adafruit_GFX.cpp
        Adafruit_SH110x/Print.cpp
        )

# Add any user requested libraries
target_link_libraries(ephys-tester
        pico_stdlib
        pico_multicore
        pico_bootsel_via_double_reset
        hardware_adc
        hardware_spi
        hardware_i2c
        hardware_pio
        hardware_dma
        hardware_irq
        )


pico_add_extra_outputs(ephys-tester)

