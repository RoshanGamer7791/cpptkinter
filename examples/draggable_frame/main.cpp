//
// Created by Roshan on 20/12/2026.
//

#include "cpptk/cpptk.h"

int main(void) {
    cpptk::Tk root;
    root.title("Draggable Frame Example");
    root.geometry("960x480");
    root.configure(cpptk::WidgetOpts().bg("gray7"));

    // this creates the frame and gives it a red background
    cpptk::Frame test(root, cpptk::FrameOpts().bg("red"));
    // this places the frame at 0, 0 and gives it a size of 100x100
    test.place(cpptk::PlaceOptions().x(0).y(0).width(100).height(100));

    // these are tracking where the mouse first clicked
    int startX = 0;
    int startY = 0;

    // This binds the left mouse click to change the startX and startY variables
    test.bind("<Button-1>", [&](const cpptk::Event& event) {
        startX = event.x; // this sets the startX to the x position of the mouse
        startY = event.y; // this sets the startY to the y position of the mouse
    });

    // This binds the dragging while holding the left mouse button to move the frame
    test.bind("<B1-Motion>", [&](const cpptk::Event& event) {
        int x = test.winfo_x() + event.x - startX; // this calculates the x pos of the frame
        int y = test.winfo_y() + event.y - startY; // this calculates the y pos of the frame
        // this places it at x, y and keeps the size at 100x100
        test.place(cpptk::PlaceOptions().x(x).y(y).width(100).height(100));
    });

    root.mainloop();
    return 0;
}