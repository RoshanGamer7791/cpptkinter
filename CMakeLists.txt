cmake_minimum_required(VERSION 3.20)

project(cpptkinter)

find_package(TCL)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if (NOT ${TCLTK_FOUND})
    find_path(TCL_INCLUDE_PATH NAMES tcl.h)
    find_library(TCL_LIBRARY NAMES tcl90)
    find_path(TK_INCLUDE_PATH NAMES tk.h)
    find_library(TK_LIBRARY NAMES tcl9tk90)
endif ()

add_library(cpptcl cpptcl/cpptcl.cpp cpptcl/cpptcl.h)

target_include_directories(cpptcl PUBLIC ${TCL_INCLUDE_PATH}  ${TK_INCLUDE_PATH} ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(cpptcl PUBLIC ${TCL_LIBRARY} ${TK_LIBRARY})

add_library(cpptk cpptk/widget.h
        cpptk/Win.h
        cpptk/cpptk.h
        cpptk/Tk.cpp
        cpptk/Tk.h
        cpptk/Toplevel.cpp
        cpptk/Toplevel.h
        cpptk/basewidget.cpp
        cpptk/basewidget.h
        cpptk/frame.cpp
        cpptk/frame.h
        cpptk/widget.cpp
        cpptk/Win.cpp
        cpptk/label.cpp
        cpptk/label.h
        cpptk/button.cpp
        cpptk/button.h
        cpptk/canvas.cpp
        cpptk/canvas.h)

set_target_properties(cpptk PROPERTIES LINKER_LANGUAGE CXX)

target_include_directories(cpptk PUBLIC ${TCL_INCLUDE_PATH}  ${TK_INCLUDE_PATH} ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(cpptk PUBLIC ${TCL_LIBRARY} ${TK_LIBRARY} cpptcl)

add_executable(example_win examples/window/main.cpp)
target_link_libraries(example_win PRIVATE cpptk)

add_executable(example_toplevel examples/toplevel/main.cpp)
target_link_libraries(example_toplevel PRIVATE cpptk)

add_executable(example_draggable_frame examples/draggable_frame/main.cpp)
target_link_libraries(example_draggable_frame PRIVATE cpptk)

add_executable(example_label examples/label/main.cpp)
target_link_libraries(example_label PRIVATE cpptk)

add_executable(example_tk_test examples/tk_test/main.cpp)
target_link_libraries(example_tk_test PRIVATE cpptk)
