// ################################################################################
// Common Framework for Computer Graphics Courses at FI MUNI.
//
// Copyright (c) 2021-2022 Visitlab (https://visitlab.fi.muni.cz)
// All rights reserved.
// ################################################################################

#pragma once

#define GLFW_INCLUDE_NONE // Prevents the GLFW header from including the OpenGL header.
#include "GLFW/glfw3.h"
#include "color.hpp"
#include "handle_3_3.hpp"
#include "imgui.h"
#include "line_3_3.hpp"
#include "pb009_application.h"

/** The enum defining algorithms for line rasterization. */
enum ALGORITHM { DDA, DDA_AA, BRESENHAM };

/** The definition of a test case. */
struct TestCase {
    glm::vec2 a;
    glm::vec2 b;
    std::string file_name;
    bool has_alt = false;

    friend std::ostream& operator<<(std::ostream& lhs, const TestCase& rhs) {
        lhs << "Point A=[" << rhs.a.x << "," << rhs.a.y << "], ";
        lhs << "Point B=[" << rhs.b.x << "," << rhs.b.y << "] ";
        return lhs;
    }
};

/** The list of individual test cases. */
inline std::vector<TestCase> test_cases{{glm::vec2(0, 0), glm::vec2(5, 0), "horizontal_1.csv"},
                                        {glm::vec2(5, 0), glm::vec2(0, 0), "horizontal_reverse_1.csv"},
                                        {glm::vec2(0, 0), glm::vec2(0, 5), "vertical_1.csv"},
                                        {glm::vec2(0, 5), glm::vec2(0, 0), "vertical_reverse_1.csv"},
                                        {glm::vec2(0, 0), glm::vec2(-5, 0), "horizontal_2.csv"},
                                        {glm::vec2(-5, 0), glm::vec2(0, 0), "horizontal_reverse_2.csv"},
                                        {glm::vec2(0, 0), glm::vec2(0, -5), "vertical_2.csv"},
                                        {glm::vec2(0, -5), glm::vec2(0, 0), "vertical_reverse_2.csv"},
                                        {glm::vec2(0, 0), glm::vec2(5, 5), "diagonal_1.csv"},
                                        {glm::vec2(5, 5), glm::vec2(0, 0), "diagonal_reverse_1.csv"},
                                        {glm::vec2(0, 0), glm::vec2(5, -5), "diagonal_2.csv"},
                                        {glm::vec2(5, -5), glm::vec2(0, 0), "diagonal_reverse_2.csv"},
                                        {glm::vec2(0, 0), glm::vec2(-5, -5), "diagonal_3.csv"},
                                        {glm::vec2(-5, -5), glm::vec2(0, 0), "diagonal_reverse_3.csv"},
                                        {glm::vec2(0, 0), glm::vec2(-5, 5), "diagonal_4.csv"},
                                        {glm::vec2(-5, 5), glm::vec2(0, 0), "diagonal_reverse_4.csv"},
                                        {glm::vec2(0, 0), glm::vec2(8, 3), "octant_1.csv", true},
                                        {glm::vec2(8, 3), glm::vec2(0, 0), "octant_reverse_1.csv", true},
                                        {glm::vec2(0, 0), glm::vec2(3, 8), "octant_2.csv", true},
                                        {glm::vec2(3, 8), glm::vec2(0, 0), "octant_reverse_2.csv", true},
                                        {glm::vec2(0, 0), glm::vec2(-3, 8), "octant_3.csv", true},
                                        {glm::vec2(-3, 8), glm::vec2(0, 0), "octant_reverse_3.csv", true},
                                        {glm::vec2(0, 0), glm::vec2(-8, 3), "octant_4.csv", true},
                                        {glm::vec2(-8, 3), glm::vec2(0, 0), "octant_reverse_4.csv", true},
                                        {glm::vec2(0, 0), glm::vec2(-8, -3), "octant_5.csv", true},
                                        {glm::vec2(-8, -3), glm::vec2(0, 0), "octant_reverse_5.csv", true},
                                        {glm::vec2(0, 0), glm::vec2(-3, -8), "octant_6.csv", true},
                                        {glm::vec2(-3, -8), glm::vec2(0, 0), "octant_reverse_6.csv", true},
                                        {glm::vec2(0, 0), glm::vec2(3, -8), "octant_7.csv", true},
                                        {glm::vec2(3, -8), glm::vec2(0, 0), "octant_reverse_7.csv", true},
                                        {glm::vec2(0, 0), glm::vec2(8, -3), "octant_8.csv", true},
                                        {glm::vec2(8, -3), glm::vec2(0, 0), "octant_reverse_8.csv", true},
                                        {glm::vec2(-16, -9), glm::vec2(15, 8), "diagonal_big_1.csv", true},
                                        {glm::vec2(15, 8), glm::vec2(-16, -9), "diagonal_big_reverse_1.csv", true},
                                        {glm::vec2(-16, 8), glm::vec2(15, -9), "diagonal_big_2.csv", true},
                                        {glm::vec2(15, -9), glm::vec2(-16, 8), "diagonal_big_reverse_2.csv", true},
                                        {glm::vec2(-16, 8), glm::vec2(15, 8), "horizontal_top.csv"},
                                        {glm::vec2(-16, -9), glm::vec2(15, -9), "horizontal_bottom.csv"},
                                        {glm::vec2(15, 8), glm::vec2(-16, 8), "horizontal_top_reverse.csv"},
                                        {glm::vec2(15, -9), glm::vec2(-16, -9), "horizontal_bottom_reverse.csv"},
                                        {glm::vec2(-16, -9), glm::vec2(-16, 8), "vertical_left.csv"},
                                        {glm::vec2(15, -9), glm::vec2(15, 8), "vertical_right.csv"},
                                        {glm::vec2(-16, 8), glm::vec2(-16, -9), "vertical_left_reverse.csv"},
                                        {glm::vec2(15, 8), glm::vec2(15, -9), "vertical_right_reverse.csv"}};

class Application : public PB009Application {

    // ----------------------------------------------------------------------------
    // Static Variables
    // ----------------------------------------------------------------------------
  public:
    /** The flag used to generate alternative tests for the Bresenham algorithm. */
    inline static bool alternative_bresenham = false;

    // ----------------------------------------------------------------------------
    // Variables
    // ----------------------------------------------------------------------------
  protected:
    /** The raster into which we will rasterize the @link line. */
    Raster raster;
    /** The first handle for manipulation with the @link line. */
    Handle_3_3 handle1;
    /** The second handle for manipulation with the @link line. */
    Handle_3_3 handle2;
    /** The guide line that will be rendered between the @link handle1 and @link handle2. */
    Line_3_3 line;

    /** The normalized mouse position (from -1 to 1).*/
    glm::vec2 mouse_pos_norm;
    /** The currently active handle. */
    Handle_3_3* active_handle = nullptr;

    /** The currently selected algorithm for line rasterization. */
    int gui_raster_algorithm = DDA;

    /** The currently selected preset for easier testing. */
    int preset = 0;

    // ----------------------------------------------------------------------------
    // Constructors & Destructors
    // ----------------------------------------------------------------------------
  public:
    /**
     * Constructs a new @link Application with a custom width and height.
     *
     * @param initial_width  The initial width of the window.
     * @param initial_height The initial height of the window.
     * @param arguments      The command line arguments used to obtain the application directory.
     */
    Application(int initial_width, int initial_height, std::vector<std::string> arguments)
        : PB009Application(initial_width, initial_height, arguments) {
        raster = Raster(initial_width, initial_height, 40);

        constexpr float handle_size = 0.05f;
        const float aspect = width / static_cast<float>(height);
        handle1 = Handle_3_3(Color::YELLOW, glm::vec2(-0.21875, 0.388889), aspect, handle_size);
        handle2 = Handle_3_3(Color::ORANGE, glm::vec2(0.21875, -0.166667), aspect, handle_size);
    }

    /** Destroys the {@link Application} and releases the allocated resources. */
    virtual ~Application() override {}

    // ----------------------------------------------------------------------------
    // Methods
    // ----------------------------------------------------------------------------

    /** @copydoc PB009Application::render */
    void render() override {
        activate_render_buffer();
        raster.fill(Color::WHITE);

        const glm::vec2 a = handle1.get_raster_point(raster);
        const glm::vec2 b = handle2.get_raster_point(raster);

        switch (gui_raster_algorithm) {
        case DDA:
            dda(a, b, raster, Color::BLACK);
            break;
        case DDA_AA:
            dda_aa(a, b, raster, Color::BLACK);
            break;
        case BRESENHAM:
            bresenham(a, b, raster, Color::BLACK);
            break;
        }
        // Displays the raster.
        display_raster(raster);

        // Rasterizes handles.
        handle1.draw(default_unlit_program);
        handle2.draw(default_unlit_program);
        // Displays the guide line.
        line.update(handle1.get_center(), handle2.get_center());
        line.draw(default_unlit_program);

        // Resets the OpenGL state.
        glBindTexture(GL_TEXTURE_2D, 0);
        glBindVertexArray(0);
        glUseProgram(0);
    }

    /** @copydoc PB009Application::render_ui */
    void render_ui() override {
        ImGui::Begin("Select rasterization algorithm", nullptr, ImGuiWindowFlags_NoDecoration);
        ImGui::SetWindowSize(ImVec2(280, 200));
        ImGui::RadioButton("DDA", &gui_raster_algorithm, DDA);
        ImGui::RadioButton("DDA with anti-aliasing", &gui_raster_algorithm, DDA_AA);
        ImGui::RadioButton("Bresenham", &gui_raster_algorithm, BRESENHAM);

        const char* preset_labels[45];
        preset_labels[0] = "Custom";
        for (int i = 0; i < test_cases.size(); i++) {
            preset_labels[i + 1] = test_cases[i].file_name.c_str();
        }
        if (ImGui::Combo("Preset", &preset, preset_labels, IM_ARRAYSIZE(preset_labels))) {
            if (preset > 0) {
                handle1.set_center(screen_to_opengl_normalized(raster.convert_raster_to_screen(test_cases[preset - 1].a)));
                handle2.set_center(screen_to_opengl_normalized(raster.convert_raster_to_screen(test_cases[preset - 1].b)));
            }
        }

        const glm::vec2 a = handle1.get_raster_point(raster);
        const glm::vec2 b = handle2.get_raster_point(raster);
        std::stringstream text_a, text_b;
        text_a << "Point A (Yellow): [" << a.x << "," << a.y << "]";
        text_b << "Point B (Red): [" << b.x << "," << b.y << "]";
        ImGui::Text(text_a.str().c_str());
        ImGui::Text(text_b.str().c_str());
        ImGui::End();
    }

    /** @copydoc PB009Application::on_resize */
    void on_resize(int width, int height) override {
        PB009Application::on_resize(width, height);
        raster.on_resize(width, height);
    }

    /** {@copydoc PB009Application::on_mouse_button} */
    void on_mouse_button(int button, int action, int mods) override {
        if (button == GLFW_MOUSE_BUTTON_LEFT) {
            if (action == GLFW_PRESS) {
                // Checks if the user clicked on a handle.
                if (handle1.hit(mouse_pos_norm)) {
                    active_handle = &handle1;
                } else if (handle2.hit(mouse_pos_norm)) {
                    active_handle = &handle2;
                }
            } else if (action == GLFW_RELEASE) {
                // Releases the handle.
                active_handle = nullptr;
            }
        }
    }

    /** {@copydoc PB009Application::on_mouse_move} */
    void on_mouse_move(double x, double y) override {
        // If the mouse position goes out of the window, do nothing.
        if (x < 0.0 || x > width || y < 0.0 || y > height)
            return;

        // Calculates the current mouse position in normalized coordinates.
        mouse_pos_norm = screen_to_opengl_normalized(x, y);

        // Sets a new position for the active handle, if any.
        if (active_handle != nullptr) {
            // Converts the mouse position to screen coordinates and then to raster coordinates.
            const glm::vec2 rounded_position =
                raster.convert_raster_to_screen(raster.convert_screen_to_raster(static_cast<int>(x), static_cast<int>(height - y)));
            // Normalizes the rounded position.
            const auto normalized_rounded_position = glm::vec2(2.0f * (rounded_position.x / static_cast<float>(width) - 0.5f),
                                                               2.0f * (rounded_position.y / static_cast<float>(height) - 0.5f));
            // Sets the new position for the active handle.
            active_handle->set_center(normalized_rounded_position);
            preset = 0;
        }
    }

    // ----------------------------------------------------------------------------
    // Assignment
    // ----------------------------------------------------------------------------
    /** For more information, see the application.cpp file. */
    static void dda(glm::vec2 start, glm::vec2 end, Raster& raster, Color color);

    /** For more information, see the application.cpp file. */
    static void dda_aa(glm::vec2 start, glm::vec2 end, Raster& raster, Color color);

    /** For more information, see the application.cpp file. */
    static void bresenham(glm::vec2 start, glm::vec2 end, Raster& raster, Color color);
};
