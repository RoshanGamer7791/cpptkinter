//
// Created by Roshan on 21/12/2026.
//

#include "button.h"

#include <utility>

namespace cpptk {
    Button::Button(Widget& master, ButtonOpts& opts): BaseWidget(master.get_interp()) {
        auto [font_family, font_size, font_weight] = opts._font;
        this->cmd_name = "cpptk_btn_cb" + master.get_widget_num();
        this->interp.create_obj_command(this->cmd_name, [cmd = opts._command](std::vector<cpptcl::Obj>&) {
            if (cmd) cmd();
        });
        this->widget_path = master.get_widget_path() + "!button" + master.get_widget_num();
        master.register_widget(this->widget_path, this);
        this->interp.eval_vec({
            "button",
            this->widget_path,
            "-bg",
            opts._bg,
            "-fg",
            opts._fg,
            "-text",
            opts._text,
            "-relief",
            opts._relief,
            "-command",
            this->cmd_name
        });
    }

    void Button::configure(ButtonOpts& opts) {
        if (opts._command) {
            this->interp.delete_obj_command(this->cmd_name);
            this->interp.create_obj_command(this->cmd_name, [cmd = opts._command](std::vector<cpptcl::Obj>&) {
                if (cmd) cmd();
            });
        }
        this->interp.eval_vec({
            this->widget_path,
            "configure",
            "-bg",
            opts._bg,
            "-fg",
            opts._fg,
            "-text",
            opts._text,
            "-relief",
            opts._relief,
            "-command",
            this->cmd_name
        });
    }

    ButtonOpts& ButtonOpts::bg(const std::string& bg) {
        _bg = bg;
        return *this;
    }

    ButtonOpts& ButtonOpts::command(std::function<void()> command) {
        _command = std::move(command);
        return *this;
    }

    ButtonOpts& ButtonOpts::fg(const std::string& fg) {
        _fg = fg;
        return *this;
    }

    ButtonOpts& ButtonOpts::font(const std::tuple<std::string, int, std::string>& font) {
        _font = font;
        return *this;
    }

    ButtonOpts& ButtonOpts::relief(const std::string& relief) {
        _relief = relief;
        return *this;
    }

    ButtonOpts& ButtonOpts::text(const std::string& text) {
        _text = text;
        return *this;
    }
} // cpptk