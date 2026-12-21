//
// Created by Roshan on 21/12/2026.
//

#ifndef CPPTKINTER_BUTTON_H
#define CPPTKINTER_BUTTON_H

#include "basewidget.h"

namespace cpptk {
    struct ButtonOpts {
        std::string _text;
        std::string _bg = "white";
        std::string _fg = "black";
        std::string _relief = "flat";
        std::tuple<std::string, int, std::string> _font = {"Arial", 10, "normal"};
        std::function<void()> _command;

        ButtonOpts& text(const std::string& text);
        ButtonOpts& bg(const std::string& bg);
        ButtonOpts& fg(const std::string& fg);
        ButtonOpts& relief(const std::string& relief);
        ButtonOpts& font(const std::tuple<std::string, int, std::string>& font);
        ButtonOpts& command(std::function<void()> command);
    };

    class Button: public BaseWidget {
    private:
        std::string cmd_name;
    public:
        Button(Widget& master, ButtonOpts& opts);
        void configure(ButtonOpts& opts);
        void config(ButtonOpts& opts) {this->configure(opts);}
    };
} // cpptk

#endif //CPPTKINTER_BUTTON_H
