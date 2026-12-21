//
// Created by Roshan on 21/12/2026.
//

#include "cpptk/cpptk.h"
#include <string>

int main(void) {
    cpptk::Tk root;
    root.title("cpptk Test");
    root.geometry("380x210");
    root.configure(cpptk::WidgetOpts().bg("gray7"));

    root.get_interp().eval_str("info patchlevel");
    std::string tcl_ver = root.get_interp().get_string_result();

    root.get_interp().eval_str("expr {$::tk_patchLevel}");
    std::string tk_ver = root.get_interp().get_string_result();

    cpptk::Label header(
        root,
        cpptk::LabelOpts()
            .text("Tcl " + tcl_ver + " / Tk " + tk_ver)
            .bg("gray7")
            .fg("white")
            .font({"Arial", 14, "bold"})
    );
    header.pack(cpptk::PackOptions().side("top").pady(15));

    cpptk::Button click_btn(
        root,
        cpptk::ButtonOpts()
            .text("Click me!")
            .command([&]() {
                click_btn.configure(cpptk::ButtonOpts().text("Clicked!"));
            })
    );
    click_btn.pack(cpptk::PackOptions().side("top").pady(8));

    cpptk::Button quit_btn(
        root,
        cpptk::ButtonOpts()
            .text("QUIT")
            .command([&]() {
                root.destroy();
            })
    );
    quit_btn.pack(cpptk::PackOptions().side("top").pady(8));

    root.mainloop();
    return 0;
}
