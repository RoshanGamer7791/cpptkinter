//
// Created by Roshan on 18/12/2026.
//

#include "Tk.h"

namespace cpptk {
    Tk::Tk(): BaseWindow(owned_interp) {
    }

    Tk::~Tk() {
        if (this->interp._interp) {
            this->interp.destroy();
        }
    }
}
