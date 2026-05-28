// ################################################################################
// Common Framework for Computer Graphics Courses at FI MUNI.
// 
// Copyright (c) 2021-2022 Visitlab (https://visitlab.fi.muni.cz)
// All rights reserved.
// ################################################################################

#define GLFW_INCLUDE_NONE

#include "application.hpp"
#include "gui_manager.h"

int main(int argc, char** argv) {
    constexpr int initial_width = 1280;
    constexpr int initial_height = 720;

    // Retrieves the application arguments.
    std::vector<std::string> arguments(argv, argv + argc);

    ImGuiManager manager;
    manager.init(initial_width, initial_height, "PB009 Lecture #1", 3, 3);
    if (!manager.is_fail()) {
        // Note that the application has to be created after the manager is initialized.
        Application application(initial_width, initial_height, arguments);
        manager.disable_resize();
        manager.run(application);

        // Free the entire application before terminating glfw. If this was done in a wrong order
        // application may crash on calling OpenGL (Delete*) calls after destruction of a context.
        // Freeing is done implicitly by enclosing this part of code in block {}.
    }

    manager.terminate();
    return 0;
}
