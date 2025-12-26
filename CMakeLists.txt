cmake_minimum_required(VERSION 3.14)

project(PendulumChaos)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

set(DCMAKE_BUILD_TYPE=Release)

set(BUILD_SHARED_LIBS OFF)

#set(CMAKE_EXE_LINKER_FLAGS "-static")

include(FetchContent)
FetchContent_Declare(
    sfml
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG        3.0.x  
)
FetchContent_MakeAvailable(sfml)

file(GLOB_RECURSE SOURCES "src/*.cpp")
add_executable(PendulumChaos ${SOURCES})

target_include_directories(PendulumChaos PRIVATE 
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/pendulums
    ${CMAKE_SOURCE_DIR}/src/pendulums/simple
    ${CMAKE_SOURCE_DIR}/src/pendulums/complex
    ${CMAKE_SOURCE_DIR}/src/pendulums/builder
)

target_link_libraries(PendulumChaos PRIVATE sfml-graphics sfml-window sfml-system)
