//
// Created by Roshan on 19/12/2026.
//

#ifndef CPPTKINTER_FRAME_H
#define CPPTKINTER_FRAME_H

#include "basewidget.h"

namespace cpptk {
    struct FrameOpts {
        std::string _bg = "white";
        int _borderwidth = 0;
        int& _border = _borderwidth;
        std::string _relief = "flat";
        int _hightlightthickness = 0;
        std::string _highlightcolor = "white";

        FrameOpts& bg(const std::string& bg);
        FrameOpts& borderwidth(int borderwidth);
        FrameOpts& border(int border);
        FrameOpts& relief(const std::string& relief);
        FrameOpts& hightlightthickness(int hightlightthickness);
        FrameOpts& highlightcolor(const std::string& highlightcolor);
    };

    class Frame: public BaseWidget {
    private:
        cpptcl::Interp owned_interp;
    public:
        Frame(Widget& master, const FrameOpts& opts);
        void configure(FrameOpts& opts);
        void config(FrameOpts& opts) {this->configure(opts);}
    };
}

#endif //CPPTKINTER_FRAME_H
