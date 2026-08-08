add_executable(
    blaine-studio
    src/main.cpp
)

target_link_libraries(
    blaine-studio
    PRIVATE
        blaine_av
)

target_compile_options(
    blaine-studio
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)
