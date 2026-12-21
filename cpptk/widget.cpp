//
// Created by Roshan on 20/12/2026.
//

#include "widget.h"

namespace cpptk {
    std::string Widget::bind(const std::string& sequence, std::function<void(const Event&)> callback) {
        std::string cmd = "cpptk_bind_" + std::to_string(++bind_id);

        struct Payload {
            Widget* self;
            std::function<void(const Event&)> cb;
        };

        Payload* data = new Payload{this, std::move(callback)};

        if (auto it = this->owned_bind_cmds.find(sequence); it != this->owned_bind_cmds.end()) {
            this->interp.delete_obj_command(it->second);
            this->owned_bind_cmds.erase(it);
        }

        Tcl_CreateObjCommand(
            this->interp._interp,
            cmd.c_str(),
            [](ClientData cd, Tcl_Interp*, int, Tcl_Obj* const objv[]) -> int {
                auto* p = static_cast<Payload*>(cd);
                auto& ip = p->self->interp;

                auto parse_ev_int = [&](Tcl_Obj* obj) -> int {
                    std::string s = cpptcl::Obj(ip, obj).as_string();
                    if (s == "??") return 0; // Or -1 if you want to distinguish "not applicable"
                    return cpptcl::Obj(ip, obj).as_int();
                };

                Event ev{
                    p->self,
                    cpptcl::Obj(ip, objv[1]).as_string(),
                    parse_ev_int(objv[2]),
                    parse_ev_int(objv[3]),
                    parse_ev_int(objv[4]),
                    parse_ev_int(objv[5]),
                    parse_ev_int(objv[6]),
                    parse_ev_int(objv[7]),
                    parse_ev_int(objv[8]),
                    parse_ev_int(objv[9]),
                    cpptcl::Obj(ip, objv[10]).as_string(),
                    cpptcl::Obj(ip, objv[11]).as_string(),
                    parse_ev_int(objv[12]),
                    parse_ev_int(objv[13])
                };

                p->cb(ev);
                return TCL_OK;
            },
            data,
            [](ClientData cd) {
                delete static_cast<Payload*>(cd);
            }
        );

        std::string script = cmd + " {%W} %x %y %X %Y %w %h %b %k {%K} {%A} %s %t";

        owned_bind_cmds[sequence] = cmd;
        this->interp.eval_vec({"bind", widget_path, sequence, script});

        return cmd;
    }

    std::vector<Widget*> Widget::winfo_children() {
        std::vector<Widget*> _children;
        _children.reserve(this->children.size());
        for (const auto& [_, widget]: this->children) {
            _children.push_back(widget);
        }
        return _children;
    }

    std::string Widget::get_widget_num() {
        ++widget_num;
        if (widget_num == 1) {
            return "";
        } else {
            return std::to_string(widget_num);
        }
    }

    bool Widget::winfo_bool(const std::string& type) {
        this->interp.eval_vec({
            "winfo",
            type,
            widget_path
        });
        cpptcl::Obj obj = this->interp.get_obj_result();
        return obj.as_bool();
    }

    std::string Widget::winfo_string(const std::string& type) {
        this->interp.eval_vec({
            "winfo",
            type,
            widget_path
        });
        return this->interp.get_string_result();
    }

    int Widget::winfo_int(const std::string& type) {
        this->interp.eval_vec({
            "winfo",
            type,
            widget_path
        });

        cpptcl::Obj obj = this->interp.get_obj_result();
        return obj.as_int();
    }

    void Widget::configure(WidgetOpts& opts) {
        this->interp.eval_vec({
            widget_path,
            "configure",
            "-bg",
            opts._bg
        });
    }

    Widget::~Widget() {
        for (const auto& [_, cmd]: this->owned_bind_cmds) {
            this->interp.delete_obj_command(cmd);
        }
    }

    void Widget::unbind(const std::string& sequence, const std::string& func_id) {
        Tcl_DeleteCommand(this->interp._interp, func_id.c_str());
        owned_bind_cmds.erase(sequence);
    }

    WidgetOpts& WidgetOpts::bg(std::string bg) {
        _bg = bg;
        return *this;
    }

    void Widget::destroy() {
        for (Widget* widget: this->winfo_children()) widget->destroy();
        this->children.clear();
        for (const auto& [_, cmd_name]: this->owned_bind_cmds) {
            this->interp.delete_obj_command(cmd_name);
        }

        if (!this->widget_path.empty()) {
            this->interp.eval_vec({"destroy", widget_path});
            this->widget_path.clear();
        }
        if (this->master) master->children.erase(widget_path);
    }
}
