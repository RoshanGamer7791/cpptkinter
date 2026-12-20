//
// Created by Roshan on 19/12/2026.
//

#ifndef CPPTKINTER_BASEWIDGET_H
#define CPPTKINTER_BASEWIDGET_H

#include "widget.h"

namespace cpptk {
    struct PackOptions {
        std::string _side = "top";
        std::string _fill = "none";
        bool _expand = false;
        int _padx = 0;
        int _pady = 0;

        PackOptions& side(const std::string& side);
        PackOptions& fill(const std::string& fill);
        PackOptions& expand(bool expand);
        PackOptions& padx(int padx);
        PackOptions& pady(int pady);
    };

    struct GridOptions {
        int _row = 0;
        int _col = 0;

        GridOptions& row(int row);
        GridOptions& column(int col);
    };

    struct PlaceOptions {
        int _x = 0;
        int _y = 0;
        int _width = 0;
        int _height = 0;

        PlaceOptions& x(int x);
        PlaceOptions& y(int y);
        PlaceOptions& width(int width);
        PlaceOptions& height(int height);
    };

    class BaseWidget: public Widget {
    public:
        using Widget::Widget;
        void pack(PackOptions& pack_options);
        void pack_forget();
        void pack_propagate(bool propagate);
        void grid(GridOptions& grid_options);
        void grid_forget();
        void grid_propagate(bool propagate);
        void place(PlaceOptions& place_options);
        void place_forget();
        void place_propagate(bool propagate);
    };
}

#endif //CPPTKINTER_BASEWIDGET_H
