cmake_minimum_required(VERSION 3.20)

project(
    blaine_av_studio
    VERSION 0.0.1
    DESCRIPTION "blAIne Audio & Visual Studio"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)

add_subdirectory(engine)
add_subdirectory(apps/studio)
add_subdirectory(apps/wordmark-demo)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
