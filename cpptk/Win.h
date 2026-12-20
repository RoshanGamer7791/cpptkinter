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
        void wm_void(const std::string& type);
    public:
        using Widget::Widget;
        ~BaseWindow() override;
        std::string geometry(const std::string& geometry = "");
        std::string title(const std::string& title = "");
        static void mainloop() { Tk_MainLoop(); }
        void resizeable(bool x, bool y);
        void destroy() override;
        void withdraw() {this->wm_void("withdraw");}
        void deiconify() {this->wm_void("deiconify");}
        void iconify() {this->wm_void("iconify");}
        void protocol(const std::string& name, std::function<void()> func);
    };
}

#endif //CPPTKINTER_WIN_H
