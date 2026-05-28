// ################################################################################
// Common Framework for Computer Graphics Courses at FI MUNI.
//
// Copyright (c) Visitlab (https://visitlab.fi.muni.cz)
// All rights reserved.
// ################################################################################

#pragma once

#define GLFW_INCLUDE_NONE // Prevents the GLFW header from including the OpenGL header.

#include "camera.h"
#include "color.hpp"
#include "cube_hotfix.hpp"
#include "sphere_hotfix.hpp"
#include "cylinder_hotfix.hpp"
#include "glad/glad.h"
#include "glm/vec2.hpp"
#include "imgui.h"
#include "pb009_application.h"
#include "sphere.inl"
#include "triangle_3_3.hpp"
#include <vector>

enum ALGORITHM { SHOW_TEXTURE, PLANNAR_MAPPING, SPHERICAL_MAPPING, CYLINDRICAL_MAPPING, ALGO_PHONG };
enum OBJECT { CUBE, CYLINDER, SPHERE };

class Application : public PB009Application {
  protected:
    // ----------------------------------------------------------------------------
    // Variables (Camera)
    // ----------------------------------------------------------------------------
    /** The field of view of the camera in Y direction (in radians). */
    float camera_fovy = glm::radians(45.0f);
    /** The distance of the near plane from the camera eye. */
    float camera_near = 0.1f;
    /** The distance of the far plane from the camera eye. */
    float camera_far = 1000.f;
    /** The aspect ratio of the camera (it is set to 1 for simplification). */
    float camera_aspect = static_cast<float>(width) / height;
    /** The camera project matrix (used only for the actual camera). */
    glm::mat4 camera_projection_matrix{};
    /** The camera view matrix (used only for the actual camera). */
    glm::mat4 camera_view_matrix{};
    // The main texture.
    Texture_3_3 texture = Texture_3_3(0, 0); // we initialize empty texture as we first need to get the correct path in constructor

    // ----------------------------------------------------------------------------
    // Variables (Geometry)
    // ----------------------------------------------------------------------------
    CubeHotfix cube_hotfix = CubeHotfix();
    SphereHotfix sphere_hotfix = SphereHotfix();
    CylinderHotfix cylinder_hotfix = CylinderHotfix();

    // The triangles for the sphere.
    std::vector<Triangle_3_3> sphere2;

    // ----------------------------------------------------------------------------
    // Variables (GUI)
    // ----------------------------------------------------------------------------
    /** The flag determining if the light position should be indicated with a sphere. */
    int gui_algorithm = ALGO_PHONG;
    int gui_object = SPHERE;
    float specular_exponent = 8.f;
    int lights_count = 1;
    bool show_uv = false;
    bool show_wireframe = false;
    bool fix_singularity = true;
    inline static bool fix_seam = true;
    float ambient_red = 0.02f;
    float ambient_green = 0.1f;
    float ambient_blue = 0.02f;

    float diffuse_red = 0.2f;
    float diffuse_green = 0.7f;
    float diffuse_blue = 0.2f;

    float specular_red = 1.f;
    float specular_green = 1.f;
    float specular_blue = 1.f;

    // ----------------------------------------------------------------------------
    // Variables (Light)
    // ----------------------------------------------------------------------------
    // light positions
    glm::vec3 l1_pos = glm::vec3(5.0, 0.0, 0.0);
    glm::vec3 l2_pos = glm::vec3(0.0, 5.0, 0.0);
    glm::vec3 l3_pos = glm::vec3(0.0, 0.0, 5.0);
    // lights and their colors
    std::vector<std::pair<glm::vec3, glm::vec3>> lights = {std::pair(l1_pos, glm::vec3(Color::CYAN)),
                                                           std::pair(l2_pos, glm::vec3(Color::GREEN)),
                                                           std::pair(l3_pos, glm::vec3(Color::MAGENTA))};
    // ----------------------------------------------------------------------------
    // Constructors & Destructors
    // ----------------------------------------------------------------------------
  public:
    /** Constructs a new {@link Application} with a specified size. */
    Application(int initial_width, int initial_height, std::vector<std::string> arguments)
        : PB009Application(initial_width, initial_height, arguments) {

        camera.set_eye_position(glm::radians(0.f), glm::radians(0.f), 5);

        // Overrides the default shaders.
        textured_objects_program = ShaderProgram(framework_shaders_path / "object_330.vert", lecture_shaders_path / "textured_330.frag");

        // Loads the correct texture.
        texture = Texture_3_3(512, 512, false);
        texture.set_texture_2d_parameters(GL_CLAMP_TO_EDGE, GL_CLAMP_TO_EDGE, GL_LINEAR, GL_LINEAR);
        generate_checkboard(texture, 32);
        texture.update_opengl_data();

        // Computes the projection matrix.
        camera_projection_matrix = glm::perspective(camera_fovy, camera_aspect, camera_near, camera_far);

        glClearColor(.2f, .2f, .2f, 1.0);
    }

    /** The destructor that releases all resources. */
    virtual ~Application() {}

    // ----------------------------------------------------------------------------
    // Update
    // ----------------------------------------------------------------------------
    void update(float delta) override {
        // Updates the view camera.
        camera_view_matrix = camera.get_view_matrix();
    }

    // ----------------------------------------------------------------------------
    // Render
    // ----------------------------------------------------------------------------
    void render() override {
        activate_render_buffer(); // the safety call that clears the main frame buffer

        switch (gui_algorithm) {
        case SHOW_TEXTURE:
            render_texture();
            break;
        case PLANNAR_MAPPING:
        case CYLINDRICAL_MAPPING:
        case SPHERICAL_MAPPING:
            render_uv_map();
            break;
        case ALGO_PHONG:
            render_phong();
            break;
        }

        //-----------------------------------
        // Resets the OpenGL state.
        // ----------------------------------
        glBindTexture(GL_TEXTURE_2D, 0);
        glBindVertexArray(0);
        glUseProgram(0);
    }

    void render_phong() {
        glViewport(0, 0, width, height);

        for (int i = 0; i < sphere_indices_count - 2; i++) {

            auto a = glm::vec3(sphere_vertices[sphere_indices[i] * 14], sphere_vertices[sphere_indices[i] * 14 + 1],
                               sphere_vertices[sphere_indices[i] * 14 + 2]);
            auto b = glm::vec3(sphere_vertices[sphere_indices[i + 1] * 14], sphere_vertices[sphere_indices[i + 1] * 14 + 1],
                               sphere_vertices[sphere_indices[i + 1] * 14 + 2]);
            auto c = glm::vec3(sphere_vertices[sphere_indices[i + 2] * 14], sphere_vertices[sphere_indices[i + 2] * 14 + 1],
                               sphere_vertices[sphere_indices[i + 2] * 14 + 2]);

            auto a_normal = glm::vec3(sphere_vertices[sphere_indices[i] * 14 + 3], sphere_vertices[sphere_indices[i] * 14 + 4],
                                      sphere_vertices[sphere_indices[i] * 14 + 5]);
            auto b_normal = glm::vec3(sphere_vertices[sphere_indices[i + 1] * 14 + 3], sphere_vertices[sphere_indices[i + 1] * 14 + 4],
                                      sphere_vertices[sphere_indices[i + 1] * 14 + 5]);
            auto c_normal = glm::vec3(sphere_vertices[sphere_indices[i + 2] * 14 + 3], sphere_vertices[sphere_indices[i + 2] * 14 + 4],
                                      sphere_vertices[sphere_indices[i + 2] * 14 + 5]);

            glm::vec3 cam_pos = camera.get_eye_position();

            // vectors from point to the lights and the light colors
            auto l1_color = glm::vec3(Color::WHITE);
            auto l2_color = glm::vec3(Color::RED);
            auto l3_color = glm::vec3(Color::YELLOW);
            std::vector<std::pair<glm::vec3, glm::vec3>> lightsA = {std::pair(normalize(l1_pos - a), l1_color)};
            std::vector<std::pair<glm::vec3, glm::vec3>> lightsB = {std::pair(normalize(l1_pos - b), l1_color)};
            std::vector<std::pair<glm::vec3, glm::vec3>> lightsC = {std::pair(normalize(l1_pos - c), l1_color)};
            if (lights_count >= 2) {
                lightsA.emplace_back(std::pair(normalize(l2_pos - a), l2_color));
                lightsB.emplace_back(std::pair(normalize(l2_pos - b), l2_color));
                lightsC.emplace_back(std::pair(normalize(l2_pos - c), l2_color));
            }
            if (lights_count >= 3) {
                lightsA.emplace_back(std::pair(normalize(l3_pos - a), l3_color));
                lightsB.emplace_back(std::pair(normalize(l3_pos - b), l3_color));
                lightsC.emplace_back(std::pair(normalize(l3_pos - c), l3_color));
            }

            auto ka = glm::vec3(ambient_red, ambient_green, ambient_blue);
            auto kd = glm::vec3(diffuse_red, diffuse_green, diffuse_blue);
            auto ks = glm::vec3(specular_red, specular_green, specular_blue);
            Color a_c = phong_lighting_model(ka, kd, ks, specular_exponent, a_normal, normalize(cam_pos - a), lightsA);
            Color b_c = phong_lighting_model(ka, kd, ks, specular_exponent, b_normal, normalize(cam_pos - b), lightsB);
            Color c_c = phong_lighting_model(ka, kd, ks, specular_exponent, c_normal, normalize(cam_pos - c), lightsC);

            // Avoids recreating the triangles if not necessary.
            if (sphere2.size() <= i) {
                sphere2.push_back(Triangle_3_3(a, b, c));
            }
            Triangle_3_3& t = sphere2[i];
            t.update_color(a_c, b_c, c_c);

            glUniform1i(default_unlit_program.get_uniform_location("use_vertex_color"), true);
            t.draw(default_unlit_program, Color::WHITE, camera_projection_matrix, camera_view_matrix, true);
        }
    }

    void render_uv_map() const {
        glViewport(0, 0, width, height);
        glEnable(GL_DEPTH_TEST);

        int elements_per_vertex = 14;
        int vertex_cout = 0;
        const float* vertices = nullptr;
        const GeometryHotfix* object = nullptr;
        bool start = false, end = false;
        switch (gui_object){
        case CUBE:
            vertex_cout = cube_vertices_count;
            vertices = cube_vertices;
            object = &cube_hotfix;
            break;
        case SPHERE:    
            vertex_cout = sphere_vertices_count;
            vertices = sphere_vertices;
            object = &sphere_hotfix;
            break;
        case CYLINDER:
            vertex_cout = cylinder_vertices_count;
            vertices = cylinder_vertices;
            object = &cylinder_hotfix;
            break;
        }

        for (int i = 0; i < vertex_cout; i++) {
            glm::vec3 vertex = glm::vec3(vertices[(i * elements_per_vertex + 0)], vertices[(i * elements_per_vertex + 1)],
                                         vertices[(i * elements_per_vertex + 2)]);

            switch (gui_object) {
            case CUBE:
                break;
            case SPHERE:
                end = i % 49 == 0 && i != 0;
                start = i % 49 == 48;
                break;
            case CYLINDER:
                end = i % 25 == 0 && i != 0;
                start = i % 25 == 24;
                // scaling radius to 1
                vertex *= glm::vec3(2.0,1.0,2.0);
                break;
            }

            glm::vec2 uv;
            switch (gui_algorithm) {
            case PLANNAR_MAPPING:
                uv = planar_mapping(vertex);
                break;
            case CYLINDRICAL_MAPPING:
                // Rotates the objects such that the seam is in the correct position.
                vertex = glm::vec3(vertex.z, vertex.y, -vertex.x); 

                uv = cylindrical_mapping(vertex, start, end);
                // do not modify the uv coordinates of the singularity points
                if (vertex.x == 0 && vertex.z == 0 && fix_singularity) {
                    uv = glm::vec2(1.0-vertices[(i * elements_per_vertex + 6)], vertices[(i * elements_per_vertex + 7)]);
                }
                break;
            case SPHERICAL_MAPPING:
                // Rotates the objects such that the seam is in the correct position.
                vertex = glm::vec3(vertex.z, vertex.y, -vertex.x); 
                
                uv = spherical_mapping(vertex, start, end);
                // do not modify the uv coordinates of the singularity points
                if (vertex.x == 0 && vertex.z == 0 && fix_singularity) {
                    uv = glm::vec2(1.0-vertices[(i * elements_per_vertex + 6)], 1.0-vertices[(i * elements_per_vertex + 7)]);
                }
                break;
            }
            object->update_texture_coordinates(i, uv);
        }

        textured_objects_program.use();

        // Binds the texture.
        texture.bind(0);
        // We cannot use the uniform method in the program itself as it is using OpenGL 4.5+.
        glUniform1i(textured_objects_program.get_uniform_location("texture_to_depict"), 0);
        glUniform1i(textured_objects_program.get_uniform_location("show_uv"), show_uv);
        glUniformMatrix4fv(textured_objects_program.get_uniform_location("projection"), 1, GL_FALSE,
                           glm::value_ptr(camera_projection_matrix));
        glUniformMatrix4fv(textured_objects_program.get_uniform_location("view"), 1, GL_FALSE, glm::value_ptr(camera_view_matrix));
        

        if(show_wireframe){
            glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        }

        switch (gui_object){
        case CUBE:
            glUniformMatrix4fv(textured_objects_program.get_uniform_location("model"), 1, GL_FALSE, glm::value_ptr(glm::mat4(1)));
            cube_hotfix.draw();
            break;
        case SPHERE:    
            glUniformMatrix4fv(textured_objects_program.get_uniform_location("model"), 1, GL_FALSE, glm::value_ptr(glm::mat4(1)));
            sphere_hotfix.draw();
            break;
        case CYLINDER:
            // scaling radius to 1
            glm::mat4 model = glm::scale(glm::mat4(1), glm::vec3(2.0,1.0,2.0));
            glUniformMatrix4fv(textured_objects_program.get_uniform_location("model"), 1, GL_FALSE, glm::value_ptr(model));
            cylinder_hotfix.draw();
            break;
        }
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }

    void render_texture() {
        // for now we enforce the texture without any changes, meaning that if the window is smaller,
        // only part of it will be visible, if the window is bigger the black background appears
        glViewport(0, 0, texture.get_width(), texture.get_height());

        generate_checkboard(texture, 32);
        texture.update_opengl_data();

        display_texture(texture, false);
    }

    // ----------------------------------------------------------------------------
    // GUI
    // ----------------------------------------------------------------------------
    void render_ui() override {
        const float unit = ImGui::GetFontSize();

        // Show simple menu.
        ImGui::Begin("Lecture 5", nullptr);
        ImGui::SetWindowSize(ImVec2(16 * unit, 33 * unit));
        ImGui::Text("-- Algorithm -- ");
        ImGui::RadioButton("Phong", &gui_algorithm, ALGO_PHONG);
        ImGui::RadioButton("Show Texture", &gui_algorithm, SHOW_TEXTURE);
        ImGui::RadioButton("Planar Mapping", &gui_algorithm, PLANNAR_MAPPING);
        ImGui::RadioButton("Cylindrical Mapping", &gui_algorithm, CYLINDRICAL_MAPPING);
        ImGui::RadioButton("Spherical Mapping", &gui_algorithm, SPHERICAL_MAPPING);
        ImGui::Text("-- Mapping -- ");
        ImGui::Checkbox("Show UV", &show_uv);
        const char* object_labels[3] = {"Cube", "Cylinder", "Sphere"};
        ImGui::Combo("Object", &gui_object, object_labels, IM_ARRAYSIZE(object_labels));
        ImGui::Checkbox("Wireframe", &show_wireframe);
        ImGui::Checkbox("Fix Singularity", &fix_singularity);
        ImGui::Checkbox("Fix Seam", &fix_seam);
        ImGui::Text("\n-- Lighting Settings -- ");
        ImGui::SliderInt("Lights N", &lights_count, 1, 3);
        ImGui::Text("\n-- Material Settings -- ");
        ImGui::SliderFloat("Shininess", &specular_exponent, 0.1f, 128);
        ImGui::Text("Ambient Color");
        ImGui::SliderFloat("A Red", &ambient_red, 0.f, 1.f);
        ImGui::SliderFloat("A Green", &ambient_green, 0.f, 1.f);
        ImGui::SliderFloat("A Blue", &ambient_blue, 0.f, 1.f);
        ImGui::Text("Diffuse Color");
        ImGui::SliderFloat("D Red", &diffuse_red, 0.f, 1.f);
        ImGui::SliderFloat("D Green", &diffuse_green, 0.f, 1.f);
        ImGui::SliderFloat("D Blue", &diffuse_blue, 0.f, 1.f);
        ImGui::Text("Specular Color");
        ImGui::SliderFloat("S Red", &specular_red, 0.f, 1.f);
        ImGui::SliderFloat("S Green", &specular_green, 0.f, 1.f);
        ImGui::SliderFloat("S Blue", &specular_blue, 0.f, 1.f);
        ImGui::End();
    }

    // ----------------------------------------------------------------------------
    // Assignment
    // ----------------------------------------------------------------------------
    /** For more information, see the application.cpp file. */
    static Color phong_lighting_model(glm::vec3 ka, glm::vec3 kd, glm::vec3 ks, float h, glm::vec3 N, glm::vec3 V,
                                      std::vector<std::pair<glm::vec3, glm::vec3>> lights);

    /** For more information, see the application.cpp file. */
    static void generate_checkboard(Texture_3_3& texture_fill, int pattern_size);

    /** For more information, see the application.cpp file. */
    static glm::vec2 planar_mapping(glm::vec3 vertex);

    /** For more information, see the application.cpp file. */
    static glm::vec2 cylindrical_mapping(glm::vec3 vertex, bool start, bool end);

    /** For more information, see the application.cpp file. */
    static glm::vec2 spherical_mapping(glm::vec3 vertex, bool start, bool end);
};
