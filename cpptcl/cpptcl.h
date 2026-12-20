//
// Created by Roshan on 18/12/2026.
//

#ifndef CPPTKINTER_CPPTCL_H
#define CPPTKINTER_CPPTCL_H

#include <string>
#include <vector>
#include <tcl.h>
#include <tk.h>
#include <functional>

#if (TCL_MAJOR_VERSION < 9) || (TK_MAJOR_VERSION < 9)
#  ifndef TCL_SIZE_MAX
#    include <limits.h>
#    define TCL_SIZE_MAX INT_MAX
     typedef int Tcl_Size;
#    define TCL_SIZE_MODIFIER ""
#    define Tcl_GetSizeIntFromObj Tcl_GetIntFromObj
#    define Tcl_NewSizeIntObj Tcl_NewIntObj
#  endif
#endif

namespace cpptcl {
    class Interp;

    class Obj {
    private:
        Tcl_Interp* _interp;
        Interp& _interp_obj;
        Tcl_Obj* _obj;
    public:
        Obj(cpptcl::Interp& interp, Tcl_Obj* obj);
        ~Obj();
        void incr_ref_count();
        void decr_ref_count();
        int as_int();
        std::string as_string();
        bool as_bool();
        std::vector<Obj> as_list();
    };

    class Interp {
    public:
        Tcl_Interp* _interp;
        Interp();
        ~Interp();
        void destroy();
        [[nodiscard]] int eval_str(const std::string& code) const { return Tcl_Eval(this->_interp, code.c_str()); };
        int eval_vec(const std::vector<std::string>& code);
        [[nodiscard]] std::string get_string_result() const { return Tcl_GetStringResult(this->_interp); }
        Obj get_obj_result() { return {*this, Tcl_GetObjResult(this->_interp)}; };
        void create_obj_command(const std::string& name, std::function<void(std::vector<Obj>&)> func);
        void delete_obj_command(const std::string& name) const { Tcl_DeleteCommand(this->_interp, name.c_str()); }
    };
}

#endif //CPPTKINTER_CPPTCL_H
