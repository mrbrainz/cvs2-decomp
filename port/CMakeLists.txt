cmake_minimum_required(VERSION 3.16)
project(cvs2_port C CXX)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Definitions
add_compile_definitions(
    _DEFAULT_SOURCE
    _DARWIN_C_SOURCE
    PORT_HEADLESS=1
)

if(MSVC)
    add_compile_options(/W3 /wd4996)
else()
    add_compile_options(-O1 -g -fno-builtin -Wall -Wno-unused-function -Wno-unused-variable)
endif()

# Include directories
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Optional SDL2 support
find_package(SDL2 QUIET)
if(TARGET SDL2::SDL2)
    message(STATUS "Found SDL2 via CMake package")
    set(SDL2_LIBRARIES SDL2::SDL2)
    add_compile_definitions(PORT_HAVE_SDL)
elseif(SDL2_FOUND)
    message(STATUS "Found SDL2")
    include_directories(${SDL2_INCLUDE_DIRS})
    add_compile_definitions(PORT_HAVE_SDL)
else()
    # Check pkg-config or homebrew path if on macOS / unix
    find_package(PkgConfig QUIET)
    if(PKG_CONFIG_FOUND)
        pkg_check_modules(SDL2 QUIET sdl2)
        if(SDL2_FOUND)
            include_directories(${SDL2_INCLUDE_DIRS})
            add_compile_definitions(PORT_HAVE_SDL)
        endif()
    endif()
endif()

# Math library on Unix
if(UNIX AND NOT APPLE)
    set(MATH_LIB m)
else()
    set(MATH_LIB "")
endif()

# Collect shims
file(GLOB SHIM_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/shims/*.c
)

add_library(port_shims STATIC ${SHIM_SOURCES})
target_include_directories(port_shims PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
if(SDL2_LIBRARIES)
    target_link_libraries(port_shims PUBLIC ${SDL2_LIBRARIES})
endif()
if(MATH_LIB)
    target_link_libraries(port_shims PUBLIC ${MATH_LIB})
endif()

enable_testing()

# Define test targets
set(PORT_TESTS
    test_host_io
    test_host_math
    test_host_pad
    test_host_gfx
    test_host_hal
    test_host_plugin
    test_host_ss
    test_host_motion
    test_host_clay
    test_host_snd
    test_host_parse
)

foreach(test_name ${PORT_TESTS})
    add_executable(${test_name} tests/${test_name}.c)
    target_link_libraries(${test_name} PRIVATE port_shims ${SDL2_LIBRARIES} ${MATH_LIB})
    add_test(NAME ${test_name} COMMAND ${test_name})
endforeach()

# Fixture-dependent test: test_host_asset
add_custom_target(generate_fixtures
    COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_CURRENT_BINARY_DIR}/fixtures
    COMMAND python3 ${CMAKE_CURRENT_SOURCE_DIR}/tools/gen_asset_fixtures.py ${CMAKE_CURRENT_BINARY_DIR}/fixtures
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Generating asset fixtures"
)

add_executable(test_host_asset tests/test_host_asset.c)
target_link_libraries(test_host_asset PRIVATE port_shims ${SDL2_LIBRARIES} ${MATH_LIB})
add_dependencies(test_host_asset generate_fixtures)
add_test(NAME test_host_asset COMMAND test_host_asset ${CMAKE_CURRENT_BINARY_DIR}/fixtures)

# Tools
add_executable(pad_smoke tools/pad_smoke.c)
target_link_libraries(pad_smoke PRIVATE port_shims ${SDL2_LIBRARIES} ${MATH_LIB})

add_executable(sprite_test tools/sprite_test.c)
target_link_libraries(sprite_test PRIVATE port_shims ${SDL2_LIBRARIES} ${MATH_LIB})

add_executable(motion_test tools/motion_test.c)
target_link_libraries(motion_test PRIVATE port_shims ${SDL2_LIBRARIES} ${MATH_LIB})
