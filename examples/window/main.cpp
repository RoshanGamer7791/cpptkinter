//
// Created by Roshan on 20/12/2026.
//

#include "cpptk/cpptk.h"

int main() {
    cpptk::Tk root;
    root.title("Window Example"); // this sets the title and is able to get the title like in tkinter
    root.geometry("960x480"); // this sets the widthxheight of the window and can get the geometry line in python tkinter
    root.configure(cpptk::WidgetOpts().bg("gray7")); // this sets the window background
    root.mainloop(); // starts the mainloop like in tkinter
    return 0;
}
