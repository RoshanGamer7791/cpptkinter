//
// Created by Roshan on 20/12/2026.
//

#include "Win.h"

namespace cpptk {
    BaseWindow::~BaseWindow() {
        for (const auto& [_, cmds]: this->owned_protocol_cmds) {
            this->interp.delete_obj_command(cmds);
        }
    }

    std::string BaseWindow::geometry(const std::string& geometry) {
        if (!geometry.empty()) {
            this->interp.eval_vec({
                "wm",
                "geometry",
                widget_path,
                geometry
            });
            return "";
        }
        this->interp.eval_vec({
            "wm",
            "geometry",
            widget_path
        });

        return this->interp.get_string_result();
    }

    std::string BaseWindow::title(const std::string& title) {
        if (!title.empty()) {
            this->interp.eval_vec({
                "wm",
                "title",
                widget_path,
                title
            });
            return "";
        }
        this->interp.eval_vec({
            "wm",
            "title",
            widget_path
        });

        return this->interp.get_string_result();
    }

    void BaseWindow::wm_void(const std::string& type) {
        this->interp.eval_vec({
            "wm",
            type,
            widget_path
        });
    }

    void BaseWindow::resizeable(bool x, bool y) {
        this->interp.eval_vec({
            "wm",
            "resizable",
            widget_path,
            std::to_string(x),
            std::to_string(y)
        });
    }

    void BaseWindow::protocol(const std::string& name, std::function<void()> func) {
        std::string cmd = "cpptk_proto_" + std::to_string(++this->proto_id);
        if (auto it = this->owned_protocol_cmds.find(name); it != this->owned_protocol_cmds.end()) {
            this->interp.delete_obj_command(it->second);
            this->owned_protocol_cmds.erase(it);
        }
        if (!func) {
            this->interp.eval_vec({"wm", "protocol", widget_path, name, ""});
            return;
        }

        this->interp.create_obj_command(cmd, [cb = std::move(func)](std::vector<cpptcl::Obj> args) {
            cb();
        });

        this->owned_protocol_cmds[name] = cmd;
        this->interp.eval_vec({"wm", "protocol", widget_path, name, cmd});
    }

    void BaseWindow::destroy() {
        for (const auto& [_, cmd_name]: this->owned_protocol_cmds) {
            this->interp.delete_obj_command(cmd_name);
        }
        Widget::destroy();
    }
}
