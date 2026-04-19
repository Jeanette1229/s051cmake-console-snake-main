cmake_minimum_required(VERSION 3.28)
project(CMakeProject LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Set default build type to Release for optimization
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

add_executable(main
    main.cpp
    core/GameLoop.cpp
    core/StateMachine.cpp
    systems/InputSystem.cpp
    systems/RenderSystem.cpp
    systems/TimeSystem.cpp
    gameplay/Snake.cpp
    gameplay/Food.cpp
    persistence/SaveSystem.cpp
)

target_compile_features(main PRIVATE cxx_std_17)

target_include_directories(main PRIVATE
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/core
    ${CMAKE_SOURCE_DIR}/systems
    ${CMAKE_SOURCE_DIR}/gameplay
    ${CMAKE_SOURCE_DIR}/persistence
)

# Static linking configuration
if(WIN32)
    if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
        # Complete static linking for GCC/Clang
        target_link_options(main PRIVATE -static -static-libgcc -static-libstdc++)
        # Force static C runtime
        target_compile_options(main PRIVATE -static-libgcc -static-libstdc++)
    endif()
endif()

# Release optimization flags
if(CMAKE_BUILD_TYPE MATCHES Release)
    if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
        target_compile_options(main PRIVATE -O2 -fno-exceptions)
    endif()
endif()

enable_testing()
add_test(NAME SmokeTest
         COMMAND main
         WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})
set_tests_properties(SmokeTest PROPERTIES
  TIMEOUT 15
)

set(CPACK_PACKAGE_NAME "Snake")
set(CPACK_PACKAGE_VERSION "1.0.0")
set(CPACK_PACKAGE_VENDOR "HDU")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "CMake-Console-Snake")
set(CPACK_PACKAGE_CONTACT "contact@example.com")
include(CPack)
