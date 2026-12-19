//
// Created by Roshan on 19/12/2026.
//

#ifndef CPPTKINTER_TOPLEVEL_H
#define CPPTKINTER_TOPLEVEL_H

#include "Win.h"

namespace cpptk {
    class Toplevel: public cpptk::BaseWindow {
    protected:
        cpptcl::Interp owned_interp;
    public:
        Toplevel(Widget& master);
    };
}

#endif //CPPTKINTER_TOPLEVEL_H
