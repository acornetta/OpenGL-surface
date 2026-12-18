cmake_minimum_required(VERSION 3.15)
project(lab06 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(lab06
        main.cpp
        Mesh.cpp
        Mesh.h
)

set(FREEGLUT_ROOT "F:/freeglut")
set(FREEGLUT_LIB  "${FREEGLUT_ROOT}/lib/x64/libfreeglut.a")
set(FREEGLUT_DLL  "${FREEGLUT_ROOT}/bin/x64/freeglut.dll")

foreach(f ${FREEGLUT_LIB} ${FREEGLUT_DLL} "${FREEGLUT_ROOT}/include/GL/glut.h")
    if(NOT EXISTS "${f}")
        message(FATAL_ERROR "Файл не найден: ${f}")
    endif()
endforeach()

find_package(OpenGL REQUIRED)

target_include_directories(lab06 PRIVATE ${FREEGLUT_ROOT}/include)
target_link_libraries(lab06 PRIVATE
        ${FREEGLUT_LIB}
        OpenGL::GL
        OpenGL::GLU
)

# Копируем DLL и данные рядом с exe
add_custom_command(TARGET lab06 POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${FREEGLUT_DLL} $<TARGET_FILE_DIR:lab06>
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/data $<TARGET_FILE_DIR:lab06>/data
)