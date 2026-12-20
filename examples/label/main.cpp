//
// Created by Roshan on 20/12/2026.
//

#include "cpptk/cpptk.h"

int main(void) {
    cpptk::Tk root;
    root.title("Label Example");
    root.geometry("400x400");
    root.configure(cpptk::WidgetOpts().bg("gray7"));

    /* This creates the label,
     * sets the text to test,
     * sets the background color to gray7,
     * sets the text color to white,
     * and sets the font to arial at 50px in bold
     */
    cpptk::Label test(
        root,
        cpptk::LabelOpts().text("test").bg("gray7").fg("white").font({"Arial", 50, "bold"})
    );

    // this makes it fill in x, y and puts it on the top of the window
    test.pack(cpptk::PackOptions().fill("both").side("top"));

    root.mainloop();
}
