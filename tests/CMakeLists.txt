add_executable(
    blaine-particle-tests
    particle_system_tests.cpp
)

target_link_libraries(
    blaine-particle-tests
    PRIVATE
        blaine_av
)

target_compile_options(
    blaine-particle-tests
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)

add_test(
    NAME particle-core
    COMMAND blaine-particle-tests
)
