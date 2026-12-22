//
// Created by Roshan on 21/12/2026.
//

#ifndef CPPTKINTER_CANVAS_H
#define CPPTKINTER_CANVAS_H

#include "basewidget.h"
#include <utility>
#include <tuple>

namespace cpptk {
    class Canvas;

    struct CanvasItemOpts {
        std::vector<std::pair<int, int>> _cords;
        std::string _fill = "white";
        std::string _outline = "black";
        double _width = 1;
        std::string _text;
        std::tuple<std::string, int, std::string> _font = {"Arial", 10, "normal"};
        bool _smooth = false;

        CanvasItemOpts& cords(const std::vector<std::pair<int, int>>& cords);
        CanvasItemOpts& fill(const std::string& fill);
        CanvasItemOpts& outline(const std::string& outline);
        CanvasItemOpts& width(double width);
        CanvasItemOpts& text(const std::string& text);
        CanvasItemOpts& font(const std::tuple<std::string, int, std::string>& font);
        CanvasItemOpts& smooth(bool smooth);
    };

    class CanvasItem {
    protected:
        cpptcl::Interp& interp;
        std::string master_path;
        int id = 0;
        CanvasItemOpts prev_settings;
    public:
        CanvasItem(Canvas& master);
        virtual ~CanvasItem();
        void move(int dx, int dy);
        void moveto(int x, int y);
        void destroy();
        void raise();
        void lower();
        virtual void config(CanvasItemOpts& opts);
    };

    class CanvasRect: public CanvasItem {
    public:
        CanvasRect(Canvas& master, const CanvasItemOpts& opts);
        void config(CanvasItemOpts& opts) override;
    };

    class CanvasOval: public CanvasItem {
    public:
        CanvasOval(Canvas& master, const CanvasItemOpts& opts);
        void config(CanvasItemOpts& opts) override;
    };

    class CanvasText: public CanvasItem {
    public:
        CanvasText(Canvas& master, const CanvasItemOpts& opts);
        void config(CanvasItemOpts& opts) override;
    };

    class CanvasPolygon: public CanvasItem {
    public:
        CanvasPolygon(Canvas& master, const CanvasItemOpts& opts);
        void config(CanvasItemOpts& opts) override;
    };

    struct CanvasOpts {
        std::string _bg = "white";
        int _highlightthickness = 0;
        int _borderwidth = 0;
        std::string _highlightcolor = "white";
        std::string _relief = "flat";

        CanvasOpts& bg(const std::string& bg);
        CanvasOpts& highlightthickness(int highlightthickness);
        CanvasOpts& borderwidth(int borderwidth);
        CanvasOpts& highlightcolor(const std::string& highlightcolor);
        CanvasOpts& relief(const std::string& relief);
    };

    class Canvas: public BaseWidget {
    public:
        Canvas(Widget& master, CanvasOpts& opts);
        void configure(CanvasOpts& opts);
    };
}

#endif //CPPTKINTER_CANVAS_H
