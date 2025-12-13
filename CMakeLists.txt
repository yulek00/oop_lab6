cmake_minimum_required(VERSION 3.10)
project(dungeon_editor CXX)

find_package(GTest CONFIG REQUIRED)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
include_directories(include)

set(SOURCE_FILES
    src/NPC.cpp
    src/NPC_factory.cpp
    src/observer.cpp
    src/position.cpp
    src/visitor.cpp
    src/world.cpp
)

add_executable(dungeon_editor main.cpp ${SOURCE_FILES})

add_executable(dungeon_tests 
    tests/tests.cpp  
    ${SOURCE_FILES}
)

target_link_libraries(dungeon_tests PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(dungeon_tests)