//
// Created by Roshan on 18/12/2026.
//

#ifndef CPPTKINTER_TK_H
#define CPPTKINTER_TK_H

#include "Win.h"

namespace cpptk {
    class Tk: public cpptk::BaseWindow {
    private:
        cpptcl::Interp owned_interp;
    public:
        Tk();
        ~Tk() override = default;
    };
}

#endif //CPPTKINTER_TK_H
