//
// Created by Roshan on 18/12/2026.
//

#include "cpptk/cpptk.h"
#include <iostream>

int main() {
    try {
        cpptk::Tk root;
        root.title("Test");
        root.geometry("960x480");
        root.configure(cpptk::WidgetOpts().bg("gray7"));
        int startX = 0;
        int startY = 0;
        cpptk::Frame test(root, cpptk::FrameOpts().bg("red"));
        test.bind("<Button-1>", [&](const cpptk::Event& event) {
            startX = event.x;
            startY = event.y;
        });
        test.bind("<B1-Motion>", [&](const cpptk::Event& event) {
            int x = test.winfo_x() + event.x - startX;
            int y = test.winfo_y() + event.y - startY;
            test.place(cpptk::PlaceOptions().x(x).y(y).width(100).height(100));
        });
        test.place(cpptk::PlaceOptions().x(0).y(0).width(100).height(100));
        root.mainloop();
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << std::endl;
    }
    return 0;
}
