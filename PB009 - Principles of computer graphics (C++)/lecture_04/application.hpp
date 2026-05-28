// ################################################################################
// Common Framework for Computer Graphics Courses at FI MUNI.
//
// Copyright (c) Visitlab (https://visitlab.fi.muni.cz)
// All rights reserved.
// ################################################################################

#pragma once

#define GLFW_INCLUDE_NONE // This prevents the GLFW header from including the OpenGL header.
// #define DEVELOP

#include "GLFW/glfw3.h"
#include "camera.h"
#include "color.hpp"
#include "csv_loader.hpp"
#include "cube_wireframe.hpp"
#include "frustum.hpp"
#include "glad/glad.h"
#include "glm/vec2.hpp"
#include "imgui.h"
#include "line_3_3.hpp"
#include "pb009_application.h"
#include "program.hpp"
#include "rectangle_3_3.hpp"
#include "triangle_3_3.hpp"

/** Enumeration for the algorithm type. */
enum ALGORITHM { ALGO_FRUSTUM, ALGO_BACK_FACE };

/** Enumeration for the camera controls. */
enum CameraControls { CAMERA_FRUSTUM, CAMERA_VIEW };

// TODO: This should be moved to the framework at the end of the semester and used for other lectures.
struct TestCase {
    /** The name of the test case. */
    std::string name;
    bool show_normals = true;      // Flag to indicate whether to show normals
    bool show_bounding_box = true; // Flag to indicate whether to show bounding box
    bool show_frustum = true;      // Flag to indicate whether to show frustum
    TestCase() : TestCase("Undefined"){};
    TestCase(std::string name) : name(name) {}
};

/** This is the base class for all test cases for this lecture. */
struct SingleTriangleTestCase : public TestCase {
    std::vector<glm::vec3> triangle; // Vector to store the triangle vertices
    // Constructor that initializes the triangle vertices and the name of the test case
    SingleTriangleTestCase(std::vector<float> params, const std::string& name) : TestCase(name) {
        for (auto i = 0; i < 9; i += 3) {
            triangle.push_back(glm::vec3(params[i], params[i + 1], params[i + 2]));
        }
    }
};

/** This is a test case for normal calculation. */
struct NormalTestCase : public SingleTriangleTestCase {
    glm::vec3 expected_result; // The expected result of the normal calculation

    // Constructor that initializes the triangle vertices, the name of the test case, and the expected result
    NormalTestCase(std::vector<float> params, const std::string& name)
        : SingleTriangleTestCase(params, name), expected_result(glm::vec3(params[9], params[10], params[11])) {
        show_frustum = false;
        show_bounding_box = false;
    }

    // Overloaded output operator for printing the test case details
    friend std::ostream& operator<<(std::ostream& lhs, const NormalTestCase& rhs) {
        lhs << "Triangle = ";
        lhs << "[" << rhs.triangle[0].x << "," << rhs.triangle[0].y << "," << rhs.triangle[0].z << "]";
        lhs << "[" << rhs.triangle[1].x << "," << rhs.triangle[1].y << "," << rhs.triangle[1].z << "]";
        lhs << "[" << rhs.triangle[2].x << "," << rhs.triangle[2].y << "," << rhs.triangle[2].z << "]" << std::endl;
        lhs << "Expected Result = [" << rhs.expected_result.x << "," << rhs.expected_result.y << "," << rhs.expected_result.z << "]";
        return lhs;
    }
};

/** This is a test case for bounding box calculation. */
struct BoundingBoxTestCase : public SingleTriangleTestCase {
    std::pair<glm::vec3, glm::vec3> expected_result; // The expected result of the bounding box calculation

    // Constructor that initializes the triangle vertices, the name of the test case, and the expected result
    BoundingBoxTestCase(std::vector<float> params, const std::string& name)
        : SingleTriangleTestCase(params, name),
          expected_result(glm::vec3(params[9], params[10], params[11]), glm::vec3(params[12], params[13], params[14])) {
        show_normals = false;
        show_frustum = false;
    }

    // Overloaded output operator for printing the test case details
    friend std::ostream& operator<<(std::ostream& lhs, const BoundingBoxTestCase& rhs) {
        lhs << "Triangle = ";
        lhs << "[" << rhs.triangle[0].x << "," << rhs.triangle[0].y << "," << rhs.triangle[0].z << "]";
        lhs << "[" << rhs.triangle[1].x << "," << rhs.triangle[1].y << "," << rhs.triangle[1].z << "]";
        lhs << "[" << rhs.triangle[2].x << "," << rhs.triangle[2].y << "," << rhs.triangle[2].z << "]" << std::endl;
        lhs << "Expected Result = ";
        lhs << "[" << rhs.expected_result.first.x << "," << rhs.expected_result.first.y << "," << rhs.expected_result.first.z << "]";
        lhs << "[" << rhs.expected_result.second.x << "," << rhs.expected_result.second.y << "," << rhs.expected_result.second.z << "]";
        return lhs;
    }
};

/** The back face culling test case. */
struct BackFaceTestCase : public SingleTriangleTestCase {
    bool expected_result;
    glm::mat4 view_matrix;
    glm::mat4 projection_matrix;

    BackFaceTestCase(std::vector<float> params, const std::string& name)
        : SingleTriangleTestCase(params, name), expected_result(static_cast<bool>(params[41])) {
        show_bounding_box = false;
        std::vector<glm::vec4> view_matrix_vectors;
        for (auto i = 9; i < 25; i += 4) {
            view_matrix_vectors.push_back(glm::vec4(params[i], params[i + 1], params[i + 2], params[i + 3]));
        }
        view_matrix = glm::mat4(view_matrix_vectors[0], view_matrix_vectors[1], view_matrix_vectors[2], view_matrix_vectors[3]);

        std::vector<glm::vec4> projection_matrix_vectors;
        for (auto i = 25; i < 41; i += 4)
            projection_matrix_vectors.push_back(glm::vec4(params[i], params[i + 1], params[i + 2], params[i + 3]));

        projection_matrix = glm::mat4(projection_matrix_vectors[0], projection_matrix_vectors[1], projection_matrix_vectors[2],
                                      projection_matrix_vectors[3]);
    }

    friend std::ostream& operator<<(std::ostream& lhs, const BackFaceTestCase& rhs) {
        lhs << "Triangle = ";
        lhs << "[" << rhs.triangle[0].x << "," << rhs.triangle[0].y << "," << rhs.triangle[0].z << "]";
        lhs << "[" << rhs.triangle[1].x << "," << rhs.triangle[1].y << "," << rhs.triangle[1].z << "]";
        lhs << "[" << rhs.triangle[2].x << "," << rhs.triangle[2].y << "," << rhs.triangle[2].z << "]" << std::endl;
        lhs << "View Matrix = " << std::endl;
        lhs << "[" << rhs.view_matrix[0][0] << "," << rhs.view_matrix[1][0] << "," << rhs.view_matrix[2][0] << "," << rhs.view_matrix[3][0]
            << "]" << std::endl;
        lhs << "[" << rhs.view_matrix[0][1] << "," << rhs.view_matrix[1][1] << "," << rhs.view_matrix[2][1] << "," << rhs.view_matrix[3][1]
            << "]" << std::endl;
        lhs << "[" << rhs.view_matrix[0][2] << "," << rhs.view_matrix[1][2] << "," << rhs.view_matrix[2][2] << "," << rhs.view_matrix[3][2]
            << "]" << std::endl;
        lhs << "[" << rhs.view_matrix[0][3] << "," << rhs.view_matrix[1][3] << "," << rhs.view_matrix[2][3] << "," << rhs.view_matrix[3][3]
            << "]" << std::endl;
        lhs << "Projection Matrix = " << std::endl;
        lhs << "[" << rhs.projection_matrix[0][0] << "," << rhs.projection_matrix[1][0] << "," << rhs.projection_matrix[2][0] << ","
            << rhs.projection_matrix[3][0] << "]" << std::endl;
        lhs << "[" << rhs.projection_matrix[0][1] << "," << rhs.projection_matrix[1][1] << "," << rhs.projection_matrix[2][1] << ","
            << rhs.projection_matrix[3][1] << "]" << std::endl;
        lhs << "[" << rhs.projection_matrix[0][2] << "," << rhs.projection_matrix[1][2] << "," << rhs.projection_matrix[2][2] << ","
            << rhs.projection_matrix[3][2] << "]" << std::endl;
        lhs << "[" << rhs.projection_matrix[0][3] << "," << rhs.projection_matrix[1][3] << "," << rhs.projection_matrix[2][3] << ","
            << rhs.projection_matrix[3][3] << "]" << std::endl;
        lhs << "Expected Result = " << (rhs.expected_result ? "TRUE" : "FALSE");
        return lhs;
    }
};

/** The frustum culling test case. */
struct FrustumTestCase : public TestCase {
    bool expected_result;
    glm::mat4 model_matrix;
    glm::mat4 view_matrix;
    glm::mat4 projection_matrix;

    FrustumTestCase(std::vector<float> params, const std::string& name) : TestCase(name), expected_result(static_cast<bool>(params[38])) {
        std::vector<glm::vec4> view_matrix_vectors;
        show_normals = false;

        glm::vec3 translate = glm::vec3(params[0], params[1], params[2]);
        glm::vec3 scale = glm::vec3(params[3], params[4], params[5]);

        model_matrix = glm::translate(glm::mat4(1.0), translate) * glm::scale(glm::mat4(1.0), scale);

        for (auto i = 6; i < 22; i += 4) {
            view_matrix_vectors.emplace_back(params[i], params[i + 1], params[i + 2], params[i + 3]);
        }
        view_matrix = glm::mat4(view_matrix_vectors[0], view_matrix_vectors[1], view_matrix_vectors[2], view_matrix_vectors[3]);

        std::vector<glm::vec4> projection_matrix_vectors;
        for (auto i = 22; i < 38; i += 4)
            projection_matrix_vectors.emplace_back(params[i], params[i + 1], params[i + 2], params[i + 3]);

        projection_matrix = glm::mat4(projection_matrix_vectors[0], projection_matrix_vectors[1], projection_matrix_vectors[2],
                                      projection_matrix_vectors[3]);
    }

    friend std::ostream& operator<<(std::ostream& lhs, const FrustumTestCase& rhs) { return lhs; }
};

struct TestCasesLoader {
    static const int normal_test_count = 8;
    std::vector<NormalTestCase> normal_test_cases;
    static const int bounding_box_test_count = 8;
    std::vector<BoundingBoxTestCase> bounding_box_test_cases;
    static const int backface_test_count = 32;
    std::vector<BackFaceTestCase> backface_test_cases;
    static const int frustum_test_count = 16;
    std::vector<FrustumTestCase> frustum_test_cases;

    TestCasesLoader() = default;
    TestCasesLoader(std::filesystem::path lecture_folder_path) {
        // Loads the normal tests from CSVs.
        for (int i = 0; i < normal_test_count; i++) {
            std::vector<float> params = CSVLoader::read_csv_row(lecture_folder_path / "normal.csv", i);
            normal_test_cases.emplace_back(params, "Normals #" + std::to_string(i));
        }

        // Loads the bounding box tests from CSVs.
        for (int i = 0; i < bounding_box_test_count; i++) {
            std::vector<float> params = CSVLoader::read_csv_row(lecture_folder_path / "bounding_box.csv", i);
            bounding_box_test_cases.emplace_back(params, "Bounding Box #" + std::to_string(i));
        }

        // Loads the back face culling tests from CSVs.
        for (int i = 0; i < backface_test_count; i++) {
            std::vector<float> params = CSVLoader::read_csv_row(lecture_folder_path / "back_face_culling.csv", i);
            backface_test_cases.emplace_back(params, "Backface Culling #" + std::to_string(i));
        }

        // Loads the frustum culling tests from CSVs.
        for (int i = 0; i < frustum_test_count; i++) {
            std::vector<float> params = CSVLoader::read_csv_row(lecture_folder_path / "frustum_culling.csv", i);
            frustum_test_cases.emplace_back(params, "Frustum Culling #" + std::to_string(i));
        }
    }

    TestCase* get_test_case(int index) {
        const int normal_end = normal_test_count;
        const int bounding_end = normal_end + bounding_box_test_count;
        const int backface_end = bounding_end + backface_test_count;
        const int frustum_end = backface_end + frustum_test_count;

        if (index >= 0 && index < normal_end) {
            return &normal_test_cases[index];
        } else if (index >= normal_end && index < bounding_end) {
            return &bounding_box_test_cases[index - normal_end];
        } else if (index >= bounding_end && index < backface_end) {
            return &backface_test_cases[index - bounding_end];
        } else if (index >= backface_end && index < frustum_end) {
            return &frustum_test_cases[index - backface_end];
        }
        return nullptr;
    }
};

class Application : public PB009Application {
  protected:
    /** The came representing the frustum. */
    Camera frustum_camera;
    /** The camera representing our view. */
    Camera view_camera;
    /** The field of view of the camera in the Y direction (in radians). */
    float camera_fovy = glm::radians(45.0f);
    /** The distance from the camera eye to the near plane. */
    float camera_near = 0.1f;
    /** The distance from the camera eye to the far plane. */
    float camera_far = 1000.f;
    /** The aspect ratio of the camera (set to 1 for simplification). */
    float camera_aspect = static_cast<float>(width) / height;
    /** The projection matrix of the camera (used only for the actual camera). */
    glm::mat4 camera_projection_matrix{};
    /** The view matrix of the camera (used only for the actual camera). */
    glm::mat4 camera_view_matrix{};
    /** The projection matrix of the frustum (used only for the frustum). */
    glm::mat4 frustum_projection_matrix{};
    /** The view matrix of the frustum (used only for the frustum). */
    glm::mat4 frustum_view_matrix{};
    /** The flag determining weather we sync camera with the frustum. */
    bool sync_camera = false;

    // ----------------------------------------------------------------------------
    // Variables (Geometry)
    // ----------------------------------------------------------------------------
    /** The list of normal triangles. */
    std::vector<std::shared_ptr<Triangle_3_3>> scene_triangles;
    /** The line-based geometry used for rendering the frustums. */
    Frustum frustum;
    /** The walls of the 'room. */
    Rectangle_3_3 cube[6];
    /** The line-based geometry used for rendering the bounding boxes. */
    CubeWireframe bb_wireframe;
    /** Bunny geometry. */
    Geometry bunny;
    /** The list of bunny triangles from the bunny. */
    std::vector<std::vector<glm::vec3>> bunny_triangles;
    /** The list of model matrices for bunnies. */
    std::vector<std::shared_ptr<glm::mat4>> bunny_model_matrices;

    // ----------------------------------------------------------------------------
    // Variables (GUI)
    // ----------------------------------------------------------------------------
    /** The flag determining if the frustum should be displayed. */
    bool gui_show_frustum = true;
    /** The flag determining if the bounding boxes should be displayed. */
    bool gui_show_bb = false;
    /** The flag determining if the normals should be displayed. */
    bool gui_show_normal = true;

    /** The algorithm to use. */
    int gui_algorithm = ALGO_BACK_FACE;
    /** The camera controls. */
    int gui_camera_controls = CAMERA_VIEW;

    /** The flag determining if the room should be displayed. */
    bool show_box = true;

    /** The number of triangles in the scene. */
    int gui_object_count = 10;
    /** The seed for the random triangle generation. */
    int gui_scene_seed = 0;

    /** The previous seed for the random triangle generation. */
    int prev_seed = 0;

    // ----------------------------------------------------------------------------
    // Variables (Light)
    // ----------------------------------------------------------------------------
    /** The normalized direction of the light. */
    glm::vec3 light_direction; // computed later
    /** The position of the light used in the rendering. */
    glm::vec3 light_position; // computed later

    // ----------------------------------------------------------------------------
    // Variables (Tests)
    // ----------------------------------------------------------------------------
    /** The class with all loaded test cases. */
    TestCasesLoader test_loader;

    /** The selected test case. */
    int current_preset = 0;
    TestCase* test_case = nullptr;

    // ----------------------------------------------------------------------------
    // Constructors & Destructors
    // ----------------------------------------------------------------------------
  public:
    /** Constructs a new {@link Application} with a specified size. */
    Application(int initial_width, int initial_height, std::vector<std::string> arguments)
        : PB009Application(initial_width, initial_height, arguments) {
        // We set a good starting point.
        frustum_camera.set_eye_position(0, 0, 10);
        view_camera.set_eye_position(glm::radians(45.f), glm::radians(45.f), 40);

        // Loads the test cases.
        test_loader = TestCasesLoader(lecture_folder_path / "tests" / "csv");

        recreate_scene();

        constexpr int size = 10;
        // Front face
        cube[0].update(size * -1.0f, size * 1.0f, size * 1.0f, size * -1.0f, size * -1.0f, size * 1.0f, size * 1.0f, size * 1.0f,
                       size * 1.0f, size * 1.0f, size * -1.0f, size * 1.0f);
        // Right face
        cube[1].update(size * 1.0f, size * 1.0f, size * 1.0f, size * 1.0f, size * -1.0f, size * 1.0f, size * 1.0f, size * 1.0f,
                       size * -1.0f, size * 1.0f, size * -1.0f, size * -1.0f);
        // Back face
        cube[2].update(size * 1.0f, size * 1.0f, size * -1.0f, size * 1.0f, size * -1.0f, size * -1.0f, size * -1.0f, size * 1.0f,
                       size * -1.0f, size * -1.0f, size * -1.0f, size * -1.0f);
        // Left face
        cube[3].update(size * -1.0f, size * 1.0f, size * -1.0f, size * -1.0f, size * -1.0f, size * -1.0f, size * -1.0f, size * 1.0f,
                       size * 1.0f, size * -1.0f, size * -1.0f, size * 1.0f);
        // Top face
        cube[4].update(size * -1.0f, size * 1.0f, size * -1.0f, size * -1.0f, size * 1.0f, size * 1.0f, size * 1.0f, size * 1.0f,
                       size * -1.0f, size * 1.0f, size * 1.0f, size * 1.0f);
        // Bottom face
        cube[5].update(size * -1.0f, size * -1.0f, size * 1.0f, size * -1.0f, size * -1.0f, size * -1.0f, size * 1.0f, size * -1.0f,
                       size * 1.0f, size * 1.0f, size * -1.0f, size * -1.0f);

        // Computes the projection matrices.
        camera_projection_matrix = glm::perspective(camera_fovy, camera_aspect, camera_near, camera_far);
        frustum_projection_matrix = glm::perspective(camera_fovy, camera_aspect, 2.f, 14.f);

        glClearColor(.2f, .2f, .2f, 1.0);

        // Loads the bunny model and preprocesses its triangles.
        bunny = Geometry::from_file(lecture_folder_path / "objects/bunny_1000.obj");

        for (int i = 0; i < bunny.draw_arrays_count; i += 3) {
            const glm::vec3 a = {bunny.interleaved_vertices[(i + 0) * bunny.elements_per_vertex + 0],
                                 bunny.interleaved_vertices[(i + 0) * bunny.elements_per_vertex + 1],
                                 bunny.interleaved_vertices[(i + 0) * bunny.elements_per_vertex + 2]};
            const glm::vec3 b = {bunny.interleaved_vertices[(i + 1) * bunny.elements_per_vertex + 0],
                                 bunny.interleaved_vertices[(i + 1) * bunny.elements_per_vertex + 1],
                                 bunny.interleaved_vertices[(i + 1) * bunny.elements_per_vertex + 2]};
            const glm::vec3 c = {bunny.interleaved_vertices[(i + 2) * bunny.elements_per_vertex + 0],
                                 bunny.interleaved_vertices[(i + 2) * bunny.elements_per_vertex + 1],
                                 bunny.interleaved_vertices[(i + 2) * bunny.elements_per_vertex + 2]};

            std::vector<glm::vec3> triangle = std::vector<glm::vec3>{a, b, c};
            bunny_triangles.push_back(triangle);
        }
    }

    /** The destructor that releases all resources. */
    ~Application() override {}

    // ----------------------------------------------------------------------------
    // Helper functions
    // ----------------------------------------------------------------------------

    /** Maps a value from one range to another. */
    float map(float value, float istart, float istop, float ostart, float ostop) {
        return ostart + (ostop - ostart) * ((value - istart) / (istop - istart));
    }

    /** Generates a random vector. */
    glm::vec3 random_vec(float min, float max) {
        const float rx = static_cast<float>(rand() % 100);
        const float ry = static_cast<float>(rand() % 100);
        const float rz = static_cast<float>(rand() % 100);
        return glm::vec3(map(rx, 0.f, 100.f, min, max), map(ry, 0.f, 100.f, min, max), map(rz, 0.f, 100.f, min, max));
    }

    // ----------------------------------------------------------------------------
    // Methods
    // ----------------------------------------------------------------------------

    /** Loads the specified test case preset. */
    void load_preset(TestCase* test_case) {
        this->test_case = test_case;

        const int backface_start = TestCasesLoader::normal_test_count + TestCasesLoader::bounding_box_test_count;
        const int backface_end = backface_start + TestCasesLoader::backface_test_count;
        if (current_preset > 0 && current_preset <= backface_end) {
            const SingleTriangleTestCase* single_triangle_test = reinterpret_cast<SingleTriangleTestCase*>(test_case);
            scene_triangles.clear();
            scene_triangles.push_back(std::make_shared<Triangle_3_3>(single_triangle_test->triangle[0], single_triangle_test->triangle[1],
                                                                     single_triangle_test->triangle[2]));
            gui_algorithm = ALGO_BACK_FACE;
        }

        if (current_preset > backface_start && current_preset <= backface_end) {
            const BackFaceTestCase* backface_test_case = reinterpret_cast<BackFaceTestCase*>(test_case);
            scene_triangles.clear();
            scene_triangles.push_back(std::make_shared<Triangle_3_3>(backface_test_case->triangle[0], backface_test_case->triangle[1],
                                                                     backface_test_case->triangle[2]));
            frustum_view_matrix = backface_test_case->view_matrix;
            frustum_projection_matrix = backface_test_case->projection_matrix;
            gui_algorithm = ALGO_BACK_FACE;
        }

        const int frustum_start = backface_end;
        const int frustum_end = frustum_start + TestCasesLoader::frustum_test_count;
        if (current_preset > frustum_start && current_preset <= frustum_end) {
            const FrustumTestCase* frustum_test_case = reinterpret_cast<FrustumTestCase*>(test_case);
            bunny_model_matrices.clear();

            bunny_model_matrices.push_back(std::make_shared<glm::mat4>(frustum_test_case->model_matrix));

            frustum_view_matrix = frustum_test_case->view_matrix;
            frustum_projection_matrix = frustum_test_case->projection_matrix;
            gui_algorithm = ALGO_FRUSTUM;
        }

        gui_show_normal = test_case->show_normals;
        gui_show_bb = test_case->show_bounding_box;
        gui_show_frustum = test_case->show_frustum;
        gui_object_count = 1;
    }

    /** Resets the custom preset. */
    void reset_custom_preset() {
        current_preset = 0;
        gui_show_normal = gui_algorithm == ALGO_BACK_FACE;
        gui_show_bb = gui_algorithm == ALGO_FRUSTUM;
        gui_show_frustum = true;
        gui_object_count = 10;
        test_case = nullptr;
    }

    /** Recreates the triangles in the scene. */
    void recreate_scene() {
        scene_triangles.clear();
        bunny_model_matrices.clear();

        // Random triangles
        srand(gui_scene_seed); // pseudorandom generator seed
        for (int i = 0; i < gui_object_count; i++) {
            const auto size_bounds = glm::vec2(-1.5, 1.5);
            glm::vec3 a = random_vec(size_bounds.x, size_bounds.y);
            glm::vec3 b = random_vec(size_bounds.x, size_bounds.y);
            glm::vec3 c = random_vec(size_bounds.x, size_bounds.y);
            glm::vec3 pos = random_vec(0, 6) - 3.f;
            scene_triangles.push_back(std::make_shared<Triangle_3_3>(pos + a, pos + b, pos + c));
        }

        srand(gui_scene_seed); // pseudorandom generator seed
        for (int i = 0; i < gui_object_count; i++) {
            glm::vec3 pos = random_vec(-8, 8);
            glm::vec3 random = random_vec(1, 3);
            glm::vec3 axis = random_vec(-50, 50);

            glm::mat4 translate = glm::translate(glm::mat4(1.0f), pos);
            glm::mat4 scale = glm::scale(glm::mat4(1.0f), glm::vec3(random.x));
            glm::mat4 rotation = glm::rotate(glm::mat4(1.0f), glm::radians(random.y * 10), axis);

            bunny_model_matrices.push_back(std::make_shared<glm::mat4>(translate * rotation * scale));
        }
        prev_seed = gui_scene_seed; // update the prev seed so we can detect the changes in UI
    }

    /**
     * Converts a matrix to a string.
     *
     * @param matrix the matrix to convert
     */
    std::string mat2str(glm::mat4 matrix) {
        return std::to_string(matrix[0][0]) + "," + std::to_string(matrix[0][1]) + "," + std::to_string(matrix[0][2]) + "," +
               std::to_string(matrix[0][3]) + "," + std::to_string(matrix[1][0]) + "," + std::to_string(matrix[1][1]) + "," +
               std::to_string(matrix[1][2]) + "," + std::to_string(matrix[1][3]) + "," + std::to_string(matrix[2][0]) + "," +
               std::to_string(matrix[2][1]) + "," + std::to_string(matrix[2][2]) + "," + std::to_string(matrix[2][3]) + "," +
               std::to_string(matrix[3][0]) + "," + std::to_string(matrix[3][1]) + "," + std::to_string(matrix[3][2]) + "," +
               std::to_string(matrix[3][3]);
    }

    /**
     * Converts a triangle to a string.
     *
     * @param triangle the triangle to convert
     */
    std::string triangle2str(std::vector<glm::vec3> triangle) {
        std::string result;
        for (int i = 0; i < triangle.size(); i++) {
            result.append(std::to_string(triangle[i].x));
            result.append(",");
            result.append(std::to_string(triangle[i].y));
            result.append(",");
            result.append(std::to_string(triangle[i].z));
            if (i < triangle.size() - 1)
                result.append(",");
        }
        return result;
    }

    // ----------------------------------------------------------------------------
    // Update
    // ----------------------------------------------------------------------------
    float angle = 0;

    void update(float delta) override {
        PB009Application::update(delta);

        if (current_preset == 0 && (gui_object_count != scene_triangles.size() || prev_seed != gui_scene_seed)) {
            recreate_scene();
        }

        // Updates the frustum camera.
        const glm::vec3 frustum_eye_position = frustum_camera.get_eye_position();
        if (current_preset == 0) {
            frustum_view_matrix = lookAt(frustum_eye_position, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        }

        // Updates the view camera.
        if (!sync_camera) {
            const glm::vec3 view_eye_position = view_camera.get_eye_position();
            camera_view_matrix = lookAt(view_eye_position, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        } else {
            camera_view_matrix = frustum_view_matrix;
        }

        frustum.update(frustum_projection_matrix, frustum_view_matrix);
    }

    // ----------------------------------------------------------------------------
    // Render
    // ----------------------------------------------------------------------------
    void render() override {
        activate_render_buffer(); // the safety call that clears the main frame buffer

        if (show_box) {
            glEnable(GL_CULL_FACE);
            glCullFace(GL_FRONT);
            cube[0].draw(default_unlit_program, Color(0.8, 0.8, 0.8), camera_projection_matrix, camera_view_matrix, true);
            cube[1].draw(default_unlit_program, Color(0.7, 0.7, 0.7), camera_projection_matrix, camera_view_matrix, true);
            cube[2].draw(default_unlit_program, Color(0.6, 0.6, 0.6), camera_projection_matrix, camera_view_matrix, true);
            cube[3].draw(default_unlit_program, Color(0.5, 0.5, 0.5), camera_projection_matrix, camera_view_matrix, true);
            cube[4].draw(default_unlit_program, Color(0.4, 0.4, 0.4), camera_projection_matrix, camera_view_matrix, true);
            cube[5].draw(default_unlit_program, Color(0.9, 0.9, 0.9), camera_projection_matrix, camera_view_matrix, true);
            glDisable(GL_CULL_FACE);
        }

        if (gui_show_frustum) {
            const glm::mat4 top_view_matrix = lookAt(glm::vec3(25.0, 25.0, 25.0), glm::vec3(0.0, 0.0, 0.0), glm::vec3(0.0, 1.0, 0.0));
            frustum.draw(default_unlit_program, Color::ORANGE, Color::YELLOW, camera_projection_matrix, camera_view_matrix);
        }

        render_scene(default_unlit_program);

        //-----------------------------------
        // Resets the OpenGL state.
        // ----------------------------------
        glBindTexture(GL_TEXTURE_2D, 0);
        glBindVertexArray(0);
        glUseProgram(0);
    }

    /** Renders the scene objects. */
    void render_scene(ShaderProgram& program) {
        Color c;
        std::pair<glm::vec3, glm::vec3> bb;
        switch (gui_algorithm) {
        case ALGO_FRUSTUM:
            // Computes bounding box.
            // Normally we would do this when loading the geometry, but for debugging purposes we let it run every frame.
            bb = bounding_box(bunny_triangles);
            bb_wireframe.update(bb);

            glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
            for (const std::shared_ptr<glm::mat4>& model : bunny_model_matrices) {
                c = Color::GREEN;
                if (frustum_culling(bb, *model, frustum_view_matrix, frustum_projection_matrix)) {
                    c = Color::RED;
                }

                glUniformMatrix4fv(program.get_uniform_location("model"), 1, GL_FALSE, glm::value_ptr(*model));
                glUniformMatrix4fv(program.get_uniform_location("view"), 1, GL_FALSE, glm::value_ptr(camera_view_matrix));
                glUniformMatrix4fv(program.get_uniform_location("projection"), 1, GL_FALSE, glm::value_ptr(camera_projection_matrix));
                glUniform4f(program.get_uniform_location("mat_diffuse"), c.r, c.g, c.b, c.a);
                bunny.draw();

                if (gui_show_bb) {
                    // We are hijacking view matrix in order not to change the framework in the middle of the semester.
                    bb_wireframe.draw(program, Color::CYAN, camera_projection_matrix, camera_view_matrix * *model, true);
                }
            }
            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
            break;
        case ALGO_BACK_FACE:
            for (auto object : scene_triangles) {
                c = Color::GREEN;
                std::vector<glm::vec3> triangle = {object->a, object->b, object->c};

                // Computes bounding box.
                // Normally we would do this when loading the geometry, but for debugging purposes we let it run every frame.
                bb_wireframe.update(bounding_box({triangle}));

                if (back_face_culling(triangle, frustum_view_matrix, frustum_projection_matrix)) {
                    c = Color::RED;
                }
                object->draw(default_unlit_program, c, camera_projection_matrix, camera_view_matrix, true);

                if (gui_show_normal) {
                    Line_3_3 l;
                    glm::vec3 normal = normalize(compute_triangle_normal(triangle));
                    glm::vec3 center = (object->a + object->b + object->c) / 3.f;

                    l.update(center, center + normal);
                    l.draw(default_unlit_program, Color::MAGENTA, camera_projection_matrix, camera_view_matrix, true);
                }

                if (gui_show_bb) {
                    bb_wireframe.draw(program, Color::CYAN, camera_projection_matrix, camera_view_matrix, true);
                }
            }
            break;
        }
    }

    // ----------------------------------------------------------------------------
    // GUI
    // ----------------------------------------------------------------------------
    void render_ui() override {
        const float unit = ImGui::GetFontSize();

        // Show simple menu.
        ImGui::Begin("Culling", nullptr);
        ImGui::SetWindowSize(ImVec2(15 * unit, 34 * unit));
        ImGui::SetWindowPos(ImVec2(2 * unit, 2 * unit));

        ImGui::Text("LMB to rotate scene/frustum.");
        ImGui::Text("RMB to zoom.");

        ImGui::Text("\n-- Algorithm -- ");
        if (ImGui::RadioButton("Back face culling", &gui_algorithm, ALGO_BACK_FACE)) {
            reset_custom_preset();
        }
        if (ImGui::RadioButton("Frustum culling", &gui_algorithm, ALGO_FRUSTUM)) {
            reset_custom_preset();
        }

        ImGui::Text("\n-- Camera controls --");
        //ImGui::RadioButton("Frustum camera", &gui_camera_controls, CAMERA_FRUSTUM);
        //ImGui::RadioButton("View camera", &gui_camera_controls, CAMERA_VIEW);

        if (ImGui::Checkbox("Sync Cameras", &sync_camera)) {
            if (sync_camera)
                camera_projection_matrix = frustum_projection_matrix;
            else
                camera_projection_matrix = glm::perspective(camera_fovy, camera_aspect, camera_near, camera_far);
        }

        ImGui::Text("\n-- Scene settings --");
        ImGui::Checkbox("Show frustum", &gui_show_frustum);
        ImGui::Checkbox("Show bounding boxes", &gui_show_bb);
        ImGui::Checkbox("Show normals", &gui_show_normal);
        ImGui::Checkbox("Show box", &show_box);

        ImGui::Text("\n-- Scene settings --");
        ImGui::SliderInt("Seed", &gui_scene_seed, 0, 10);
        ImGui::SliderInt("Objects", &gui_object_count, 1, 50);

        const int preset_count = TestCasesLoader::normal_test_count + TestCasesLoader::bounding_box_test_count +
                                 TestCasesLoader::backface_test_count + TestCasesLoader::frustum_test_count;
        const char* preset_labels[preset_count + 1];
        preset_labels[0] = "Custom";
        for (int i = 0; i < preset_count; i++) {
            preset_labels[i + 1] = test_loader.get_test_case(i)->name.c_str();
        }
        if (ImGui::Combo("Preset", &current_preset, preset_labels, IM_ARRAYSIZE(preset_labels))) {
            if (current_preset > 0) {
                load_preset(test_loader.get_test_case(current_preset - 1));
            } else {
                reset_custom_preset();
                recreate_scene();
            }
        }

#ifdef DEVELOP
        if (ImGui::Button("Output view matrix")) {
            std::cout << mat2str(frustum_view_matrix) << std::endl;
        }
        if (ImGui::Button("Output projection matrix")) {
            std::cout << mat2str(frustum_projection_matrix) << std::endl;
        }
        if (ImGui::Button("Output triangles")) {
            for (auto object : scene_triangles) {
                std::vector<glm::vec3> triangle = {object->a, object->b, object->c};
                std::cout << triangle2str(triangle) << std::endl;
            }
        }
#endif

        ImGui::End();
    }

    /**
     * {@copydoc IApplication::on_mouse_move}
     */
    void on_mouse_move(double x, double y) override {
        switch (gui_camera_controls) {
        case CAMERA_FRUSTUM:
            frustum_camera.on_mouse_move(-x, -y);
            break;
        case CAMERA_VIEW:
            view_camera.on_mouse_move(x, y);
            break;
        default:
            break;
        }
    }

    /**
     * {@copydoc IApplication::on_mouse_button}
     */
    void on_mouse_button(int button, int action, int mods) override {
        if (!ImGui::GetIO().WantCaptureMouse) {
            switch (gui_camera_controls) {
            case CAMERA_FRUSTUM:
                frustum_camera.on_mouse_button(button, action, mods);
                break;
            case CAMERA_VIEW:
                view_camera.on_mouse_button(button, action, mods);
                break;
            default:
                break;
            }
        }
    }

    // ----------------------------------------------------------------------------
    // Assignment
    // ----------------------------------------------------------------------------
    /** For more information, see the application.cpp file. */
    static glm::vec3 compute_triangle_normal(const std::vector<glm::vec3>& triangle);
    /** For more information, see the application.cpp file. */
    static bool back_face_culling(const std::vector<glm::vec3>& triangle, const glm::mat4& view_matrix, const glm::mat4& projection_matrix);
    /** For more information, see the application.cpp file. */
    static std::pair<glm::vec3, glm::vec3> bounding_box(const std::vector<std::vector<glm::vec3>>& bunny);
    /** For more information, see the application.cpp file. */
    static bool frustum_culling(const std::pair<glm::vec3, glm::vec3>& bounding_box, const glm::mat4& model_matrix, const glm::mat4& view_matrix,
                                const glm::mat4& projection_matrix);
};
