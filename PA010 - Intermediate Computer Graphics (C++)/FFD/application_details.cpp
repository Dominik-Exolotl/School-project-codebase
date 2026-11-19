// ################################################################################
// Common Framework for Computer Graphics Courses at FI MUNI.
//
// Copyright (c) Visitlab (https://visitlab.fi.muni.cz)
// All rights reserved.
// ################################################################################

#include "application.hpp"

Application::Application(int initial_width, int initial_height, std::vector<std::string> arguments)
    : OpenGLApplication(initial_width, initial_height, arguments), current_mesh_name("T-Shape"), current_distance(0.1f),
      current_points_per_axis(2), shader(lecture_shaders_path / "main.vert", lecture_shaders_path / "main.frag"), wireframe(false),
      scissor(false), is_gui_active(false) {

    control_points.name = current_mesh_name;
    control_points.distance = current_distance;
    control_points.points_per_axis = current_points_per_axis;
    control_points.deformed_positions.setSize(current_points_per_axis);
    control_points.deformed_positions.clear();

    Application::create_original_meshes(original_meshes, deformable_meshes);
    Application::create_control_points(original_meshes, control_points);
    selected_point = nullptr;
    for (auto& name_and_shape : deformable_meshes) {
        name_and_shape.second->geometry = Application::createGeometryFromMesh(*name_and_shape.second->mesh);
    }

    // offscreen Framebuffer
    glGenFramebuffers(1, &offscreenFBO);
    glBindFramebuffer(GL_FRAMEBUFFER, offscreenFBO);
    glGenTextures(1, &offscreenTexture);
    glBindTexture(GL_TEXTURE_2D, offscreenTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
    glGenTextures(1, &offscreenDepth);
    glBindTexture(GL_TEXTURE_2D, offscreenDepth);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, width, height, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, offscreenTexture, 0);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, offscreenDepth, 0);
    GLenum drawBuffers[1] = {GL_COLOR_ATTACHMENT0};
    glDrawBuffers(1, drawBuffers);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Application::update(float delta) {

    if (control_points.distance != current_distance || control_points.name != current_mesh_name ||
        control_points.points_per_axis != current_points_per_axis) {

        if (control_points.name != current_mesh_name) {
            std::cout << "Mesh changed\n";
        }

        control_points.distance = current_distance;
        control_points.name = current_mesh_name;
        control_points.points_per_axis = current_points_per_axis;
        Application::create_control_points(original_meshes, control_points);
    };

    free_form_deformation(control_points, original_meshes[current_mesh_name]->mesh->vertices, deformable_meshes[current_mesh_name]->mesh->vertices);
    deformable_meshes[current_mesh_name]->geometry = createGeometryFromMesh(*deformable_meshes[current_mesh_name]->mesh);
}

void Application::draw_mesh() {
    Line_3_3 l;
    glUniform4f(shader.get_uniform_location("input_color"), 0.0f, 1.0f, 0.0f, 1.0f);

    int size = control_points.deformed_positions.getSize();
    for (int x = 0; x < size; ++x) {
        for (int y = 0; y < size; ++y) {
            for (int z = 0; z < size; ++z) {
                glUniform4f(shader.get_uniform_location("input_color"), 0.0f, 1.0f, 0.0f, 1.0f);
                if (x < size - 1) {
                    l.update(control_points.deformed_positions.at(x, y, z), control_points.deformed_positions.at(x + 1, y, z));
                    l.draw(shader, Color::WHITE, projection_matrix, view_matrix, true);
                }
                if (y < size - 1) {
                    l.update(control_points.deformed_positions.at(x, y, z), control_points.deformed_positions.at(x, y + 1, z));
                    l.draw(shader, Color::WHITE, projection_matrix, view_matrix, true);
                }
                if (z < size - 1) {
                    l.update(control_points.deformed_positions.at(x, y, z), control_points.deformed_positions.at(x, y, z + 1));
                    l.draw(shader, Color::WHITE, projection_matrix, view_matrix, true);
                }
            }
        }
    }
    draw_mesh_cubes(false);
}

void Application::draw_mesh_cubes(bool rainbow) {
    Cube cube{};
    int size = control_points.deformed_positions.getSize();
    float r = 0;
    float g = 0;
    float b = 0;
    for (int x = 0; x < size; ++x) {
        r = (float)x / size;
        for (int y = 0; y < size; ++y) {
            g = (float)y / size;
            for (int z = 0; z < size; ++z) {
                b = (float)z / size;
                glm::vec3 p = control_points.deformed_positions.at(x, y, z);
                glm::vec3 xx = glm::vec3(0.10f, 0, 0);
                glm::vec3 yy = glm::vec3(0, 0.10f, 0);
                glm::vec3 zz = glm::vec3(0, 0, 0.10f);
                // set uniform color for each cube incrementally
                if (rainbow) {
                    glUniform4f(shader.get_uniform_location("input_color"), r, g, b, 0);
                } else {
                    glUniform4f(shader.get_uniform_location("input_color"), 1, 0, 0, 1);
                }

                cube.update(p - xx + yy - zz, p + xx + yy - zz, p - xx - yy - zz, p + xx - yy - zz, p - xx + yy + zz, p + xx + yy + zz,
                            p - xx - yy + zz, p + xx - yy + zz);
                cube.draw();
            }
        }
    }
}

void Application::render() {

    if (!shader.is_valid()) {
        return;
    }

    glViewport(0, 0, width, height);

    glEnable(GL_DEPTH_TEST);
    shader.use();

    projection_matrix = glm::perspective(glm::radians(45.0f), static_cast<float>(width) / static_cast<float>(height), 0.1f, 100.0f);
    view_matrix = lookAt(camera.get_eye_position(), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    glm::mat4 model_matrix = glm::mat4(1.0f);

    activate_render_buffer(); // doesn't set viewport? :)

    (shader.get_uniform_location("projection"), 1, GL_FALSE, value_ptr(projection_matrix));
    glUniformMatrix4fv(shader.get_uniform_location("view"), 1, GL_FALSE, value_ptr(view_matrix));
    glUniformMatrix4fv(shader.get_uniform_location("model"), 1, GL_FALSE, value_ptr(model_matrix));
    glUniform1f(shader.get_uniform_location("zshift"), 0.0f);

    Geometry_3_3 const& geometry = *deformable_meshes[current_mesh_name]->geometry;

    glClearColor(0.25f, 0.25f, 0.25f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glDisable(GL_CULL_FACE);
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glUniform4f(shader.get_uniform_location("input_color"), 0.8f, 0.8f, 0.8f, 1.0f);
    geometry.draw();

    if (!wireframe) {
        glUniform1f(shader.get_uniform_location("zshift"), 0.001f);
        glDisable(GL_CULL_FACE);
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        glUniform4f(shader.get_uniform_location("input_color"), 0.5f, 0.5f, 0.5f, 1.0f);
        geometry.draw();
    }

    glEnable(GL_CULL_FACE);
    glCullFace(GL_FRONT);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    draw_mesh();
    glDisable(GL_CULL_FACE);

    // offscreen rendering
    glBindFramebuffer(GL_FRAMEBUFFER, offscreenFBO);
    glClearColor(0.25f, 0.25f, 0.25f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);

    if (scissor) {
        glScissor((GLint)mouse_pos.x, (GLint)(height - mouse_pos.y), 1, 1);
        glEnable(GL_SCISSOR_TEST);
    }

    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glUniform4f(shader.get_uniform_location("input_color"), 0.8f, 0.8f, 0.8f, 1.0f);
    geometry.draw();

    if (!wireframe) {
        glUniform1f(shader.get_uniform_location("zshift"), 0.001f);
        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        glUniform4f(shader.get_uniform_location("input_color"), 0.5f, 0.5f, 0.5f, 1.0f);
        geometry.draw();
    }

    glEnable(GL_CULL_FACE);
    glCullFace(GL_FRONT);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    draw_mesh_cubes(true);
    glDisable(GL_CULL_FACE);

    glDisable(GL_SCISSOR_TEST);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    // offscreen rendering end
}

void Application::render_ui() {
    ImGui::Begin("Free Form Deformation", nullptr);
    ImGui::SetWindowFontScale(this->gui_scale);

    static bool size_set = false;
    if (!size_set) {
        const float unit = ImGui::GetFontSize();
        ImGui::SetWindowSize(ImVec2(13 * unit, 16 * unit));
        ImGui::SetWindowPos(ImVec2(2 * unit, 2 * unit));
        size_set = true;
    }

    if (ImGui::BeginCombo("Mesh", current_mesh_name.c_str())) {
        for (auto const& name_and_level : original_meshes) {
            bool const is_selected = name_and_level.first == current_mesh_name;
            if (ImGui::Selectable(name_and_level.first.c_str(), is_selected)) {
                current_mesh_name = name_and_level.first;
            }
            if (is_selected) {
                ImGui::SetItemDefaultFocus();
            }
        }
        ImGui::EndCombo();
    }
    ImGui::Text("Mesh Distance:");
    ImGui::SliderFloat("##distance slider", &current_distance, 0.1f, 3.0f);

    ImGui::Text("Vertices per axis:");
    ImGui::SliderInt("##vertex count slider", &current_points_per_axis, 2, 6);

    ImGui::Checkbox("Wireframe", &wireframe);

    is_gui_active = ImGui::IsWindowHovered();

    ImGui::End();
}
