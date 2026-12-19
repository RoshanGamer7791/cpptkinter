//
// Created by Roshan on 18/12/2026.
//

#ifndef CPPTKINTER_WIDGET_H
#define CPPTKINTER_WIDGET_H

#include <string>
#include <unordered_map>
#include <functional>
#include "cpptcl/cpptcl.h"

#if (TCL_MAJOR_VERSION < 9) || (TK_MAJOR_VERSION < 9)
#error "Cannot compile with versions older than Tcl/Tk 9"
#endif

namespace cpptk {
    class Widget;

    struct Event {
        Widget* self;
        std::string widget_path;
        int x = 0;
        int y = 0;
        int x_root = 0;
        int y_root = 0;
        int width = 0;
        int height = 0;
        int button = 0;
        int keycode = 0;
        std::string keysym;
        std::string char_code;
        int state = 0;
        int time = 0;
    };

    struct WidgetOpts {
        std::string _bg = "white";
        WidgetOpts& bg(std::string bg) {
            _bg = bg;
            return *this;
        }
    };

    class Widget {
    protected:
        int widget_num = 0;
        std::string widget_path = ".";
        cpptcl::Interp& interp;
        Widget* master = nullptr;
        int bind_id = 0;
        std::unordered_map<std::string, std::string> owned_bind_cmds;
        virtual int winfo_int(const std::string& type) {
            this->interp.eval_vec({
                "winfo",
                type,
                widget_path
            });

            cpptcl::Obj obj = this->interp.get_obj_result();
            return obj.as_int();
        }

        virtual std::string winfo_string(const std::string& type) {
            this->interp.eval_vec({
                "winfo",
                type,
                widget_path
            });
            return this->interp.get_string_result();
        }

        virtual bool winfo_bool(const std::string& type) {
            this->interp.eval_vec({
                "winfo",
                type,
                widget_path
            });
            cpptcl::Obj obj = this->interp.get_obj_result();
            return obj.as_bool();
        }
    public:
        std::unordered_map<std::string, Widget*> children;
        cpptcl::Interp& get_interp() { return this->interp; };

        Widget(cpptcl::Interp& i): interp(i) {}
        virtual ~Widget() {
            for (const auto& [_, cmd]: this->owned_bind_cmds) {
                this->interp.delete_obj_command(cmd);
            }
        }

        void configure(WidgetOpts& opts) {
            this->interp.eval_vec({
                widget_path,
                "configure",
                "-bg",
                opts._bg
            });
        }

        void config(WidgetOpts& opts) { this->configure(opts); }

        std::string get_widget_num() {
            ++widget_num;
            if (widget_num == 1) {
                return "";
            } else {
                return std::to_string(widget_num);
            }
        }

        std::string get_widget_path() { if (widget_path != ".") {return widget_path + ".";} else {return ".";} }
        void update_idletasks() { int res = this->interp.eval_str("update idletasks"); }
        void update() { int res = this->interp.eval_str("update"); }
        int winfo_width() { return this->winfo_int("width"); }
        int winfo_height() { return this->winfo_int("height"); }
        int winfo_reqwidth() { return this->winfo_int("reqwidth"); }
        int winfo_reqheight() { return this->winfo_int("reqheight"); }
        int winfo_screenwidth() { return this->winfo_int("screenwidth"); }
        int winfo_screenheight() { return this->winfo_int("screenheight"); }
        int winfo_x() { return this->winfo_int("x"); }
        int winfo_y() { return this->winfo_int("y"); }
        int winfo_rootx() { return this->winfo_int("rootx"); }
        int winfo_rooty() { return this->winfo_int("rooty"); }
        int winfo_pointerx() { return this->winfo_int("pointerx"); }
        int winfo_pointery() { return this->winfo_int("pointery"); }
        std::string winfo_geometry() { return this->winfo_string("geometry"); }
        std::string winfo_parent() { return this->winfo_string("parent"); }
        std::string winfo_toplevel() { return this->winfo_string("toplevel"); }
        std::string winfo_class() { return this->winfo_string("class"); }
        std::string winfo_manager() { return this->winfo_string("manager"); }
        bool winfo_exists() { return this->winfo_bool("exists"); }
        bool winfo_ismapped() { return this->winfo_bool("ismapped"); }
        bool winfo_viewable() { return this->winfo_bool("viewable"); }
        void register_widget(const std::string& path, Widget* widget) { this->children[path] = widget; }
        void destroy() { this->interp.eval_vec({"destroy", widget_path}); master->children.erase(widget_path); }
        std::string bind(const std::string& sequence, std::function<void(const Event&)> callback) {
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
        void unbind(const std::string& sequence, const std::string& func_id) {
            Tcl_DeleteCommand(this->interp._interp, func_id.c_str());
            owned_bind_cmds.erase(sequence);
        }
        std::vector<Widget*> winfo_children() {
            std::vector<Widget*> _children;
            _children.reserve(this->children.size());
            for (const auto& [_, widget]: this->children) {
                _children.push_back(widget);
            }
            return _children;
        }
    };
}

#endif //CPPTKINTER_WIDGET_H
