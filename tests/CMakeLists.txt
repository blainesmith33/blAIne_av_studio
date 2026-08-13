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

add_executable(
    blaine-wordmark-tests
    wordmark_scene_tests.cpp
)

target_link_libraries(
    blaine-wordmark-tests
    PRIVATE
        blaine_wordmark_demo_model
)

target_compile_definitions(
    blaine-wordmark-tests
    PRIVATE
        BLAINE_WORDMARK_SOURCE_PATH="${PROJECT_BINARY_DIR}/apps/wordmark-demo/blaine-wordmark-source.png"
)

target_compile_options(
    blaine-wordmark-tests
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)

add_test(
    NAME wordmark-scene
    COMMAND blaine-wordmark-tests
)

add_test(
    NAME wordmark-export-inventory
    COMMAND bash ${PROJECT_SOURCE_DIR}/tools/wordmark-export/export-wordmark-history.sh --check
)

add_test(
    NAME wordmark-preferred-export
    COMMAND bash ${PROJECT_SOURCE_DIR}/tools/wordmark-export/export-wordmark-preferred.sh --check
)
