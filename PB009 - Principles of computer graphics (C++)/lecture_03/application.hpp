// ################################################################################
// Common Framework for Computer Graphics Courses at FI MUNI.
//
// Copyright (c) Visitlab (https://visitlab.fi.muni.cz)
// All rights reserved.
// ################################################################################

#pragma once

#include "clipping_result.hpp"
#include "color.hpp"
#include "csv_loader.hpp"
#include "glad/glad.h"
#include "handle_3_3.hpp"
#include "imgui.h"
#include "line_3_3.hpp"
#include "pb009_application.h"
#include "rectangle_3_3.hpp"

/** The common base for all curve test cases. */
struct CurveTestCase {
    std::string name;
    int expected_number_of_points;
    float t;
    std::vector<glm::vec2> control_points;
    std::vector<glm::vec2> expected_points;

    CurveTestCase() : name("Undefined"), expected_number_of_points(0), t(0) {}

    CurveTestCase(std::vector<float> params, const std::string& name, int expected_number_of_points, float t)
        : name(name), expected_number_of_points(expected_number_of_points), t(t) {

        control_points.push_back(glm::vec2(params[0], params[1]));
        control_points.push_back(glm::vec2(params[2], params[3]));
        control_points.push_back(glm::vec2(params[4], params[5]));
        control_points.push_back(glm::vec2(params[6], params[7]));
    }

    friend std::ostream& operator<<(std::ostream& lhs, const CurveTestCase& rhs) {
        lhs << "A=[" << rhs.control_points[0].x << "," << rhs.control_points[0].y << "], ";
        lhs << "B=[" << rhs.control_points[1].x << "," << rhs.control_points[1].y << "], ";
        lhs << "C=[" << rhs.control_points[2].x << "," << rhs.control_points[2].y << "], ";
        lhs << "D=[" << rhs.control_points[3].x << "," << rhs.control_points[3].y << "]";
        return lhs;
    }
};

/** The definition of a test case for the De Boor curve. */
struct DeBoorTestCase : public CurveTestCase {
    unsigned int p;
    unsigned int knot_span;
    std::vector<float> U;

    DeBoorTestCase(std::vector<float> params, std::string name, bool t_only)
        : CurveTestCase(params, name, !t_only ? params[10] : 1, t_only ? params[10] : 0) {

        control_points.push_back(glm::vec2(params[8], params[9])); // extra control point

        p = static_cast<unsigned int>(params[11]);
        knot_span = static_cast<unsigned int>(params[12]);

        if (t_only) {
            for (auto i = 13; i < params.size() - 2; i++) {
                U.push_back(params[i]);
            }
            expected_points.push_back(glm::vec2(params[params.size() - 2], params[params.size() - 1]));
        } else {
            for (auto i = 12; i < params.size() - expected_number_of_points * 2; i++) {
                U.push_back(params[i]);
            }

            for (auto i = params.size() - expected_number_of_points * 2; i < params.size(); i += 2) {
                expected_points.push_back(glm::vec2(params[i], params[i + 1]));
            }
        }
    }
};

class Application : public PB009Application {
  protected:
    // ----------------------------------------------------------------------------
    // Variables
    // ----------------------------------------------------------------------------
    float aspect;

    /** The color for control points. */
    Color controls_color = Color(0.945, 0.549, 0.486);

    std::vector<Color> layerColors{Color(255 / 255.0, 240 / 255.0, 124 / 255.0), Color(128 / 255.0, 255 / 255.0, 114 / 255.0),
                                   Color(126 / 255.0, 232 / 255.0, 250 / 255.0), Color(238 / 255.0, 192 / 255.0, 198 / 255.0),
                                   Color(229 / 255.0, 140 / 255.0, 138 / 255.0)};

    /** The normalized position of the mouse. */
    glm::vec2 mouse_pos_norm;
    /** The flag determining if the mouse button is pressed. */
    bool is_pressed = false;
    /** The position of the mouse when the button was pressed. */
    glm::vec2 mouse_on_press;

    /** The size of the handles. */
    float handleSize = 0.05f;
    /** The currently active handle. */
    std::shared_ptr<Handle_3_3> active_handle = nullptr;
    /** The collection of handles. */
    std::vector<std::shared_ptr<Handle_3_3>> handles;

    /** The number of steps for the curve. */
    int steps = 10;
    /** The degree of the curve. */
    int degree = 0;
    /** The maximum degree of the curve. */
    int max_de_boor_degree = 0;

    /** The parameter defining the selected point along the curve. */
    float t = 0;

    /** The currently selected test preset ID. */
    int preset = 0;
    /** The currently selected test preset. */
    CurveTestCase* current_preset;

    /** The test cases for De Boor. */
    std::vector<DeBoorTestCase> de_boor_test_cases;

    /** The flag determining if the expected points and line should be shown. */
    bool show_expected = true;
    /** The flag determining if the t-point (i.e., point at t along the curve) should be shown. */
    bool show_t_point = true;
    /** The flag determining how deep explanation of the DeCasteljau algorithm should be shown */
    int explanation_depth = 0;

    // ----------------------------------------------------------------------------
    // Variables (GUI)
    // ----------------------------------------------------------------------------

    // ----------------------------------------------------------------------------
    // Constructors & Destructors
    // ----------------------------------------------------------------------------
  public:
    /**
     * Constructs a new Application with a custom width and height.
     *
     * @param 	initial_width 	The initial width of the window.
     * @param 	initial_height	The initial height of the window.
     * @param 	arguments	  	The command line arguments used to obtain the application directory.
     */
    Application(int initial_width, int initial_height, std::vector<std::string> arguments)
        : PB009Application(initial_width, initial_height, arguments) {

        aspect = static_cast<float>(initial_width) / static_cast<float>(initial_height);

        // Loads the De Boor tests from CSVs.
        for (int i = 0; i < 16; i++) {
            // TODO: Compute the number of tests automatically from the CSV.
            std::vector<float> params = CSVLoader::read_csv_row(lecture_folder_path / "tests" / "csv" / "de_boor.csv", i);
            de_boor_test_cases.push_back(DeBoorTestCase(params, "Test (De Boor) #" + std::to_string(i), true));
        }
        for (int i = 0; i < 12; i++) {
            // TODO: Compute the number of tests automatically from the CSV.
            std::vector<float> params = CSVLoader::read_csv_row(lecture_folder_path / "tests" / "csv" / "solve_de_boor.csv", i);
            de_boor_test_cases.push_back(DeBoorTestCase(params, "Test (Solve De Boor) #" + std::to_string(i), false));
        }

        // Initializes handles.
        handles.push_back(std::make_shared<Handle_3_3>(controls_color, glm::vec2(-0.3, -0.3), aspect, handleSize));
        handles.push_back(std::make_shared<Handle_3_3>(controls_color, glm::vec2(0.3, -0.3), aspect, handleSize));
        handles.push_back(std::make_shared<Handle_3_3>(controls_color, glm::vec2(-0.3, 0.3), aspect, handleSize));
        handles.push_back(std::make_shared<Handle_3_3>(controls_color, glm::vec2(0.3, 0.3), aspect, handleSize));

        // Sets background color to white.
        glClearColor(1.0, 1.0, 1.0, 1.0);
    }

    /** Destroys the {@link Application} and releases the allocated resources. */
    ~Application() override {}

    /** @copydoc PB009Application::render */
    void render() override {
        activate_render_buffer();

        // Draws handles and extract control points.
        std::vector<glm::vec2> control_points;
        for (auto object : handles) {
            object->draw(default_unlit_program);
            control_points.push_back(object->get_center());
        }

        // Draws lines connecting control points.
        auto l = Line_3_3();
        if (control_points.size() > 1) {
            for (size_t i = 0; i < control_points.size() - 1; ++i) {
                l.update(control_points[i], control_points[i + 1]);
                l.draw(default_unlit_program);
            }
        }

        // Runs the assignment algorithms.
        if (control_points.size() > 3) {
            glm::vec2 t_point = {0, 0};
            std::vector<glm::vec2> points;
            if (preset == 0) {
                // TODO make this nicer:
                degree = glm::clamp(degree, 0, static_cast<int>(control_points.size() - 1)); // max degree
                std::vector<float> U;
                // (p + 1) * 0
                for (int i = 0; i <= degree; i++)
                    U.push_back(0);
                // interpolate in range (0, 1)
                int a = static_cast<int>(control_points.size()) - 1 - degree; // n - p knots in the middle
                for (int i = 0; i < a; i++) {
                    float step = 1.f / (a + 1);
                    U.push_back((i + 1) * step);
                }
                // (p + 1) * 1
                for (int i = 0; i <= degree; i++)
                    U.push_back(1);

                t_point = de_boor(control_points, U, degree, t, degree, findKnotSpan(U, t, degree));
                points = solve_de_boor(control_points, U, steps, degree);
            } else {
                auto de_boor_test_case = reinterpret_cast<DeBoorTestCase*>(current_preset);
                t_point = de_boor(control_points, de_boor_test_case->U, degree, t, degree, findKnotSpan(de_boor_test_case->U, t, degree));
                points = solve_de_boor(control_points, de_boor_test_case->U, steps, degree);
            }

            // Renders the results.
            render_spline(points, explanation_depth == 0 ? t_point : glm::vec2(1000, 1000) /* rendered outside viewport */,
                          Color(0.49, 0.95, 0.68),
                          explanation_depth > 0 ? 0.0001f /* do not render points along the line if explanation is enabled */ : 0.025f);

            // Shows the expected points in black.
            if (preset > 0 && show_expected) {
                render_spline(current_preset->expected_points, {1000, 1000} /* rendered outside viewport */, Color::BLACK, 0.015f);
            }
        }

        //-----------------------------------
        // Resets the OpenGL state.
        // ----------------------------------
        glBindTexture(GL_TEXTURE_2D, 0);
        glBindVertexArray(0);
        glUseProgram(0);
    }

    void render_spline(const std::vector<glm::vec2>& points, const glm::vec2 t_point, const Color& color, float point_size) {
        auto r = Rectangle_3_3();
        auto l = Line_3_3();
        if (points.size() > 1) {
            for (std::size_t i = 0; i < points.size() - 1; ++i) {
                r.update_center(points[i], point_size, aspect);
                r.draw(default_unlit_program, color);
                l.update(points[i], points[i + 1]);
                l.draw(default_unlit_program, color);
            }
        }

        // Draws the last point.
        if (points.size() > 0) {
            r.update_center(points[points.size() - 1], point_size, aspect);
            r.draw(default_unlit_program, color);
        }

        // Draws the selected point along the curve.
        if (show_t_point) {
            r.update_center(t_point, 0.03f, aspect);
            r.draw(default_unlit_program, Color(0.39, 0.58, 0.92));
        }
    }

    /** @copydoc PB009Application::render_ui */
    void render_ui() override {
        const float unit = ImGui::GetFontSize();

        ImGui::Begin("Menu", nullptr, ImGuiWindowFlags_NoDecoration);
        ImGui::SetWindowSize(ImVec2(15 * unit, 20 * unit));

        if (ImGui::Checkbox("Show t-point", &show_t_point)) {
            preset = 0;
        }
        if (show_t_point) {
            if (ImGui::SliderFloat("t", &t, 0, 1, "%.2f")) {
                preset = 0;
            }
        }
        if (ImGui::SliderInt("Steps", &steps, 2, 50)) {
            preset = 0;
        }

        ///////////////// De Boor /////////////////
        max_de_boor_degree = static_cast<int>(handles.size()) - 1;
        if (max_de_boor_degree > 2) {
            if (ImGui::SliderInt("Degree", &degree, 0, max_de_boor_degree)) {
                preset = 0;
            }
        }

        const char* preset_labels[29]; // de_boor_test_cases.size + 1
        preset_labels[0] = "Custom";
        for (int i = 0; i < de_boor_test_cases.size(); i++) {
            preset_labels[i + 1] = de_boor_test_cases[i].name.c_str();
        }
        if (ImGui::Combo("Preset", &preset, preset_labels, IM_ARRAYSIZE(preset_labels))) {
            if (preset > 0) {
                load_preset(&de_boor_test_cases[preset - 1]);
                degree = de_boor_test_cases[preset - 1].p;
            } else {
                current_preset = nullptr;
            }
        }
        if (preset > 0) {
            ImGui::Checkbox("Show Expected (Black)", &show_expected);
        }

        ImGui::End();
    }

    /** Loads the specified test case preset. */
    void load_preset(CurveTestCase* test_case) {
        current_preset = test_case;

        handles.clear();
        for (int i = 0; i < test_case->control_points.size(); i++) {
            handles.push_back(std::make_shared<Handle_3_3>(controls_color, test_case->control_points[i], aspect, handleSize));
        }

        steps = test_case->expected_number_of_points;
        if (steps > 1) {
            // We are showing the entire curve.
            show_t_point = false;
        } else {
            // We are showing only a single point for the hermit test.
            show_t_point = true;
            steps = 0;
        }

        t = test_case->t;
    }

    /**
     * {@copydoc PB009Application::on_mouse_button}
     */
    void on_mouse_button(int button, int action, int mods) override {
        if (!ImGui::GetIO().WantCaptureMouse) {
            if (button == GLFW_MOUSE_BUTTON_LEFT) {
                if (action == GLFW_PRESS) {
                    is_pressed = true;
                    mouse_on_press = glm::vec2(mouse_pos_norm.x, mouse_pos_norm.y);
                    // Checks for collision with all handles.
                    for (auto object : handles) {
                        if (object->hit(mouse_on_press)) {
                            active_handle = object;
                            return;
                        }
                    }
                    if (active_handle == nullptr) {
                        // Creates a new point if none was clicked.
                        mouse_on_press = glm::vec2(mouse_pos_norm.x, mouse_pos_norm.y);
                        active_handle = std::make_shared<Handle_3_3>(controls_color, mouse_on_press, aspect, handleSize);
                        active_handle->set_center(mouse_pos_norm);
                        handles.push_back(active_handle);
                        preset = 0;
                        max_de_boor_degree++;
                    }

                } else if (action == GLFW_RELEASE) {
                    is_pressed = false;
                    active_handle = nullptr;
                }
            } else if (button == GLFW_MOUSE_BUTTON_RIGHT) {
                if (action == GLFW_PRESS) {
                    // Deletes the last point.
                    if (handles.size() > 0) {
                        handles.pop_back();
                        preset = 0;
                        max_de_boor_degree--;
                    }
                }
            }
        }
    }

    /**
     * {@copydoc PB009Application::on_mouse_move}
     */
    void on_mouse_move(double x, double y) override {
        // If the mouse position goes out of the window, do nothing.
        if (x < 0.0 || x > width || y < 0.0 || y > height)
            return;

        // Calculate the mouse position in normalized coordinates.
        mouse_pos_norm =
            glm::vec2(2.0f * (static_cast<float>(x) / width - 0.5f), 2.0f * ((height - static_cast<float>(y)) / height - 0.5f));

        // If a handle is active, change its position.
        if (is_pressed == true) {
            if (active_handle != nullptr) {
                active_handle->set_center(mouse_pos_norm);
                preset = 0;
            }
        }
    }

    /**
     * {@copydoc PB009Application::on_key_pressed}
     */
    void on_key_pressed(int key, int scancode, int action, int mods) override {
        if (action == GLFW_PRESS) {
            if (key == GLFW_KEY_EQUAL || key == GLFW_KEY_KP_ADD)
                steps += 1;
            else if (key == GLFW_KEY_MINUS || key == GLFW_KEY_KP_SUBTRACT)
                steps = (steps < 1) ? 0 : steps - 1;
        }
    }

    // ----------------------------------------------------------------------------
    // Assignment
    // ----------------------------------------------------------------------------
    /** For more information, see the application.cpp file. */
    static std::vector<glm::vec2> solve_de_boor(std::vector<glm::vec2> control_points, std::vector<float> U, int steps, unsigned int p);

    /** For more information, see the application.cpp file. */
    static glm::vec2 de_boor(std::vector<glm::vec2> control_points, std::vector<float> U, unsigned int p, float t, unsigned int k,
                             unsigned int i);

    /** For more information, see the application.cpp file. */
    static unsigned int findKnotSpan(std::vector<float> U, float t, unsigned int p);
};
