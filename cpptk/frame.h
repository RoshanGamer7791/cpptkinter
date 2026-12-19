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

        FrameOpts& bg(const std::string& bg) {
            _bg = bg;
            return *this;
        }

        FrameOpts& borderwidth(int borderwidth) {
            _borderwidth = borderwidth;
            return *this;
        }

        FrameOpts& border(int border) {
            _border = border;
            return *this;
        }

        FrameOpts& relief(const std::string& relief) {
            _relief = relief;
            return *this;
        }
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
