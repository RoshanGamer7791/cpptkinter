//
// Created by Roshan on 19/12/2026.
//

#include "frame.h"

namespace cpptk {
    Frame::Frame(Widget& master, const FrameOpts& opts): BaseWidget(owned_interp) {
        owned_interp.destroy();
        owned_interp = master.get_interp();
        widget_path = master.get_widget_path() + "!frame" + master.get_widget_num();
        owned_interp.eval_vec({
            "frame",
            widget_path,
            "-bg",
            opts._bg,
            "-relief",
            opts._relief,
            "-borderwidth",
            std::to_string(opts._borderwidth),
            "-hightlightthickness",
            std::to_string(opts._hightlightthickness),
            "-highlightcolor",
            opts._highlightcolor
        });
        master.register_widget(widget_path, this);
    }

    void Frame::configure(FrameOpts& opts) {
        owned_interp.eval_vec({
            widget_path,
            "configure",
            "-bg",
            opts._bg,
            "-relief",
            opts._relief,
            "-borderwidth",
            std::to_string(opts._borderwidth),
            "-hightlightthickness",
            std::to_string(opts._hightlightthickness),
            "-highlightcolor",
            opts._highlightcolor
        });
    }

    FrameOpts& FrameOpts::bg(const std::string& bg) {
        _bg = bg;
        return *this;
    }

    FrameOpts& FrameOpts::borderwidth(int borderwidth) {
        _borderwidth = borderwidth;
        return *this;
    }

    FrameOpts& FrameOpts::border(int border) {
        _border = border;
        return *this;
    }

    FrameOpts& FrameOpts::relief(const std::string& relief) {
        _relief = relief;
        return *this;
    }

    FrameOpts& FrameOpts::highlightcolor(const std::string& highlightcolor) {
        _highlightcolor = highlightcolor;
        return *this;
    }

    FrameOpts& FrameOpts::hightlightthickness(int hightlightthickness) {
        _hightlightthickness = hightlightthickness;
        return *this;
    }
}
