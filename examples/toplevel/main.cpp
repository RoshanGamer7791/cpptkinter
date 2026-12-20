//
// Created by Roshan on 20/12/2026.
//

#include "cpptk/cpptk.h"

int main(void) {
    cpptk::Tk root;
    root.title("Main Window");
    root.geometry("400x400");
    root.configure(cpptk::WidgetOpts().bg("gray7"));

    cpptk::Toplevel toplevel(root); // this creates the toplevel
    toplevel.title("Toplevel"); // this sets the title
    toplevel.geometry("400x400"); // this sets the width and height
    toplevel.configure(cpptk::WidgetOpts().bg("gray7")); // this sets the background

    root.mainloop();
    return 0;
}

