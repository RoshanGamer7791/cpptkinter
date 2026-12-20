//
// Created by Roshan on 20/12/2026.
//

#include "label.h"

namespace cpptk {
    LabelOpts& LabelOpts::text(const std::string& text) {
        _text = text;
        return *this;
    }

    LabelOpts& LabelOpts::bg(const std::string& bg) {
        _bg = bg;
        return *this;
    }

    LabelOpts& LabelOpts::fg(const std::string& fg) {
        _fg = fg;
        return *this;
    }

    LabelOpts& LabelOpts::anchor(char anchor) {
        _anchor = anchor;
        return *this;
    }

    LabelOpts& LabelOpts::justify(std::string justify) {
        _justify = justify;
        return *this;
    }

    LabelOpts& LabelOpts::font(std::tuple<std::string, int, std::string> font) {
        _font = font;
        return *this;
    }

    LabelOpts& LabelOpts::wraplength(int wraplength) {
        _wraplength = wraplength;
        return *this;
    }

    Label::Label(Widget& master, LabelOpts& opts): BaseWidget(owned_interp) {
        owned_interp.destroy();
        owned_interp = master.get_interp();
        widget_path = master.get_widget_path() + "!label" + master.get_widget_num();
        auto [font_family, font_size, font_weight] = opts._font;
        owned_interp.eval_vec({
            "label",
            widget_path,
            "-bg",
            opts._bg,
            "-fg",
            opts._fg,
            "-font",
            "\"" + font_family + "\" " + std::to_string(font_size) + " " + font_weight,
            "-anchor",
            std::string{opts._anchor},
            "-justify",
            opts._justify,
            "-wraplength",
            std::to_string(opts._wraplength),
            "-text",
            opts._text
        });
        master.register_widget(widget_path, this);
    }

    void Label::configure(LabelOpts& opts) {
        auto [font_family, font_size, font_weight] = opts._font;
        owned_interp.eval_vec({
            widget_path,
            "configure",
            "-bg",
            opts._bg,
            "-fg",
            opts._fg,
            "-font",
            "\"" + font_family + "\" " + std::to_string(font_size) + " " + font_weight,
            "-anchor",
            std::string{opts._anchor},
            "-justify",
            opts._justify,
            "-wraplength",
            std::to_string(opts._wraplength),
            "-text",
            opts._text
        });
    }
}
