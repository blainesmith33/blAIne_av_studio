add_library(
    blaine_av
    STATIC
    src/core/engine.cpp
    src/particles/particle_system.cpp
)

target_include_directories(
    blaine_av
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(
    blaine_av
    PUBLIC
        cxx_std_20
)

target_compile_options(
    blaine_av
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)
