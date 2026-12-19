//
// Created by Roshan on 18/12/2026.
//

#include "cpptcl.h"

#include <stdexcept>

namespace cpptcl {
    Obj::Obj(cpptcl::Interp& interp, Tcl_Obj* obj): _interp_obj(interp) {
        this->_interp = interp._interp;
        this->_obj = obj;
        Tcl_IncrRefCount(this->_obj);
    }

    Obj::~Obj() {
        Tcl_DecrRefCount(this->_obj);
    }

    void Obj::incr_ref_count() {
        Tcl_IncrRefCount(this->_obj);
    }

    void Obj::decr_ref_count() {
        Tcl_DecrRefCount(this->_obj);
    }

    std::string Obj::as_string() {
        Tcl_Size len = 0;
        const char* s = Tcl_GetStringFromObj(this->_obj, &len);
        return std::string(s, static_cast<size_t>(len));
    }

    int Obj::as_int() {
        int val = 0;
        if (Tcl_GetIntFromObj(this->_interp, this->_obj, &val) != TCL_OK) {
            throw std::runtime_error(Tcl_GetStringResult(this->_interp));
        }
        return val;
    }

    bool Obj::as_bool() {
        int val = 0;
        if (Tcl_GetBooleanFromObj(this->_interp, this->_obj, &val) != TCL_OK) {
            throw std::runtime_error(Tcl_GetStringResult(this->_interp));
        }
        return val != 0;
    }

    std::vector<Obj> Obj::as_list() {
        Tcl_Size count = 0;
        Tcl_Obj** elems = nullptr;
        if (Tcl_ListObjGetElements(this->_interp, this->_obj, &count, &elems) != TCL_OK) {
            throw std::runtime_error(Tcl_GetStringResult(this->_interp));
        }

        std::vector<Tcl_Obj*> tcl_list;
        for (Tcl_Size i = 0; i < count; ++i) tcl_list.emplace_back(elems[i]);
        std::vector<Obj> out;
        for (Tcl_Obj* obj: tcl_list) {
            cpptcl::Obj _obj(this->_interp_obj, obj);
            out.push_back(_obj);
        }
        return out;
    }

    Interp::Interp() {
        this->_interp = Tcl_CreateInterp();
        if (Tcl_Init(this->_interp) != TCL_OK) {
            throw std::runtime_error("Failed to initialize Tcl");
        }

        if (Tk_Init(this->_interp) != TCL_OK) {
            throw std::runtime_error("Failed to initialize Tk");
        }
    }

    Interp::~Interp() {
        if (this->_interp) {
            Tcl_DeleteInterp(this->_interp);
        }
    }

    int Interp::eval_vec(const std::vector<std::string>& code) {
        std::vector<Tcl_Obj*> objs;
        for (const auto& str: code) {
            Tcl_Obj* obj = Tcl_NewStringObj(str.c_str(), static_cast<Tcl_Size>(str.length()));
            Tcl_IncrRefCount(obj);
            objs.push_back(obj);
        }

        int result = Tcl_EvalObjv(this->_interp, static_cast<Tcl_Size>(objs.size()), objs.data(), 0);

        for (Tcl_Obj* obj: objs) {
            Tcl_DecrRefCount(obj);
        }

        return result;
    }

    void Interp::create_obj_command(const std::string& name, std::function<void(std::vector<Obj>&)> func) {
        struct Data {
            Interp& interp;
            std::function<void(std::vector<Obj>&)> fn;
        };

        Data* data = new Data{*this, std::move(func)};
        Tcl_CreateObjCommand(
            this->_interp,
            name.c_str(),
            [](ClientData cd, Tcl_Interp*, int objc, Tcl_Obj* const objv[]) -> int {
                auto *d = static_cast<Data*>(cd);
                std::vector<Obj> args;
                args.reserve(objc - 1);
                for (int i = 1; i < objc; ++i) {
                    args.emplace_back(d->interp, objv[i]);
                }
                d->fn(args);
                return TCL_OK;
            },
            data,
            [](ClientData cd) {
                delete static_cast<Data*>(cd);
            }
        );
    }

    void Interp::destroy() {
        if (this->_interp) {
            Tcl_DeleteInterp(this->_interp);
            this->_interp = nullptr;
        }
    }
}
