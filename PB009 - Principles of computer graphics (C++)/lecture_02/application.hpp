// ################################################################################
// Common Framework for Computer Graphics Courses at FI MUNI.
//
// Copyright (c) Visitlab (https://visitlab.fi.muni.cz)
// All rights reserved.
// ################################################################################

#pragma once

#define GLFW_INCLUDE_NONE // Prevents the GLFW header from including the OpenGL header.

#include "GLFW/glfw3.h"
#include "clipping_result.hpp"
#include "color.hpp"
#include "csv_loader.hpp"
#include "glad/glad.h"
#include "handle_3_3.hpp"
#include "imgui.h"
#include "line_3_3.hpp"
#include "pb009_application.h"
#include "rectangle_3_3.hpp"
#include "triangle_3_3.hpp"
#include <string>

enum ALGORITHM { PINEDA, COHEN_SUTHERLAND, CYRUS_BECK };

/** The definition of a test case for the Pineda algorithm. */
struct PinedaTestCase {
    glm::vec2 a;
    glm::vec2 b;
    glm::vec2 c;
    std::string file_name;
    bool has_alt = false;

    friend std::ostream& operator<<(std::ostream& lhs, const PinedaTestCase& rhs) {
        lhs << "A=[" << rhs.a.x << "," << rhs.a.y << "], ";
        lhs << "B=[" << rhs.b.x << "," << rhs.b.y << "], ";
        lhs << "C=[" << rhs.c.x << "," << rhs.c.y << "]";
        return lhs;
    }
};

/** The list of individual test cases. */
inline std::vector<PinedaTestCase> pineda_test_cases{
    {glm::vec2(3, 3), glm::vec2(8, 10), glm::vec2(12, 5), "pineda_general_cw.csv"},
    {glm::vec2(3, 3), glm::vec2(12, 5), glm::vec2(8, 10), "pineda_general_ccw.csv"},
    // Test if it correctly handles the centers of the points
    {glm::vec2(16, 6), glm::vec2(15, 15), glm::vec2(27, 5), "pineda_middle_cw.csv"},
    {glm::vec2(27, 5), glm::vec2(15, 15), glm::vec2(16, 6), "pineda_middle_ccw.csv"},
    {glm::vec2(15.5, 5.5), glm::vec2(15.5, 15.5), glm::vec2(25.5, 5.5), "pineda_middle_inclusive_botleft_cw.csv"},
    {glm::vec2(25.5, 5.5), glm::vec2(15.5, 15.5), glm::vec2(15.5, 5.5), "pineda_middle_inclusive_botleft_ccw.csv"},
    {glm::vec2(25.5, 5.5), glm::vec2(15.5, 15.5), glm::vec2(25.5, 15.5), "pineda_middle_inclusive_topright_cw.csv"},
    {glm::vec2(25.5, 15.5), glm::vec2(15.5, 15.5), glm::vec2(25.5, 5.5), "pineda_middle_inclusive_topright_ccw.csv"},
};

/** The definition of a test case for the Pineda algorithm. */
struct CohenSutherlandTestCase {
    glm::vec2 rectangle_a;
    glm::vec2 rectangle_b;
    glm::vec2 line_a;
    glm::vec2 line_b;
    ClippingResult result;
    std::string name;

    CohenSutherlandTestCase(std::vector<float> params, int id)
        : rectangle_a({params[0], params[1]}), rectangle_b({params[2], params[3]}), line_a({params[4], params[5]}),
          line_b({params[6], params[7]}),
          result(ClippingResult({params[8], params[9]}, {params[10], params[11]}, static_cast<bool>(params[12]))),
          name("Test #" + std::to_string(id)) {}

    friend std::ostream& operator<<(std::ostream& lhs, const CohenSutherlandTestCase& rhs) {
        lhs << "R1=[" << rhs.rectangle_a.x << "," << rhs.rectangle_a.y << "], ";
        lhs << "R2=[" << rhs.rectangle_b.x << "," << rhs.rectangle_b.y << "], ";
        lhs << "L1=[" << rhs.line_a.x << "," << rhs.line_a.y << "], ";
        lhs << "L2=[" << rhs.line_b.x << "," << rhs.line_b.y << "]";
        return lhs;
    }
};

/** The definition of a test case for the Cyrus-Beck algorithm. */
struct CyrusBeckTestCase {
    glm::vec2 triangle_a;
    glm::vec2 triangle_b;
    glm::vec2 triangle_c;
    glm::vec2 line_a;
    glm::vec2 line_b;
    ClippingResult result;
    std::string name;

    CyrusBeckTestCase(std::vector<float> params, int id)
        : triangle_a({params[0], params[1]}), triangle_b({params[2], params[3]}), triangle_c({params[4], params[5]}),
          line_a({params[6], params[7]}), line_b({params[8], params[9]}),
          result(ClippingResult({params[10], params[11]}, {params[12], params[13]}, static_cast<bool>(params[14]))),
          name("Test #" + std::to_string(id)) {}

    friend std::ostream& operator<<(std::ostream& lhs, const CyrusBeckTestCase& rhs) {
        lhs << "Triangle A=[" << rhs.triangle_a.x << "," << rhs.triangle_a.y << "], ";
        lhs << "Triangle B=[" << rhs.triangle_b.x << "," << rhs.triangle_b.y << "], ";
        lhs << "Triangle C=[" << rhs.triangle_c.x << "," << rhs.triangle_c.y << "], ";
        lhs << "Line A=[" << rhs.line_a.x << "," << rhs.line_a.y << "], ";
        lhs << "Line B=[" << rhs.line_b.x << "," << rhs.line_b.y << "]";
        return lhs;
    }
};

class Application : public PB009Application {
  protected:
    // ----------------------------------------------------------------------------
    // Variables common for some algorithms
    // ----------------------------------------------------------------------------
    /** The normalized mouse position (from -1 to 1).*/
    glm::vec2 mouse_pos_norm;
    float handleSize = 0.05f;
    bool is_pressed = false;
    glm::vec2 mouse_on_press;
    Handle_3_3* active_handle = nullptr;

    // ----------------------------------------------------------------------------
    // Variables for the Pineda algorithm
    // ----------------------------------------------------------------------------
    glm::vec2 pd_center_offset = glm::vec2(0, 0);
    Raster pd_raster;
    Handle_3_3 pd_triangle_a;
    Handle_3_3 pd_triangle_b;
    Handle_3_3 pd_triangle_c;
    Line_3_3 pd_line_ab;
    Line_3_3 pd_line_bc;
    Line_3_3 pd_line_ca;
    glm::vec2 pd_mouse_raster_pos;
    /** The currently selected preset for Pineda assignment. */
    int pd_preset = 0;

    // ----------------------------------------------------------------------------
    // Variables for the Cohen-Sutherland algorithm
    // ----------------------------------------------------------------------------
    Rectangle_3_3 cs_clipping_rectangle;
    Handle_3_3 cs_top_left_handle;
    Handle_3_3 cs_bottom_right_handle;
    Handle_3_3 cs_p1_handle;
    Handle_3_3 cs_p2_handle;
    Handle_3_3 cs_clipping_p1;
    Handle_3_3 cs_clipping_p2;
    Line_3_3 cs_line;
    Line_3_3 cs_clipping_line;
    /** The latest clipping result for Cohen-Sutherland. */
    ClippingResult cs_result;
    /** The test cases for Cohen-Sutherland. */
    std::vector<CohenSutherlandTestCase> cs_test_cases;
    /** The currently selected preset for Cohen-Sutherland assignment. */
    int cs_preset = 0;

    // ----------------------------------------------------------------------------
    // Variables for the Cyrus-Beck algorithm
    // ----------------------------------------------------------------------------
    Triangle_3_3 cb_triangle;
    Handle_3_3 cb_triangle_a_handle;
    Handle_3_3 cb_triangle_b_handle;
    Handle_3_3 cb_triangle_c_handle;
    Handle_3_3 cb_p1_handle;
    Handle_3_3 cb_p2_handle;
    Handle_3_3 cb_clipping_p1;
    Handle_3_3 cb_clipping_p2;
    Line_3_3 cb_line;
    Line_3_3 cb_clipping_line;
    /** The latest clipping result for Cyrus-Beck. */
    ClippingResult cb_result;
    /** The test cases for Cyrus-Beck. */
    std::vector<CyrusBeckTestCase> cb_test_cases;
    /** The currently selected preset for Cyrus-Beck assignment. */
    int cb_preset = 0;

    // ----------------------------------------------------------------------------
    // Variables (GUI)
    // ----------------------------------------------------------------------------
    /** Select algorithm for line rasterization. */
    int gui_algorithm = PINEDA;
    /** The handle colors. */
    Color salmon = Color(0.945, 0.549, 0.486);
    Color green = Color(0.49, 0.95, 0.68);
    Color blue = Color(0.49, 0.76, 0.95);
    Color magenta = Color(0.76, 0.0, 0.76);
    Color yellow = Color(0.76, 0.76, 0);

    // ----------------------------------------------------------------------------
    // Constructors & Destructors
    // ----------------------------------------------------------------------------
  public:
    /**
     * Constructs a new @link Application with a custom width and height.
     *
     * @param 	initial_width 	The initial width of the window.
     * @param 	initial_height	The initial height of the window.
     * @param 	arguments	  	The command line arguments used to obtain the application directory.
     */
    Application(int initial_width, int initial_height, std::vector<std::string> arguments)
        : PB009Application(initial_width, initial_height, arguments) {

        const float aspect = width / static_cast<float>(height);
        // Initializes scene for Pineda algorithm.
        pd_raster = Raster(initial_width, initial_height, 40, pd_center_offset);
        pd_triangle_a = Handle_3_3(salmon, glm::vec2(-0.5, -0.5), aspect, handleSize);
        pd_triangle_b = Handle_3_3(blue, glm::vec2(0.5, -0.5), aspect, handleSize);
        pd_triangle_c = Handle_3_3(green, glm::vec2(0.0, 0.5), aspect, handleSize);

        // Initializes scene for Cohen-Sutherland algorithm.
        cs_top_left_handle = Handle_3_3(salmon, glm::vec2(-0.45, 0.45), aspect, handleSize);
        cs_bottom_right_handle = Handle_3_3(yellow, glm::vec2(0.45, -0.45), aspect, handleSize);
        cs_p1_handle = Handle_3_3(magenta, glm::vec2(-0.35, -0.35), aspect, handleSize);
        cs_p2_handle = Handle_3_3(blue, glm::vec2(0.35, 0.35), aspect, handleSize);
        cs_clipping_p1 = Handle_3_3(green, glm::vec2(0.0, 0.0), aspect, handleSize);
        cs_clipping_p2 = Handle_3_3(green, glm::vec2(0.0, 0.0), aspect, handleSize);

        int i = 0;
        while (true) {
            std::vector<float> params = CSVLoader::read_csv_row(lecture_folder_path / "tests" / "csv" / "cohen_sutherland.csv", i);
            if (!params.size())
                break;
            cs_test_cases.push_back({params, i});
            i++;
        }

        // Initializes scene for Cyrus-Beck algorithm.
        cb_triangle_a_handle = Handle_3_3(salmon, glm::vec2(-0.5, -0.5), aspect, handleSize);
        cb_triangle_b_handle = Handle_3_3(salmon, glm::vec2(0.5, -0.5), aspect, handleSize);
        cb_triangle_c_handle = Handle_3_3(salmon, glm::vec2(0.0, 0.5), aspect, handleSize);
        cb_p1_handle = Handle_3_3(blue, glm::vec2(-0.75, -0.75), aspect, handleSize);
        cb_p2_handle = Handle_3_3(blue, glm::vec2(0.75, 0.75), aspect, handleSize);
        cb_clipping_p1 = Handle_3_3(green, glm::vec2(0.0, 0.0), aspect, handleSize);
        cb_clipping_p2 = Handle_3_3(green, glm::vec2(0.0, 0.0), aspect, handleSize);

        i = 0;
        while (true) {
            std::vector<float> params = CSVLoader::read_csv_row(lecture_folder_path / "tests" / "csv" / "cyrus_beck.csv", i);
            if (!params.size())
                break;
            cb_test_cases.push_back({params, i});
            i++;
        }

        // Sets background color to white.
        glClearColor(1.0, 1.0, 1.0, 1.0);
    }

    /** Destroys the {@link Application} and releases the allocated resources. */
    virtual ~Application() override {}

    // ----------------------------------------------------------------------------
    // Render
    // ----------------------------------------------------------------------------

    /** @copydoc PB009Application::render */
    void render() override {
        switch (gui_algorithm) {
        case PINEDA:
            render_pineda();
            break;
        case COHEN_SUTHERLAND:
            render_cohen_sutherland();
            break;
        case CYRUS_BECK:
            render_cyrus_beck();
            break;
        }
    }

    glm::vec2 get_raster_relative_position(const Handle_3_3& handle) {
        return ((handle.get_center() + 1.f) / 2.f) * glm::vec2(pd_raster.get_width(), pd_raster.get_height());
    }

    /** Renders the canvas with Pineda assignment. */
    void render_pineda() {
        activate_render_buffer();

        pd_raster.fill(Color::WHITE);

        // We use non rounded position relative to the raster.
        const glm::vec2 a = get_raster_relative_position(pd_triangle_a);
        const glm::vec2 b = get_raster_relative_position(pd_triangle_b);
        const glm::vec2 c = get_raster_relative_position(pd_triangle_c);

        pineda(a, b, c, pd_raster, Color::DEFAULT_COLOR);

        // Displays the raster.
        display_raster(pd_raster);

        // Rasterizes handles.
        pd_triangle_a.draw(default_unlit_program);
        pd_triangle_b.draw(default_unlit_program);
        pd_triangle_c.draw(default_unlit_program);

        // Rasterizes line.
        pd_line_ab.update(pd_triangle_a.get_center(), pd_triangle_b.get_center());
        pd_line_bc.update(pd_triangle_b.get_center(), pd_triangle_c.get_center());
        pd_line_ca.update(pd_triangle_c.get_center(), pd_triangle_a.get_center());

        pd_line_ab.draw(default_unlit_program);
        pd_line_bc.draw(default_unlit_program);
        pd_line_ca.draw(default_unlit_program);

        // Resets the OpenGL state.
        glBindTexture(GL_TEXTURE_2D, 0);
        glBindVertexArray(0);
        glUseProgram(0);
    }

    /** Renders the canvas with the Cohen-Sutherland assignment. */
    void render_cohen_sutherland() {
        activate_render_buffer();

        // Renders the clipping rectangle.
        const glm::vec2 rect_point_a = cs_top_left_handle.get_center();
        const glm::vec2 rect_point_b = cs_bottom_right_handle.get_center();
        cs_clipping_rectangle.update(rect_point_a, rect_point_b);
        cs_clipping_rectangle.draw(default_unlit_program, Color(0.5, 0.5, 0.5));
        cs_top_left_handle.draw(default_unlit_program);
        cs_bottom_right_handle.draw(default_unlit_program);

        // Renders the line.
        const glm::vec2 p1 = cs_p1_handle.get_center();
        const glm::vec2 p2 = cs_p2_handle.get_center();
        cs_line.update(p1, p2);
        cs_line.draw(default_unlit_program);
        cs_p1_handle.draw(default_unlit_program);
        cs_p2_handle.draw(default_unlit_program);

        // Uses the Cohen-Sutherland algorithm to calculate the positions of the clipping points.
        cs_result = cohen_sutherland(rect_point_a, rect_point_b, p1, p2);

        // If clipping occurs, updates and draws the clipping points.
        if (cs_result.visible) {
            cs_clipping_p1.set_center(cs_result.point_a);
            cs_clipping_p1.draw(default_unlit_program);
            cs_clipping_p2.set_center(cs_result.point_b);
            cs_clipping_p2.draw(default_unlit_program);
        }

        // Resets the OpenGL state.
        glBindTexture(GL_TEXTURE_2D, 0);
        glBindVertexArray(0);
        glUseProgram(0);
    }

    /** Renders the canvas with Cyrus-Beck assignment. */
    void render_cyrus_beck() {
        activate_render_buffer();

        // Renders the clipping rectangle.
        const glm::vec2 a = cb_triangle_a_handle.get_center();
        const glm::vec2 b = cb_triangle_b_handle.get_center();
        const glm::vec2 c = cb_triangle_c_handle.get_center();

        cb_triangle.update_position(a, b, c);
        cb_triangle.draw(default_unlit_program, Color(0.6, 0.6, 0.6));

        cb_triangle_a_handle.draw(default_unlit_program);
        cb_triangle_b_handle.draw(default_unlit_program);
        cb_triangle_c_handle.draw(default_unlit_program);

        // Renders the lines.
        const glm::vec2 p1 = cb_p1_handle.get_center();
        const glm::vec2 p2 = cb_p2_handle.get_center();
        cb_line.update(p1, p2);
        cb_line.draw(default_unlit_program);
        cb_p1_handle.draw(default_unlit_program);
        cb_p2_handle.draw(default_unlit_program);

        // Uses the Cyrus-Beck algorithm to calculate the positions of the clipping points.
        cb_result =
            cyrus_beck(cb_triangle_a_handle.get_center(), cb_triangle_b_handle.get_center(), cb_triangle_c_handle.get_center(), p1, p2);

        // If clipping occurs, update and draw the clipping points.
        if (cb_result.visible) {
            cs_clipping_p1.set_center(cb_result.point_a);
            cs_clipping_p1.draw(default_unlit_program);
            cs_clipping_p2.set_center(cb_result.point_b);
            cs_clipping_p2.draw(default_unlit_program);
        }

        // Resets the OpenGL state.
        glBindTexture(GL_TEXTURE_2D, 0);
        glBindVertexArray(0);
        glUseProgram(0);
    }

    // ----------------------------------------------------------------------------
    // GUI
    // ----------------------------------------------------------------------------

    /** @copydoc PB009Application::render_ui */
    void render_ui() override {
        ImGui::Begin("Select algorithm", nullptr, ImGuiWindowFlags_NoDecoration);
        ImGui::SetWindowSize(ImVec2(400, 220));

        // Pineda GUI
        ImGui::RadioButton("Pineda", &gui_algorithm, PINEDA);

        if (gui_algorithm == PINEDA) {
            const char* pineda_preset_labels[9]; // size = pineda_test_cases.size() + 1
            pineda_preset_labels[0] = "Custom";
            for (int i = 0; i < pineda_test_cases.size(); i++) {
                pineda_preset_labels[i + 1] = pineda_test_cases[i].file_name.c_str();
            }
            // TODO: Make comboboxes using ImGui::ComboBegin and ImGui::ComboEnd
            if (ImGui::Combo("Preset", &pd_preset, pineda_preset_labels, IM_ARRAYSIZE(pineda_preset_labels))) {
                if (pd_preset > 0) {
                    pd_triangle_a.set_center(
                        screen_to_opengl_normalized(pd_raster.convert_raster_to_screen_precisely(pineda_test_cases[pd_preset - 1].a)));
                    pd_triangle_b.set_center(
                        screen_to_opengl_normalized(pd_raster.convert_raster_to_screen_precisely(pineda_test_cases[pd_preset - 1].b)));
                    pd_triangle_c.set_center(
                        screen_to_opengl_normalized(pd_raster.convert_raster_to_screen_precisely(pineda_test_cases[pd_preset - 1].c)));
                }
            }

            glm::vec2 a = get_raster_relative_position(pd_triangle_a);
            glm::vec2 b = get_raster_relative_position(pd_triangle_b);
            glm::vec2 c = get_raster_relative_position(pd_triangle_c);
            std::stringstream text_a, text_b, text_c;
            text_a << "Point A (Salmon): [" << a.x << "," << a.y << "]";
            text_b << "Point B (Blue): [" << b.x << "," << b.y << "]";
            text_c << "Point C (Green): [" << c.x << "," << c.y << "]";
            ImGui::Text(text_a.str().c_str());
            ImGui::Text(text_b.str().c_str());
            ImGui::Text(text_c.str().c_str());
        }

        // Cohen-Sutherland GUI
        ImGui::RadioButton("Cohen-Sutherland", &gui_algorithm, COHEN_SUTHERLAND);
        if (gui_algorithm == COHEN_SUTHERLAND) {
            const char* cs_preset_labels[80];
            cs_preset_labels[0] = "Custom";
            for (int i = 0; i < cs_test_cases.size(); i++) {
                cs_preset_labels[i + 1] = cs_test_cases[i].name.c_str();
            }

            if (ImGui::Combo("Preset", &cs_preset, cs_preset_labels, IM_ARRAYSIZE(cs_preset_labels))) {
                if (cs_preset > 0) {
                    cs_top_left_handle.set_center(cs_test_cases[cs_preset - 1].rectangle_a);
                    cs_bottom_right_handle.set_center(cs_test_cases[cs_preset - 1].rectangle_b);
                    cs_p1_handle.set_center(cs_test_cases[cs_preset - 1].line_a);
                    cs_p2_handle.set_center(cs_test_cases[cs_preset - 1].line_b);
                }
            }

            std::stringstream text_rectangle, text_line;
            text_rectangle << "Rectangle: [" << cs_top_left_handle.get_center().x << "," << cs_top_left_handle.get_center().y << "]["
                           << cs_bottom_right_handle.get_center().x << "," << cs_bottom_right_handle.get_center().y << "]";
            text_line << "Line: [" << cs_p1_handle.get_center().x << "," << cs_p1_handle.get_center().y << "]["
                      << cs_p2_handle.get_center().x << "," << cs_p2_handle.get_center().y << "]";
            ImGui::Text(text_rectangle.str().c_str());
            ImGui::Text(text_line.str().c_str());
            ImGui::Text("--------------RESULT--------------");
            std::stringstream text_points, text_expected;
            if (cs_result.visible) {
                text_points << "Yours:    [" << cs_result.point_a.x << "," << cs_result.point_a.y << "][" << cs_result.point_b.x << ","
                            << cs_result.point_b.y << "]";
                if (cs_preset > 0) {
                    text_expected << "Expected: [" << cs_test_cases[cs_preset - 1].result.point_a.x << ","
                                  << cs_test_cases[cs_preset - 1].result.point_a.y << "][" << cs_test_cases[cs_preset - 1].result.point_b.x
                                  << "," << cs_test_cases[cs_preset - 1].result.point_b.y << "]";
                }
            } else {
                text_points << "Yours: OUSIDE";
                if (cs_preset > 0) {
                    text_expected << (cs_test_cases[cs_preset - 1].result.visible ? "Expected: INSIDE" : "Expected: OUTSIDE");
                }
            }
            ImGui::Text(text_points.str().c_str());
            if (cs_preset > 0) {
                ImGui::Text(text_expected.str().c_str());
            }
        }

        // Cyrus-Beck GUI
        ImGui::RadioButton("Cyrus-Beck", &gui_algorithm, CYRUS_BECK);
        if (gui_algorithm == CYRUS_BECK) {
            const char* cb_preset_labels[34];
            cb_preset_labels[0] = "Custom";
            for (int i = 0; i < cb_test_cases.size(); i++) {
                cb_preset_labels[i + 1] = cb_test_cases[i].name.c_str();
            }

            if (ImGui::Combo("Preset", &cb_preset, cb_preset_labels, IM_ARRAYSIZE(cb_preset_labels))) {
                if (cb_preset > 0) {
                    cb_triangle_a_handle.set_center(cb_test_cases[cb_preset - 1].triangle_a);
                    cb_triangle_b_handle.set_center(cb_test_cases[cb_preset - 1].triangle_b);
                    cb_triangle_c_handle.set_center(cb_test_cases[cb_preset - 1].triangle_c);
                    cb_p1_handle.set_center(cb_test_cases[cb_preset - 1].line_a);
                    cb_p2_handle.set_center(cb_test_cases[cb_preset - 1].line_b);
                }
            }

            std::stringstream text_triangle, text_line;
            text_triangle << "Triangle: [" << cb_triangle_a_handle.get_center().x << "," << cb_triangle_a_handle.get_center().y << "]["
                          << cb_triangle_b_handle.get_center().x << "," << cb_triangle_b_handle.get_center().y << "]["
                          << cb_triangle_c_handle.get_center().x << "," << cb_triangle_c_handle.get_center().y << "]";
            text_line << "Line: [" << cb_p1_handle.get_center().x << "," << cb_p1_handle.get_center().y << "]["
                      << cb_p2_handle.get_center().x << "," << cb_p2_handle.get_center().y << "]";
            ImGui::Text(text_triangle.str().c_str());
            ImGui::Text(text_line.str().c_str());
            ImGui::Text("--------------RESULT--------------");
            std::stringstream text_points, text_expected;
            if (cb_result.visible) {
                text_points << "Yours:    [" << cb_result.point_a.x << "," << cb_result.point_a.y << "][" << cb_result.point_b.x << ","
                            << cb_result.point_b.y << "]";
                if (cb_preset > 0) {
                    text_expected << "Expected: [" << cb_test_cases[cb_preset - 1].result.point_a.x << ","
                                  << cb_test_cases[cb_preset - 1].result.point_a.y << "][" << cb_test_cases[cb_preset - 1].result.point_b.x
                                  << "," << cb_test_cases[cb_preset - 1].result.point_b.y << "]";
                }
            } else {
                text_points << "Yours: OUSIDE";
                if (cb_preset > 0) {
                    text_expected << (cb_test_cases[cb_preset - 1].result.visible ? "Expected: INSIDE" : "Expected: OUTSIDE");
                }
            }
            ImGui::Text(text_points.str().c_str());
            if (cb_preset > 0) {
                ImGui::Text(text_expected.str().c_str());
            }
        }
        ImGui::End();
    }

    // ----------------------------------------------------------------------------
    // Input Events
    // ----------------------------------------------------------------------------

    /** @copydoc PB009Application::on_resize */
    void on_resize(int width, int height) override {
        PB009Application::on_resize(width, height);
        pd_raster.on_resize(width, height);
    }

    /** {@copydoc PB009Application::on_mouse_button} */
    void on_mouse_button(int button, int action, int mods) override {
        if (button == GLFW_MOUSE_BUTTON_LEFT) {
            if (action == GLFW_PRESS) {
                is_pressed = true;
                mouse_on_press = glm::vec2(mouse_pos_norm.x, mouse_pos_norm.y);
                // Sets the active handle.
                switch (gui_algorithm) {
                case PINEDA:
                    on_mouse_button_pd(button, action, mods);
                    break;
                case COHEN_SUTHERLAND:
                    on_mouse_button_cs(button, action, mods);
                    break;
                case CYRUS_BECK:
                    on_mouse_button_cb(button, action, mods);
                    break;
                }
            } else if (action == GLFW_RELEASE) {
                is_pressed = false;
                active_handle = nullptr;
            }
        }
    }

    /**
     * Sets the active handle for the Pineda assignment.
     *
     * @param button The mouse button that was pressed or released.
     * @param action One of GLFW_PRESS or GLFW_RELEASE.
     * @param mods   Bit field describing which modifier keys were held down.
     */
    void on_mouse_button_pd(int button, int action, int mods) {
        if (pd_triangle_a.hit(mouse_on_press)) {
            active_handle = &pd_triangle_a;
        } else if (pd_triangle_b.hit(mouse_on_press)) {
            active_handle = &pd_triangle_b;
        } else if (pd_triangle_c.hit(mouse_on_press)) {
            active_handle = &pd_triangle_c;
        } else {
            return;
        }
    }

    /**
     * Sets the active handle for Cohen-Sutherland assignment.
     *
     * @param button The mouse button that was pressed or released.
     * @param action One of GLFW_PRESS or GLFW_RELEASE.
     * @param mods Bit field describing which modifier keys were held down.
     */
    void on_mouse_button_cs(int button, int action, int mods) {
        if (cs_top_left_handle.hit(mouse_on_press)) {
            active_handle = &cs_top_left_handle;
        } else if (cs_bottom_right_handle.hit(mouse_on_press)) {
            active_handle = &cs_bottom_right_handle;
        } else if (cs_p1_handle.hit(mouse_on_press)) {
            active_handle = &cs_p1_handle;
        } else if (cs_p2_handle.hit(mouse_on_press)) {
            active_handle = &cs_p2_handle;
        }
    }

 /**
     * Sets the active handle for Cyrus-Beck assignment.
     *
     * @param button The mouse button that was pressed or released.
     * @param action One of GLFW_PRESS or GLFW_RELEASE.
     * @param mods Bit field describing which modifier keys were held down.
     */
    void on_mouse_button_cb(int button, int action, int mods) {
        if (cb_triangle_a_handle.hit(mouse_on_press)) {
            active_handle = &cb_triangle_a_handle;
        } else if (cb_triangle_b_handle.hit(mouse_on_press)) {
            active_handle = &cb_triangle_b_handle;
        } else if (cb_triangle_c_handle.hit(mouse_on_press)) {
            active_handle = &cb_triangle_c_handle;
        } else if (cb_p1_handle.hit(mouse_on_press)) {
            active_handle = &cb_p1_handle;
        } else if (cb_p2_handle.hit(mouse_on_press)) {
            active_handle = &cb_p2_handle;
        }
    }

   /** {@copydoc PB009Application::on_mouse_move} */
    void on_mouse_move(double x, double y) override {
        // If the mouse position goes out of the window, do nothing.
        if (x < 0.0 || x > width || y < 0.0 || y > height)
            return;

        // Calculates the current mouse position in normalized coordinates.
        mouse_pos_norm = screen_to_opengl_normalized(x, y);

        // Sets a new position for the active handle, if there is any.
        if (is_pressed == true) {
            if (active_handle != nullptr) {
                active_handle->set_center(mouse_pos_norm);
                pd_preset = 0;
                cs_preset = 0;
                cb_preset = 0;
            }
        }
    }

    // ----------------------------------------------------------------------------
    // Assignment
    // ----------------------------------------------------------------------------
    /** For more information see application.cpp file. */
    static void pineda(glm::vec2 a, glm::vec2 b, glm::vec2 c, Raster& raster, Color color);

    /** For more information see application.cpp file. */
    static ClippingResult cohen_sutherland(glm::vec2 rect_point_a, glm::vec2 rect_point_b, glm::vec2 line_point_a, glm::vec2 line_point_b);

    /** For more information see application.cpp file. */
    static ClippingResult cyrus_beck(glm::vec2 triangle_a, glm::vec2 triangle_b, glm::vec2 triangle_c, glm::vec2 line_point_a,
                                     glm::vec2 line_point_b);
};
