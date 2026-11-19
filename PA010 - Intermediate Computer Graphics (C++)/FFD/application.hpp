// ################################################################################
// Common Framework for Computer Graphics Courses at FI MUNI.
//
// Copyright (c) Visitlab (https://visitlab.fi.muni.cz)
// All rights reserved.
// ################################################################################

#pragma once

#include "ffd_cube_array.hpp"
#include "geometry_3_3.hpp"
#include "gui_application.h"
#include "line_3_3.hpp"
#include "mesh.hpp"
#include "mesh_utils.hpp"
#include "opengl_application.hpp"
#include "program.hpp"
#include <array>
#include <list>
#include <map>
#include <memory>
#include <unordered_map>
#include <vector>

class Application : public OpenGLApplication {

    // ----------------------------------------------------------------------------
    // The assignment
    // ----------------------------------------------------------------------------

  public:

    /**
     * A helper structure storing the information about original and deformed control positions.
     */
    struct ControlPoints {
        std::string name;    // The name of the current mesh.
        int points_per_axis; // The number of control points per axis.
        float distance;      // The distance of the control points from the mesh.
        Ffd_cube_array deformed_positions = Ffd_cube_array(2); // The current positions of the control points (i.e., what you see on the screen at the moment).
        Ffd_cube_array original_positions = Ffd_cube_array(2); // The original positions of the control points.
    };

   

    /** You need to implemente the following methods. */
    static void free_form_deformation(ControlPoints& control_points, std::list<Vertex>& original_mesh, std::list<Vertex>& deformable_mesh);
    static glm::vec3 find_local_coordinates(const glm::vec3& X, const glm::vec3& X0, const glm::vec3& S, const glm::vec3& T, const glm::vec3& U);
    static double bernstein_basis(int i, int n, double t);
    static int binomial_coefficient(int n, int k);

    // ----------------------------------------------------------------------------
    // Implementation details - Not necessary for understanding and completing the assignment.
    // ----------------------------------------------------------------------------

    struct MeshWithGeometry {
        std::shared_ptr<TriangleMesh> mesh;
        std::shared_ptr<Geometry_3_3> geometry;
        MeshWithGeometry(std::shared_ptr<TriangleMesh> mesh, std::shared_ptr<Geometry_3_3> geometry) : mesh(mesh), geometry(geometry){};
    };
    
    static void create_original_meshes(std::map<std::string, std::shared_ptr<Application::MeshWithGeometry>>& original_meshes,
                                       std::map<std::string, std::shared_ptr<Application::MeshWithGeometry>>& deformable_meshes) {

        original_meshes["Tetrahedron"] = std::make_shared<Application::MeshWithGeometry>(MeshUtils::createMeshTetrahedron(), nullptr);
        original_meshes["T-Shape"] = std::make_shared<Application::MeshWithGeometry>(MeshUtils::createMeshTShape(), nullptr);
        original_meshes["Torus"] = std::make_shared<Application::MeshWithGeometry>(MeshUtils::createMeshTorus(), nullptr);

        deformable_meshes["Tetrahedron"] = std::make_shared<Application::MeshWithGeometry>(MeshUtils::createMeshTetrahedron(), nullptr);
        deformable_meshes["T-Shape"] = std::make_shared<Application::MeshWithGeometry>(MeshUtils::createMeshTShape(), nullptr);
        deformable_meshes["Torus"] = std::make_shared<Application::MeshWithGeometry>(MeshUtils::createMeshTorus(), nullptr);
    }

    /**
     * Creates the control points for the FFD lattice, creates two arrays of control points, one for the current
     * positions, and one for the original positions used in the FFD calculations.
     */
    static void create_control_points(std::map<std::string, std::shared_ptr<MeshWithGeometry>>& original_meshes, ControlPoints& control_points) {

        control_points.deformed_positions.clear();
        control_points.original_positions.clear();
        control_points.deformed_positions.setSize(control_points.points_per_axis);
        control_points.original_positions.setSize(control_points.points_per_axis);

        std::pair<glm::vec3, glm::vec3> min_max_coords = MeshUtils::find_min_max_coords(original_meshes[control_points.name]->mesh->vertices);
        glm::vec3 min = min_max_coords.first - glm::vec3(control_points.distance);
        glm::vec3 max = min_max_coords.second + glm::vec3(control_points.distance);
        for (int z = 0; z < control_points.points_per_axis; z++) {
            float z_difference = (max.z - min.z) * z / (control_points.points_per_axis - 1);
            for (int y = 0; y < control_points.points_per_axis; y++) {
                float y_difference = (max.y - min.y) * y / (control_points.points_per_axis - 1);
                for (int x = 0; x < control_points.points_per_axis; x++) {
                    float x_difference = (max.x - min.x) * x / (control_points.points_per_axis - 1);
                    control_points.deformed_positions.pushBack(glm::vec3(min.x + x_difference, min.y + y_difference, min.z + z_difference));
                    control_points.original_positions.pushBack(glm::vec3(min.x + x_difference, min.y + y_difference, min.z + z_difference));
                }
            }
        }
    }

    static std::shared_ptr<Geometry_3_3> createGeometryFromMesh(TriangleMesh const& mesh) {
        std::unordered_map<Vertex const*, uint32_t> from_vertices_to_indices;
        std::vector<float> vertices;
        uint32_t idx = 0U;
        for (Vertex const& vertex : mesh.vertices) {
            vertices.push_back(vertex.position.x);
            vertices.push_back(vertex.position.y);
            vertices.push_back(vertex.position.z);
            from_vertices_to_indices.insert({&vertex, idx++});
        }
        std::vector<uint32_t> indices;
        for (Face const& face : mesh.faces) {
            Edge const* e = face.edge;
            do {
                indices.push_back(from_vertices_to_indices.at(e->end));
                e = e->next;
            } while (e != face.edge);
        }
        return std::make_shared<Geometry_3_3>(GL_TRIANGLES, vertices, indices);
    }

    void on_mouse_move(double x, double y) {
        mouse_pos = glm::vec2(x, y);
        if (selected_point == nullptr) {
            OpenGLApplication::on_mouse_move(x, y);
        }
        // If mouse position goes out of window, do nothing.
        if (x < 0.0 || x > width || y < 0.0 || y > height) {
            return;
        }

        // Calculates the mouse position in normalized coordinates.
        glm::vec2 mouse_pos_norm_new =
            glm::vec2(2.0f * (static_cast<float>(x) / width - 0.5f), 2.0f * ((height - static_cast<float>(y)) / height - 0.5f));
        x_diff = mouse_pos_norm_new.x - mouse_pos_norm.x;
        y_diff = mouse_pos_norm_new.y - mouse_pos_norm.y;
        mouse_pos_norm = mouse_pos_norm_new;
        // If handle is active, change its position.
        if (is_pressed == true) {
            if (selected_point != nullptr) {

                glm::vec4 cv = glm::vec4(selected_point->x, selected_point->y, selected_point->z, 1);
                cv = projection_matrix * view_matrix * cv;
                float w = cv.w;
                cv /= w;
                cv += glm::vec4(x_diff, y_diff, 0, 0);
                cv *= w;
                cv = glm::inverse(view_matrix) * glm::inverse(projection_matrix) * cv;
                *selected_point = cv;
            }
        }
    }

    void on_mouse_button(int button, int action, int mods) override {
        if (mouse_pos.x < 0.0 || mouse_pos.x > width || mouse_pos.y < 0.0 || mouse_pos.y > height) {
            return;
        }
        OpenGLApplication::on_mouse_button(button, action, mods);
        if (button == GLFW_MOUSE_BUTTON_1) {
            if (action == GLFW_PRESS) {
                is_pressed = true;
                mouse_on_press = glm::vec2(mouse_pos);

                float color[4];
                glBindFramebuffer(GL_FRAMEBUFFER, offscreenFBO);
                glViewport(0, 0, width, height);
                glReadPixels((GLint)mouse_pos.x, (GLint)(height - mouse_pos.y), 1, 1, GL_RGBA, GL_FLOAT, color);
                glBindFramebuffer(GL_FRAMEBUFFER, 0);
                int size = control_points.deformed_positions.getSize();
                if (color[3] == 0) {
                    int x = static_cast<int>(round(color[0] * size));
                    int y = static_cast<int>(round(color[1] * size));
                    int z = static_cast<int>(round(color[2] * size));
                    if (control_points.deformed_positions.isInside(x, y, z)) {
                        selected_point = &control_points.deformed_positions.at(x, y, z);
                    }
                } else {
                    selected_point = nullptr;
                }
            } else if (action == GLFW_RELEASE) {
                is_pressed = false;
                selected_point = nullptr;
            }
        }
    }

    void on_key_pressed(int key, int scancode, int action, int mods) override {
        OpenGLApplication::on_key_pressed(key, scancode, action, mods);
        if (key == GLFW_KEY_W && action == GLFW_PRESS) {
            wireframe = !wireframe;
        }
        if (key == GLFW_KEY_S && action == GLFW_PRESS) {
            scissor = !scissor;
        }
    }

  public:
    Application(int initial_width, int initial_height, std::vector<std::string> arguments);

    void update(float delta) override;

    void render() override;

    void render_ui() override;

    void draw_mesh();

    void draw_mesh_cubes(bool rainbow);

  private:
    std::map<std::string, std::shared_ptr<MeshWithGeometry>> original_meshes;
    std::map<std::string, std::shared_ptr<MeshWithGeometry>> deformable_meshes;
    std::string current_mesh_name;
    float current_distance = 0.1f;
    int current_points_per_axis = 2;
    ShaderProgram shader;
    bool wireframe;
    bool scissor;
    bool is_gui_active;

    ControlPoints control_points;

    glm::vec2 mouse_pos;
    glm::vec2 mouse_pos_norm;
    bool is_pressed = false;
    glm::vec2 mouse_on_press;

    glm::mat4 view_matrix;
    glm::mat4 projection_matrix;
    float x_diff = 0;
    float y_diff = 0;
    glm::vec3* selected_point;

    GLuint offscreenFBO;
    GLuint offscreenTexture;
    GLuint offscreenDepth;
};
