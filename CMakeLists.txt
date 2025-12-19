cmake_minimum_required(VERSION 3.28)

project(manage
    LANGUAGES CXX
    VERSION 1.0.0
    DESCRIPTION "Computer Room reservation system"
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED false)
set(CMAKE_CXX_EXTENSIONS false)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)


aux_source_directory(${PROJECT_SOURCE_DIR}/src SRC)

add_executable(${PROJECT_NAME} ${SRC})

target_include_directories(${PROJECT_NAME} PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)
