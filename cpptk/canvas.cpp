//
// Created by Roshan on 21/12/2026.
//

#include "canvas.h"
#include <format>

#define RET_THIS return *this

namespace cpptk {
    CanvasItem::CanvasItem(Canvas& master): interp(master.get_interp()), master_path(master.get_widget_path()) {
        if (!master_path.empty()) {
            master_path.pop_back();
        }
    }

    void CanvasItem::move(int dx, int dy) {
        this->interp.eval_vec({
            master_path,
            "move",
            std::to_string(this->id),
            std::to_string(dx),
            std::to_string(dy)
        });
    }

    void CanvasItem::moveto(int x, int y) {
        this->interp.eval_vec({
            master_path,
            "moveto",
            std::to_string(this->id),
            std::to_string(x),
            std::to_string(y)
        });
    }

    void CanvasItem::raise() {
        this->interp.eval_vec({
            master_path,
            "raise",
            std::to_string(this->id)
        });
    }

    void CanvasItem::lower() {
        this->interp.eval_vec({
            master_path,
            "lower",
            std::to_string(this->id)
        });
    }

    void CanvasItem::destroy() {
        this->interp.eval_vec({
            master_path,
            "delete",
            std::to_string(this->id)
        });
    }

    CanvasItem::~CanvasItem() {
        this->interp.eval_vec({
            master_path,
            "delete",
            std::to_string(this->id)
        });
    }

    CanvasRect::CanvasRect(Canvas& master, const CanvasItemOpts& opts): CanvasItem(master) {
        const auto& [x1, y1] = opts._cords[0];
        const auto& [x2, y2] = opts._cords[1];

        this->interp.eval_vec({
            master_path,
            "create",
            "rectangle",
            std::to_string(x1),
            std::to_string(y1),
            std::to_string(x2),
            std::to_string(y2),
            "-fill",
            opts._fill,
            "-outline",
            opts._outline,
            "width",
            std::to_string(opts._width)
        });

        prev_settings = opts;
    }

    void CanvasRect::config(CanvasItemOpts& opts) {
        std::vector<std::string> cmd = {
            master_path,
            "itemconfigure"
        };

        if (opts._cords != prev_settings._cords) {
            const auto& [x1, y1] = opts._cords[0];
            const auto& [x2, y2] = opts._cords[1];
            cmd.push_back(std::to_string(x1));
            cmd.push_back(std::to_string(y1));
            cmd.push_back(std::to_string(x2));
            cmd.push_back(std::to_string(y2));
        }

        if (opts._fill != prev_settings._fill) {
            cmd.emplace_back("-fill");
            cmd.push_back(opts._fill);
        }

        if (opts._width != prev_settings._width) {
            cmd.emplace_back("-width");
            cmd.push_back(std::to_string(opts._width));
        }

        if (opts._outline != prev_settings._outline) {
            cmd.emplace_back("-outline");
            cmd.push_back(opts._outline);
        }

        this->interp.eval_vec(cmd);
    }

    CanvasOval::CanvasOval(Canvas& master, const CanvasItemOpts& opts): CanvasItem(master) {
        const auto& [x1, y1] = opts._cords[0];
        const auto& [x2, y2] = opts._cords[1];

        this->interp.eval_vec({
            master_path,
            "create",
            "oval",
            std::to_string(x1),
            std::to_string(y1),
            std::to_string(x2),
            std::to_string(y2),
            "-fill",
            opts._fill,
            "-outline",
            opts._outline,
            "width",
            std::to_string(opts._width)
        });

        prev_settings = opts;
    }

    void CanvasOval::config(CanvasItemOpts& opts) {
        std::vector<std::string> cmd = {
            master_path,
            "itemconfigure"
        };

        if (opts._cords != prev_settings._cords) {
            const auto& [x1, y1] = opts._cords[0];
            const auto& [x2, y2] = opts._cords[1];
            cmd.push_back(std::to_string(x1));
            cmd.push_back(std::to_string(y1));
            cmd.push_back(std::to_string(x2));
            cmd.push_back(std::to_string(y2));
        }

        if (opts._fill != prev_settings._fill) {
            cmd.emplace_back("-fill");
            cmd.push_back(opts._fill);
        }

        if (opts._width != prev_settings._width) {
            cmd.emplace_back("-width");
            cmd.push_back(std::to_string(opts._width));
        }

        if (opts._outline != prev_settings._outline) {
            cmd.emplace_back("-outline");
            cmd.push_back(opts._outline);
        }

        this->interp.eval_vec(cmd);
    }

    CanvasText::CanvasText(Canvas& master, const CanvasItemOpts& opts): CanvasItem(master) {
        const auto& [x, y] = opts._cords[0];
        const auto& [font_family, font_size, font_weight] = opts._font;

        this->interp.eval_vec({
            master_path,
            "create",
            "text",
            std::to_string(x),
            std::to_string(y),
            "-text",
            opts._text,
            "-fill",
            opts._fill,
            "-width",
            std::to_string(opts._width),
            "-font",
            std::format("\"{}\" {} {}", font_family, font_size, font_weight)
        });

        this->id = this->interp.get_obj_result().as_int();
        prev_settings = opts;
    }

    void CanvasText::config(CanvasItemOpts& opts) {
        std::vector<std::string> cmd = {
            master_path,
            "itemconfigure"
        };

        if (opts._cords != prev_settings._cords) {
            const auto& [x, y] = opts._cords[0];
            cmd.push_back(std::to_string(x));
            cmd.push_back(std::to_string(y));
        }

        if (opts._text != prev_settings._text) {
            cmd.emplace_back("-text");
            cmd.push_back(opts._text);
        }

        if (opts._fill != prev_settings._fill) {
            cmd.emplace_back("-fill");
            cmd.push_back(opts._fill);
        }

        if (opts._width != prev_settings._width) {
            cmd.emplace_back("-width");
            cmd.emplace_back(std::to_string(opts._width));
        }

        if (opts._font != prev_settings._font) {
            cmd.emplace_back("-font");

            const auto& [font_family, font_size, font_weight] = opts._font;

            cmd.push_back(std::format("\"{}\" {} {}", font_family, font_size, font_weight));
        }

        this->interp.eval_vec(cmd);
    }

    CanvasPolygon::CanvasPolygon(Canvas& master, const CanvasItemOpts& opts): CanvasItem(master ) {
        std::vector<std::string> cmd = {
            master_path,
            "create",
            "polygon"
        };

        for (const auto& [x, y]: opts._cords) {
            cmd.push_back(std::to_string(x));
            cmd.push_back(std::to_string(y));
        }

        cmd.emplace_back("-width");
        cmd.push_back(std::to_string(opts._width));

        cmd.emplace_back("-fill");
        cmd.push_back(opts._fill);

        cmd.emplace_back("-outline");
        cmd.push_back(opts._outline);

        cmd.emplace_back("-smooth");
        cmd.push_back(std::to_string(opts._smooth));

        this->interp.eval_vec(cmd);
        this->id = this->interp.get_obj_result().as_int();
    }

    void CanvasPolygon::config(CanvasItemOpts& opts) {
        std::vector<std::string> cmd = {
            master_path,
            "create",
            "polygon"
        };

        if (opts._cords != prev_settings._cords) {
            for (const auto& [x, y]: opts._cords) {
                cmd.push_back(std::to_string(x));
                cmd.push_back(std::to_string(y));
            }
        }

        if (opts._width != prev_settings._width) {
            cmd.emplace_back("-width");
            cmd.push_back(std::to_string(opts._width));
        }

        if (opts._fill != prev_settings._fill) {
            cmd.emplace_back("-fill");
            cmd.push_back(opts._fill);
        }

        if (opts._outline != prev_settings._outline) {
            cmd.emplace_back("-outline");
            cmd.push_back(opts._outline);
        }

        if (opts._smooth != prev_settings._smooth) {
            cmd.emplace_back("-smooth");
            cmd.push_back(std::to_string(opts._smooth));
        }
    }

    CanvasItemOpts& CanvasItemOpts::cords(const std::vector<std::pair<int, int>>& cords) {
        _cords = cords;
        return *this;
    }

    CanvasItemOpts& CanvasItemOpts::fill(const std::string& fill) {
        _fill = fill;
        return *this;
    }

    CanvasItemOpts& CanvasItemOpts::font(const std::tuple<std::string, int, std::string>& font) {
        _font = font;
        return *this;
    }

    CanvasItemOpts& CanvasItemOpts::outline(const std::string& outline) {
        _outline = outline;
        return *this;
    }

    CanvasItemOpts& CanvasItemOpts::smooth(bool smooth) {
        _smooth = smooth;
        return *this;
    }

    CanvasItemOpts& CanvasItemOpts::text(const std::string& text) {
        _text = text;
        return *this;
    }

    CanvasItemOpts& CanvasItemOpts::width(double width) {
        _width = width;
        return *this;
    }

    CanvasOpts& CanvasOpts::bg(const std::string& bg) {
        _bg = bg;
        return *this;
    }

    CanvasOpts& CanvasOpts::borderwidth(int borderwidth) {
        _borderwidth = borderwidth;
        RET_THIS;
    }

    CanvasOpts& CanvasOpts::highlightcolor(const std::string& highlightcolor) {
        _highlightcolor = highlightcolor;
        RET_THIS;
    }

    CanvasOpts& CanvasOpts::highlightthickness(int highlightthickness) {
        _highlightthickness = highlightthickness;
        RET_THIS;
    }

    CanvasOpts& CanvasOpts::relief(const std::string& relief) {
        _relief = relief;
        RET_THIS;
    }

    Canvas::Canvas(Widget& master, CanvasOpts& opts): BaseWidget(master.get_interp()) {
        this->widget_path = std::format("{}!canvas{}", master.get_widget_path(), master.get_widget_num());
        this->interp.eval_vec({
            "canvas",
            this->widget_path,
            "-bg",
            opts._bg,
            "-highlightcolor",
            opts._highlightcolor,
            "-relief",
            opts._relief,
            "-highlightthickness",
            std::to_string(opts._highlightthickness),
            "-borderwidth",
            std::to_string(opts._borderwidth)
        });

        master.register_widget(this->widget_path, this);
    }

    void Canvas::configure(CanvasOpts& opts) {
        this->interp.eval_vec({
            this->widget_path,
            "configure",
            "-bg",
            opts._bg,
            "-highlightcolor",
            opts._highlightcolor,
            "-relief",
            opts._relief,
            "-highlightthickness",
            std::to_string(opts._highlightthickness),
            "-borderwidth",
            std::to_string(opts._borderwidth)
        });

    }
}

#undef RET_THIS