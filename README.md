# cpptkinter

A library that contains a tkinter-like wrapper for Tk in C++

This library contains:
* cpptcl (This is the Tcl Wrapper)
* cpptk (This is the Tk Wrapper)

## Examples

* Window (Shows you how to create a window)
* Toplevel (Shows you how to create a toplevel)
* Draggable Frame (Shows you how to create a frame and make it draggable)
* Label (Shows you how to create a label)
* Tk Test (Shows you a window showing the Tcl and Tk version just like pythons tkinter test)

## Build instructions

1. Install dependencies like CMake and **Tcl/Tk 9.0**
2. Download the source code by cloning the repo
3. Run `cmake -B build` for debug mode or `cmake -B build -DCMAKE_BUILD_TYPE=Release` for release mode
4. And finally run `cmake --build build` for debug mode or `cmake --build build --config Release` for release mode
