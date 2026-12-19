# cpptkinter

A library that contains a tkinter-like wrapper for Tk

This library contains:
* cpptcl (This is the Tcl Wrapper)
* cpptk (This is the Tk Wrapper)

## Code example

```c++
#include <cpptk/cpptk.h>

int main() {
    cpptk::Tk root;
    root.title("Test"); // sets the title
    root.geometry("960x480"); // sets the size in WxH format
    root.mainloop(); // starts the mainloop
    return 0; // returns that it ran successfully
}
```

## Build instructions

1. Install dependencies like CMake and **Tcl/Tk 9.0**
2. Download the source code by cloning the repo
3. Run `cmake -B build`
4. And finally run `cmake --build build`