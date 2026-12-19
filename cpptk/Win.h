//
// Created by Roshan on 18/12/2026.
//

#ifndef CPPTKINTER_WIN_H
#define CPPTKINTER_WIN_H

#include <tk.h>
#include "widget.h"

namespace cpptk {
    class BaseWindow: public cpptk::Widget {
    protected:
        int proto_id = 0;
        std::unordered_map<std::string, std::string> owned_protocol_cmds;
    public:
        using Widget::Widget;
        ~BaseWindow() override {
            for (const auto& [_, cmds]: this->owned_protocol_cmds) {
                this->interp.delete_obj_command(cmds);
            }
            for (const auto& [_, cmds]: this-> owned_bind_cmds) {
                this->interp.delete_obj_command(cmds);
            }
        }
        std::string geometry(const std::string& geometry = "") {
            if (geometry.length() > 0) {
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
        std::string title(const std::string& title = "") {
            if (title.length() > 0) {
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

        void mainloop() { Tk_MainLoop(); }

        void resizeable(bool x, bool y) {
            this->interp.eval_vec({
                "wm",
                "resizable",
                widget_path,
                std::to_string(x),
                std::to_string(y)
            });
        }

        void withdraw() {
            this->interp.eval_vec({
                "wm",
                "withdraw",
                widget_path
            });
        }

        void deiconify() {
            this->interp.eval_vec({
                "wm",
                "deiconify",
                widget_path
            });
        }

        void iconify() {
            this->interp.eval_vec({
                "wm",
                "iconify",
                widget_path
            });
        }

        void protocol(const std::string& name, std::function<void()> func) {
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
    };
}

#endif //CPPTKINTER_WIN_H
