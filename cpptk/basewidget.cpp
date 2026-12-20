//
// Created by Roshan on 19/12/2026.
//

#include "basewidget.h"

namespace cpptk {
    void BaseWidget::pack_forget() {
        this->interp.eval_vec({
            "pack",
            "forget",
            widget_path
        });
    }

    void BaseWidget::pack_propagate(bool propagate) {
        this->interp.eval_vec({
            "pack",
            "propagate",
            widget_path,
            std::to_string(propagate)
        });
    }

    void BaseWidget::pack(PackOptions& pack_options) {
        this->interp.eval_vec({
            "pack",
            widget_path,
            "-side",
            pack_options._side,
            "-fill",
            pack_options._fill,
            "-expand",
            std::to_string(pack_options._expand),
            "-padx",
            std::to_string(pack_options._padx),
            "-pady",
            std::to_string(pack_options._pady)
        });
    }

    void BaseWidget::grid_forget() {
        this->interp.eval_vec({
            "grid",
            "forget",
            widget_path
        });
    }

    void BaseWidget::grid_propagate(bool propagate) {
        this->interp.eval_vec({
            "grid",
            "propagate",
            widget_path,
            std::to_string(propagate)
        });
    }

    void BaseWidget::grid(GridOptions& grid_options) {
        this->interp.eval_vec({
            "grid",
            widget_path,
            "-row",
            std::to_string(grid_options._row),
            "-column",
            std::to_string(grid_options._col)
        });
    }

    void BaseWidget::place_forget() {
        this->interp.eval_vec({
            "place",
            "forget",
            widget_path
        });
    }

    void BaseWidget::place_propagate(bool propagate) {
        this->interp.eval_vec({
            "place",
            "propagate",
            widget_path,
            std::to_string(propagate)
        });
    }

    void BaseWidget::place(PlaceOptions& place_options) {
        this->interp.eval_vec({
            "place",
            widget_path,
            "-x",
            std::to_string(place_options._x),
            "-y",
            std::to_string(place_options._y),
            "-width",
            std::to_string(place_options._width),
            "-height",
            std::to_string(place_options._height)
        });
    }

    PackOptions& PackOptions::side(const std::string& side) {
        _side = side;
        return *this;
    }
    PackOptions& PackOptions::fill(const std::string& fill) {
        _fill = fill;
        return *this;
    }
    PackOptions& PackOptions::expand(bool expand) {
        _expand = expand;
        return *this;
    }
    PackOptions& PackOptions::padx(int padx) {
        _padx = padx;
        return *this;
    }
    PackOptions& PackOptions::pady(int pady) {
        _pady = pady;
        return *this;
    }

    GridOptions& GridOptions::row(int row) {
        _row = row;
        return *this;
    }
    GridOptions& GridOptions::column(int col) {
        _col = col;
        return *this;
    }

    PlaceOptions& PlaceOptions::x(int x) {
        _x = x;
        return *this;
    }
    PlaceOptions& PlaceOptions::y(int y) {
        _y = y;
        return *this;
    }
    PlaceOptions& PlaceOptions::width(int width) {
        _width = width;
        return *this;
    }
    PlaceOptions& PlaceOptions::height(int height) {
        _height = height;
        return *this;
    }
}
