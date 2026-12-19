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
            std::to_string(opts._borderwidth)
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
            std::to_string(opts._borderwidth)
        });
    }
}
