// ###############################################################################
// Common Framework for Computer Graphics Courses at FI MUNI.
//
// Copyright (c) Visitlab (https://visitlab.fi.muni.cz)
// All rights reserved.
// ################################################################################

#include "application.hpp"
#include "data.hpp"

// ----------------------------------------------------------------------------
// Constructors & Destructors
// ----------------------------------------------------------------------------

Application::Application(int initial_width, int initial_height, std::vector<std::string> arguments) : PV112Application(initial_width, initial_height, arguments) {

    glCreateVertexArrays(1, &vao_diamond);
    glCreateVertexArrays(1, &vao_triangle);
    glCreateVertexArrays(1, &vao_square);
    glCreateVertexArrays(1, &vao_triangle_2);
    

    // Task 3.3: Create Vertex Buffer Objects (VBO). Copy vertex data found in data.hpp to VBOs.
    // Task 3.4-3.6: Create Vertex Array Objects (VAO) fetching data from VBOs.

    GLuint vbo_diamond_positions;
    GLuint vbo_diamond_colors;
    GLuint vbo_square;
    GLuint vbo_triangle;
    GLuint vbo_triangle_2;

    glCreateBuffers(1, &vbo_diamond_positions);
    glNamedBufferStorage(vbo_diamond_positions, 36 * sizeof(float), diamond_positions, GL_DYNAMIC_STORAGE_BIT);
    const int BINDING_INDEX = 0;
    glVertexArrayVertexBuffer(vao_diamond, BINDING_INDEX, vbo_diamond_positions, 0, 3 * sizeof(float));

    glCreateBuffers(1, &vbo_diamond_colors);
    glNamedBufferStorage(vbo_diamond_colors, 36 * sizeof(float), diamond_colors, GL_DYNAMIC_STORAGE_BIT);
    const int COLOR_BIND_INDEX = 1;
    glVertexArrayVertexBuffer(vao_diamond, COLOR_BIND_INDEX, vbo_diamond_colors, 0, 3 * sizeof(float));


    glCreateBuffers(1, &vbo_square);
    glNamedBufferStorage(vbo_square, 36 * sizeof(float), square_data, GL_DYNAMIC_STORAGE_BIT);
    glVertexArrayVertexBuffer(vao_square, BINDING_INDEX, vbo_square, 0, 3 * sizeof(float));
    glVertexArrayVertexBuffer(vao_square, COLOR_BIND_INDEX, vbo_square, 18  * sizeof(float), 3 * sizeof(float));

    glCreateBuffers(1, &vbo_triangle_2);
    glNamedBufferStorage(vbo_triangle_2, 3 * sizeof(Vertex), triangle_vertices, GL_DYNAMIC_STORAGE_BIT);
    glVertexArrayVertexBuffer(vao_triangle_2, BINDING_INDEX, vbo_triangle_2, 0, sizeof(Vertex));
    
    // definice atributu, ktery rozumi aktualnimu datovemu bloku a sparuje ho se shaderem
    const int ATTRIBUTE_LOCATION = 5;
    glEnableVertexArrayAttrib(vao_diamond, ATTRIBUTE_LOCATION);
    glVertexArrayAttribFormat(vao_diamond, ATTRIBUTE_LOCATION, 3, GL_FLOAT, GL_FALSE, 0);
    glVertexArrayAttribBinding(vao_diamond, ATTRIBUTE_LOCATION, BINDING_INDEX);

    const int COLOR_LOCATION = 6;
    glEnableVertexArrayAttrib(vao_diamond, COLOR_LOCATION);
    glVertexArrayAttribFormat(vao_diamond, COLOR_LOCATION, 3, GL_FLOAT, GL_FALSE, 0);
    glVertexArrayAttribBinding(vao_diamond, COLOR_LOCATION, COLOR_BIND_INDEX);


    glEnableVertexArrayAttrib(vao_square, ATTRIBUTE_LOCATION);
    glVertexArrayAttribFormat(vao_square, ATTRIBUTE_LOCATION, 3, GL_FLOAT, GL_FALSE, 0);
    glVertexArrayAttribBinding(vao_square, ATTRIBUTE_LOCATION, BINDING_INDEX);

    glEnableVertexArrayAttrib(vao_square, COLOR_LOCATION);
    glVertexArrayAttribFormat(vao_square, COLOR_LOCATION, 3, GL_FLOAT, GL_FALSE, 18 * sizeof(float));
    glVertexArrayAttribBinding(vao_square, COLOR_LOCATION, COLOR_BIND_INDEX);


    // glEnableVertexArrayAttrib(vao_square, ATTRIBUTE_LOCATION);
    // glVertexArrayAttribFormat(vao_square, ATTRIBUTE_LOCATION, , GL_FLOAT, GL_FALSE, 0);
    // glVertexArrayAttribBinding(vao_square, ATTRIBUTE_LOCATION, BINDING_INDEX);

    glEnableVertexArrayAttrib(vao_square, COLOR_LOCATION);
    glVertexArrayAttribFormat(vao_square, COLOR_LOCATION, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float));
    glVertexArrayAttribBinding(vao_square, COLOR_LOCATION, COLOR_BIND_INDEX);

    compile_shaders();
}

Application::~Application() {
    glDeleteVertexArrays(1, &vao_diamond);
    glDeleteVertexArrays(1, &vao_square);

    // Task 3.3: Delete the Vertex Buffer Objects (VBOs).
    // Task 3.4-3.6: Delete Vertex Array Objects (VAOs).

    Application::delete_shaders();
}

// ----------------------------------------------------------------------------
// Methods
// ----------------------------------------------------------------------------

void Application::delete_shaders() {
    glDeleteProgram(program_triangle);
    glDeleteProgram(program_vao);
}

void Application::compile_shaders() {
    delete_shaders();

    program_triangle = create_program(lecture_shaders_path / "main.vert", lecture_shaders_path / "main.frag");
    program_vao = create_program(lecture_shaders_path / "main_vao.vert", lecture_shaders_path / "main_vao.frag");

    std::cout << "Shaders are reloaded." << std::endl;
}

void Application::update(float delta) {}

void Application::render() {
    glViewport(0, 0, width, height);
    glClear(GL_COLOR_BUFFER_BIT);

    switch (ui_chosen_program) {
    case 0: {
        // Good ol' triangle.
        glUseProgram(program_triangle);
        glBindVertexArray(vao_triangle);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        break;
    }
    case 1: {
        // Task 3.1: Draw a square.
        glUseProgram(program_triangle);
        glBindVertexArray(vao_triangle);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        // glDrawArrays(GL_TRIANGLES, 1, 3);


        break;
    }
    case 2: {
        // Task 3.2: Draw a square using GL_TRIANGLE_STRIP.
        glUseProgram(program_triangle);
        glBindVertexArray(vao_triangle);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
        
        break;
    }
    case 3: {
        // Task 3.4-3.6: Draw all objects.
        glUseProgram(program_vao);
        glBindVertexArray(vao_diamond);
        glDrawArrays(GL_TRIANGLES, 0, 12);
        glBindVertexArray(vao_square);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 6);


        break;
    }
    }
}

void Application::render_ui() {
    const float unit = ImGui::GetFontSize();

    ImGui::Begin("Configuration", nullptr, ImGuiWindowFlags_NoDecoration);
    ImGui::SetWindowSize(ImVec2(15 * unit, 20 * unit));
    ImGui::SetWindowPos(ImVec2(2 * unit, 2 * unit));
    ImGui::RadioButton("Triangle", &ui_chosen_program, 0);
    ImGui::RadioButton("Square", &ui_chosen_program, 1);
    ImGui::RadioButton("Square (triangle strip)", &ui_chosen_program, 2);
    ImGui::RadioButton("VAO-based objects", &ui_chosen_program, 3);
    ImGui::End();
}

// ----------------------------------------------------------------------------
// Input Events
// ----------------------------------------------------------------------------

void Application::on_resize(int width, int height) {
    // Calls the default implementation to set the class variables.
    PV112Application::on_resize(width, height);
}

void Application::on_mouse_move(double x, double y) {}

void Application::on_mouse_button(int button, int action, int mods) {}

void Application::on_key_pressed(int key, int scancode, int action, int mods) {
    // Calls default implementation that invokes compile_shaders when 'R key is hit.
    PV112Application::on_key_pressed(key, scancode, action, mods);
}
