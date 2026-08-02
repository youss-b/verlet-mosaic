cmake_minimum_required(VERSION 3.28)
project(VerletMosaic LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# SFML is fetched and built from source, so the only prerequisites are CMake, a
# C++20 compiler, and (on Linux) the X11/OpenGL dev packages listed in the CI
# workflow. The first configure takes a few minutes; later ones are cached.
include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.2
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

add_executable(main src/main.cc src/events.cc)
target_compile_features(main PRIVATE cxx_std_20)
target_link_libraries(main PRIVATE SFML::Graphics)

# The binary loads the image by relative path, so put a copy next to it.
add_custom_command(
  TARGET main
  COMMENT "Copy resources directory"
  PRE_BUILD COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/resources $<TARGET_FILE_DIR:main>/resources
)

set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT main)
