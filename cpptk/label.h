//
// Created by Roshan on 20/12/2026.
//

#ifndef CPPTKINTER_LABEL_H
#define CPPTKINTER_LABEL_H

#include "basewidget.h"
#include <tuple>

namespace cpptk {
    struct LabelOpts {
        std::string _text;
        std::string _bg = "white";
        std::string _fg = "black";
        std::tuple<std::string, int, std::string> _font = {"Arial", 10, "normal"};
        char _anchor = 'w';
        std::string _justify = "left";
        int _wraplength = 300;

        LabelOpts& text(const std::string& text);
        LabelOpts& bg(const std::string& bg);
        LabelOpts& fg(const std::string& fg);
        LabelOpts& font(std::tuple<std::string, int, std::string> font);
        LabelOpts& anchor(char anchor);
        LabelOpts& justify(std::string justify);
        LabelOpts& wraplength(int wraplength);
    };

    class Label: public BaseWidget {
    private:
        cpptcl::Interp owned_interp;
    public:
        Label(Widget& master, LabelOpts& opts);
        void configure(LabelOpts& opts);
    };
}

#endif //CPPTKINTER_LABEL_H
