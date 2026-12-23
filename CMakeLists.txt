cmake_minimum_required(VERSION 3.21)
project(BikeRent LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
if(MSVC)
    add_compile_options(/W4 /utf-8)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
else()
    add_compile_options(-Wall -Wextra)
endif()

add_library(core STATIC bike.c input.c menus.c rental.c reports.c session.c terminal.c)
target_include_directories(core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
if(NOT WIN32)
    target_link_libraries(core PUBLIC m)
endif()

add_executable(BikeRent main.c)
target_link_libraries(BikeRent PRIVATE core)
set_target_properties(BikeRent PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/$<CONFIG>"
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
foreach(data Bicicletas_instalacao Tarifario_instalacao)
    add_custom_command(TARGET BikeRent POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/${data}" "$<TARGET_FILE_DIR:BikeRent>"
        VERBATIM)
endforeach()

include(CTest)
if(BUILD_TESTING)
    add_executable(testes tests/testes.c)
    target_link_libraries(testes PRIVATE core)
    file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/amostras")
    configure_file(Tarifario_instalacao amostras/Tarifario_instalacao COPYONLY)
    add_test(NAME funcoes COMMAND testes)
    set_tests_properties(funcoes PROPERTIES WORKING_DIRECTORY "${CMAKE_BINARY_DIR}/amostras")
    find_package(Python3 COMPONENTS Interpreter)
    if(Python3_Interpreter_FOUND)
        add_test(NAME fluxos COMMAND "${Python3_EXECUTABLE}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/fluxos.py"
            ${CMAKE_CROSSCOMPILING_EMULATOR} "$<TARGET_FILE:BikeRent>")
    endif()
endif()
