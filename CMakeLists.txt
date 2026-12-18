cmake_minimum_required(VERSION 3.20)

project(BLAGO LANGUAGES CXX)

include(CTest)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(antlr4-runtime CONFIG REQUIRED)

find_package(Threads REQUIRED)

add_executable(blago
    src/main.cpp
    src/errors/BlagoErrorListener.cpp
    src/interpreter/BlagoInterpreter.cpp
    generated/BlagoLexer.cpp
    generated/BlagoParser.cpp
    generated/BlagoBaseVisitor.cpp
    generated/BlagoVisitor.cpp
    src/interpreter/Function.h
)

target_link_libraries(blago PRIVATE antlr4_shared)

target_include_directories(blago PRIVATE
    generated
)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()