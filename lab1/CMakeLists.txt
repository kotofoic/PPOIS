cmake_minimum_required(VERSION 3.20)
project(ppois_lab1 VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(LAB1_BUILD_TESTS "Собирать unit-тесты" ON)
option(LAB1_ENABLE_COVERAGE "Собирать с инструментированием покрытия (gcc/clang)" OFF)
option(LAB1_ENABLE_CLANG_TIDY "Проверять код clang-tidy во время сборки" OFF)

if(MSVC)
    add_compile_options(/W4 /utf-8)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

if(LAB1_ENABLE_COVERAGE)
    add_compile_options(--coverage -O0 -g)
    add_link_options(--coverage)
endif()

# ---------- Вариант 1.1: Вектор ----------
add_library(vector3d vector/src/Vector3D.cpp)
target_include_directories(vector3d PUBLIC vector/include)

add_library(vector_menu vector/app/VectorMenu.cpp)
target_include_directories(vector_menu PUBLIC vector/app)
target_link_libraries(vector_menu PUBLIC vector3d)

add_executable(vector_app vector/app/main.cpp)
target_link_libraries(vector_app PRIVATE vector_menu)

# ---------- Вариант 1.8.1: Машина Поста ----------
add_library(post_machine_lib
    post_machine/src/Tape.cpp
    post_machine/src/Carriage.cpp
    post_machine/src/Command.cpp
    post_machine/src/Program.cpp
    post_machine/src/PostMachine.cpp
    post_machine/src/MachineFileParser.cpp
    post_machine/src/TextUtils.cpp)
target_include_directories(post_machine_lib
    PUBLIC post_machine/include
    PRIVATE post_machine/src)

add_library(post_machine_cli post_machine/app/PostMachineCli.cpp)
target_include_directories(post_machine_cli PUBLIC post_machine/app)
target_link_libraries(post_machine_cli PUBLIC post_machine_lib)

add_executable(post_machine post_machine/app/main.cpp)
target_link_libraries(post_machine PRIVATE post_machine_cli)

# ---------- Статический анализ ----------
if(LAB1_ENABLE_CLANG_TIDY)
    find_program(CLANG_TIDY_EXE NAMES clang-tidy REQUIRED)
    set_target_properties(vector3d vector_menu vector_app
                          post_machine_lib post_machine_cli post_machine
                          PROPERTIES CXX_CLANG_TIDY "${CLANG_TIDY_EXE}")
endif()

# ---------- Документация (цель docs) ----------
find_package(Doxygen QUIET)
if(DOXYGEN_FOUND)
    add_custom_target(docs
        COMMAND ${DOXYGEN_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        COMMENT "Генерация документации Doxygen")
endif()

# ---------- Установка (используется при сборке релиза) ----------
install(TARGETS vector_app post_machine RUNTIME DESTINATION bin)
install(DIRECTORY post_machine/examples/ DESTINATION examples)

# ---------- Тесты ----------
if(LAB1_BUILD_TESTS)
    # Используем установленный GoogleTest, иначе скачиваем его при конфигурации.
    find_package(GTest QUIET)
    if(NOT GTest_FOUND)
        include(FetchContent)
        FetchContent_Declare(googletest
            GIT_REPOSITORY https://github.com/google/googletest.git
            GIT_TAG v1.15.2
            GIT_SHALLOW TRUE)
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
        set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
        FetchContent_MakeAvailable(googletest)
    endif()

    enable_testing()
    add_executable(lab1_tests
        tests/Vector3DTest.cpp
        tests/VectorMenuTest.cpp
        tests/TapeTest.cpp
        tests/CarriageTest.cpp
        tests/CommandTest.cpp
        tests/ProgramTest.cpp
        tests/PostMachineTest.cpp
        tests/MachineFileParserTest.cpp
        tests/PostMachineCliTest.cpp)
    target_link_libraries(lab1_tests PRIVATE vector_menu post_machine_cli GTest::gtest_main)
    target_compile_definitions(lab1_tests PRIVATE
        LAB1_EXAMPLES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/post_machine/examples")

    include(GoogleTest)
    gtest_discover_tests(lab1_tests)
endif()
