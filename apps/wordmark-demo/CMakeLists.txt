add_library(
    blaine_wordmark_demo_model
    STATIC
    src/wordmark_scene.cpp
)

find_package(PNG REQUIRED)

target_include_directories(
    blaine_wordmark_demo_model
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(
    blaine_wordmark_demo_model
    PUBLIC
        blaine_av
        PNG::PNG
)

target_compile_options(
    blaine_wordmark_demo_model
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)

option(BLAINE_BUILD_WORDMARK_DEMO "Build the SDL2 wordmark particle proof" ON)

configure_file(
    assets/blaine-wordmark-source.png
    ${CMAKE_CURRENT_BINARY_DIR}/blaine-wordmark-source.png
    COPYONLY
)

if(BLAINE_BUILD_WORDMARK_DEMO)
    find_package(SDL2 2.0 CONFIG REQUIRED)

    add_executable(
        blaine-wordmark-demo
        src/main.cpp
    )

    target_link_libraries(
        blaine-wordmark-demo
        PRIVATE
            blaine_wordmark_demo_model
            SDL2::SDL2
    )

    target_compile_options(
        blaine-wordmark-demo
        PRIVATE
            -Wall
            -Wextra
            -Wpedantic
    )

endif()
