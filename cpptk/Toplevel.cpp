//
// Created by Roshan on 19/12/2026.
//

#include "Toplevel.h"

namespace cpptk {
    Toplevel::Toplevel(Widget& master): BaseWindow(owned_interp) {
        this->owned_interp.destroy();
        this->owned_interp = master.get_interp();
        this->widget_path = master.get_widget_path() + "!toplevel" + master.get_widget_num();
        this->owned_interp.eval_vec({
            "toplevel",
            this->widget_path
        });
        master.register_widget(this->widget_path, this);
    }
}
