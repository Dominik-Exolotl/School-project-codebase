// ###############################################################################
// Common Framework for Computer Graphics Courses at FI MUNI.
// 
// Copyright (c) 2021-2022 Visitlab (https://visitlab.fi.muni.cz)
// All rights reserved.
// ################################################################################

#pragma once

#include "geometry_3_3.hpp"
#include "program.hpp"
#include <glm/gtc/type_ptr.hpp>
#include "color.hpp"

/** The basic representation of a line geometry that can be rendered into the OpenGL context. */
class Line_3_3 : public Geometry_3_3 {

    /** The UBO storing the model data. */
    GLuint model_ubo;

    std::pair<glm::vec3, glm::vec3> points;

    // ----------------------------------------------------------------------------
    // Constructors
    // ----------------------------------------------------------------------------
public:
    Line_3_3()
        : Geometry_3_3(
            GL_LINES,
            std::vector<float>{0.0, 0.0, 0.0, 1.0, 1.0, 0.0}, // positions
            std::vector<uint32_t>{},                          // indices
            std::vector<float>{},                             // normals
            std::vector<float>{1.0, 1.0, 1.0, 1.0, 1.0, 1.0}  // colors
            ) {
    }

    // ----------------------------------------------------------------------------
    // Methods
    // ----------------------------------------------------------------------------
public:
    /**
     * Renders the line into the current OpenGL context using a provided shader.
     *
     * @param 	program	The shader program that will be used when rendering this line.
     */
    void draw(const ShaderProgram& program, Color color = Color::RED, glm::mat4 projection = glm::mat4(1.0f),
              glm::mat4 view = glm::mat4(1.0f), bool depthTest = false) const {
        const bool prevDepthTest = glIsEnabled(GL_DEPTH_TEST);
        if (depthTest)
            glEnable(GL_DEPTH_TEST);
        else
            glDisable(GL_DEPTH_TEST);

        program.use();
        glUniform4f(program.get_uniform_location("mat_diffuse"), color.r, color.g, color.b, color.a);
        glUniformMatrix4fv(program.get_uniform_location("projection"), 1, GL_FALSE, value_ptr(projection));
        glUniformMatrix4fv(program.get_uniform_location("view"), 1, GL_FALSE, value_ptr(view));
        glUniformMatrix4fv(program.get_uniform_location("model"), 1, GL_FALSE, value_ptr(glm::mat4(1)));
        bind_vao();
        glDrawArrays(mode, 0, draw_arrays_count);

        if (prevDepthTest)
            glEnable(GL_DEPTH_TEST);
        else
            glDisable(GL_DEPTH_TEST);
    }

    /**
     * Updates the line.
     *
     * @param 	p1x	The x-coordinate of the first point.
     * @param 	p1y	The y-coordinate of the first point.
     * @param 	p1z	The z-coordinate of the first point.
     * @param 	p2x	The x-coordinate of the second point.
     * @param 	p2y	The y-coordinate of the second point.
     * @param 	p2z	The z-coordinate of the second point.
     */
    void update(float p1x, float p1y, float p1z, float p2x, float p2y, float p2z) {
        update(glm::vec3(p1x, p1y, p1z), glm::vec3(p2x, p2y, p2z));
    }

    void update(glm::vec2 p1, glm::vec2 p2) { update(p1.x, p1.y, 0.f, p2.x, p2.y, 0.f); }

    void update(glm::vec3 p1, glm::vec3 p2) {
        points.first = p1;
        points.first = p2;

        // the buffer can be interleaved
        glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer);

        std::array<float, 3> vertexA = {p1.x, p1.y, p1.z};
        glBufferSubData(GL_ARRAY_BUFFER, 0 * elements_per_vertex * sizeof(float), 3 * sizeof(float), vertexA.data());

        std::array<float, 3> vertexB = {p2.x, p2.y, p2.z};
        glBufferSubData(GL_ARRAY_BUFFER, 1 * elements_per_vertex * sizeof(float), 3 * sizeof(float), vertexB.data());

        glBindBuffer(GL_ARRAY_BUFFER, 0);
    }
};
