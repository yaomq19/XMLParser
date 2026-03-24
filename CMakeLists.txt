cmake_minimum_required(VERSION 3.20)
project(xmlparser LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(xmlparser STATIC
    src/xmlparser/xmlparser.cpp
    src/xmlparser/sax.cpp
)
target_include_directories(xmlparser
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(xmlparser_example
    example/main.cpp
)
target_link_libraries(xmlparser_example PRIVATE xmlparser)
