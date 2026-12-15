# Host unit tests for the firmware. Builds the hardware-independent firmware
# modules against stub SDK headers (stubs/) and fake hardware (fakes.c).
# Needs only CMake and a host C compiler.
#
#   cmake -S . -B build
#   cmake --build build
#   ctest --test-dir build --output-on-failure   (or run firmware_tests directly)

cmake_minimum_required(VERSION 3.13)
project(firmware_tests C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(FW ${CMAKE_CURRENT_LIST_DIR}/..)

add_executable(firmware_tests
    run_tests.c
    fakes.c
    test_mode.c
    test_dac.c
    test_channels.c
    test_eeprom.c
    test_inputs.c
    ${FW}/mode.c
    ${FW}/channels.c
    ${FW}/sr.c
    ${FW}/eeprom.c
    ${FW}/ad5683.c
    ${FW}/battmon.c
    ${FW}/quadrature.c
)

# Stubs first, so they stand in for the Pico SDK and the generated PIO headers
target_include_directories(firmware_tests PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/stubs
    ${CMAKE_CURRENT_LIST_DIR}
    ${FW}
)

if(MSVC)
    target_compile_options(firmware_tests PRIVATE /W3 /D_CRT_SECURE_NO_WARNINGS)
    # mode.c and quadrature.c define functions as `inline` in the .c file,
    # with a plain declaration in the header. C99 makes that an external
    # definition and GCC emits it, but MSVC does not, so the tests could not
    # link. Drop `inline` from those two files under MSVC.
    set_source_files_properties(${FW}/mode.c ${FW}/quadrature.c
        PROPERTIES COMPILE_DEFINITIONS "inline=")
else()
    target_compile_options(firmware_tests PRIVATE -Wall -Wextra -Wno-unused-parameter)
    target_link_libraries(firmware_tests PRIVATE m)
endif()

enable_testing()
add_test(NAME firmware_tests COMMAND firmware_tests)

# Screen images for the user manual, drawn by the real oled.cpp. Run
#   render_screens OUTPUT_DIR
# then make_screen_images.py to turn the PBM files into PNGs.
enable_language(CXX)
set(CMAKE_CXX_STANDARD 17)
set(GFX ${FW}/Adafruit_SH110x)
add_executable(render_screens
    render_screens.cpp
    fakes.c
    ${FW}/oled.cpp
    ${FW}/mode.c
    ${FW}/eeprom.c
    ${GFX}/Adafruit_GFX.cpp
    ${GFX}/Print.cpp
)
target_include_directories(render_screens PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/stubs
    ${CMAKE_CURRENT_LIST_DIR}
    ${FW}
    ${GFX}
)
if(MSVC)
    target_compile_options(render_screens PRIVATE /W1 /D_CRT_SECURE_NO_WARNINGS
        /D__builtin_bswap16=_byteswap_ushort)
endif()
