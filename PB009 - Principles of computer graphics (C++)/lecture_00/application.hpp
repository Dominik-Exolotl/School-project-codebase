// ################################################################################
// Common Framework for Computer Graphics Courses at FI MUNI.
//
// Copyright (c) 2021-2022 Visitlab (https://visitlab.fi.muni.cz)
// All rights reserved.
// ################################################################################

#pragma once

#include "pb009_application.h"

class Application : public PB009Application {
  protected:
    // ----------------------------------------------------------------------------
    // Variables
    // ----------------------------------------------------------------------------

    /** The first vector. */
    float v1[2] = {0, 0};
    /** The second vector. */
    float v2[2] = {0, 0};
    /** The scalar value. */
    float s = 0;

  public:
    // ----------------------------------------------------------------------------
    // Constructors
    // ----------------------------------------------------------------------------

    /**
     * Constructs a new @link Application with a custom width and height.
     *
     * @param 	initial_width 	The initial width of the window.
     * @param 	initial_height	The initial height of the window.
     * @param 	arguments	  	The command line arguments used to obtain the application directory.
     */
    Application(int initial_width, int initial_height, std::vector<std::string> arguments)
        : PB009Application(initial_width, initial_height, arguments) {}

    /** Destroys the {@link Application} and releases the allocated resources. */
    virtual ~Application() {}

    // ----------------------------------------------------------------------------
    // Methods
    // ----------------------------------------------------------------------------

    /** @copydoc PB009Application::render */
    void render() override {
        glClear(GL_COLOR_BUFFER_BIT);
        glViewport(0, 0, width, height);
    }

    /** @copydoc PB009Application::render_ui */
    void render_ui() override {
       // Vector [0,0] forces the window to adjust to content.
        ImGui::SetNextWindowSize(ImVec2(0, 0));
        ImGui::Begin("Test vector operations", nullptr,
                     ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoCollapse);
        ImGui::InputFloat2("Vector v1", v1);
        ImGui::InputFloat2("Vector v2", v2);
        ImGui::InputFloat("Scalar s", &s);
        ImGui::Separator();
        const glm::vec2 v1_vector_2d = glm::vec2(v1[0], v1[1]);
        const glm::vec2 v2_vector_2d = glm::vec2(v2[0], v2[1]);
        const glm::vec2 add_result = add(v1_vector_2d, v2_vector_2d);
        const glm::vec2 mult_result = mult_scalar(v1_vector_2d, s);
        const double len_result = len(v2_vector_2d);
        ImGui::Text("v1 + v2 = [%.2f, %.2f]", add_result.x, add_result.y);
        ImGui::Separator();
        ImGui::Text("v1 * s = [%.2f, %.2f]", mult_result.x, mult_result.y);
        ImGui::Separator();
        ImGui::Text("||v2|| = %.2f", len_result);
        ImGui::End();
    }

    // ----------------------------------------------------------------------------
    // Assignment
    // ----------------------------------------------------------------------------
    /** For more information, see the application.cpp file. */
    static glm::vec2 add(glm::vec2 a, glm::vec2 b);

    /** For more information, see the application.cpp file. */
    static glm::vec2 mult_scalar(glm::vec2 vector, float scalar);

    /** For more information, see the application.cpp file. */
    static double len(glm::vec2 vector);
};
