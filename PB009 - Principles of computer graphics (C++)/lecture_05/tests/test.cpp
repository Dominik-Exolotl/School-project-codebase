// ################################################################################
// Common Framework for Computer Graphics Courses at FI MUNI.
//
// Copyright (c) Visitlab (https://visitlab.fi.muni.cz)
// All rights reserved.
// ################################################################################

#include "../application.hpp"
#include "configuration.h"
#include "csv_loader.hpp"
#include <gtest/gtest.h>
#include <string>
using glm::vec2, glm::vec3;

/** The folder with csv files. Gets filled by CMake. */
std::filesystem::path csv_files;

/** The folder with csv files. Gets filled by CMake. */
std::filesystem::path lecture_textures_path;

/** The allowed error for testing float values. */
constexpr float allowed_error = 0.001f;

// --- START PHONG LIGHTING MODEL ---
class PhongLightingModel : public testing::TestWithParam<int> {};

INSTANTIATE_TEST_SUITE_P(TestPhongLightingModel, PhongLightingModel, testing::Range(0, 6));
TEST_P(PhongLightingModel, TestPhongLightingModel) {
    int csv_row = GetParam();

    std::vector<float> params = CSVLoader::read_csv_row(csv_files / "phong_lighting_model.csv", csv_row);

    vec3 ka(params[0], params[1], params[2]);
    vec3 kd(params[3], params[4], params[5]);
    vec3 ks(params[6], params[7], params[8]);
    vec3 N(params[9], params[10], params[11]);
    vec3 V(params[12], params[13], params[14]);
    float h = params[15];
    std::vector<std::pair<vec3, vec3>> lights = {std::pair(vec3(params[16], params[17], params[18]), vec3(params[19], params[20], params[21]))};

    Color expected_result(params[22], params[23], params[24]);
    Color your_result = Application::phong_lighting_model(ka, kd, ks,h, N, V, lights);

    std::stringstream ss;
    ss << "------------------------------" << std::endl;
    ss << "INPUT:" << std::endl;
    ss << "ka = [" << ka.x << "," << ka.y << "," << ka.z << "]" << std::endl;
    ss << "kd = [" << kd.x << "," << kd.y << "," << kd.z << "]" << std::endl;
    ss << "ks = [" << ks.x << "," << ks.y << "," << ks.z << "]" << std::endl;
    ss << "N = [" << N.x << "," << N.y << "," << N.z << "]" << std::endl;
    ss << "V = [" << V.x << "," << V.y << "," << V.z << "]" << std::endl;
    ss << "h = " << h << std::endl;
    ss << "Lights: -------" << std::endl;
    for (auto light : lights) {
        ss << "L = [" << light.first.x << ", " << light.first.y << ", " << light.first.z << "] " << std::endl;
        ss << "color = [" << light.second.x << ", " << light.second.y << ", " << light.second.z << "] " << std::endl;
    }
    ss << "------------------------------" << std::endl;
    ss << "------------------------------";

    EXPECT_NEAR(expected_result.r, your_result.r, allowed_error) << ss.str();
    EXPECT_NEAR(expected_result.g, your_result.g, allowed_error) << ss.str();
    EXPECT_NEAR(expected_result.b, your_result.b, allowed_error) << ss.str();
}

// --- END PHONG LIGHTING MODEL ---

// --- START UV TESTING ---
class UVPlanar : public testing::TestWithParam<int> {};
class UVCylindrical : public testing::TestWithParam<int> {};
class UVSpherical : public testing::TestWithParam<int> {};


INSTANTIATE_TEST_SUITE_P(TestingPlanarMapping, UVPlanar, testing::Range(0, 100));
TEST_P(UVPlanar, TestingPlanarMapping) {
    int csv_row = GetParam();

    std::vector<float> params = CSVLoader::read_csv_row(csv_files / "uv_planar_mapping.csv", csv_row);

    vec3 vertex(params[0], params[1], params[2]);
    vec2 expected_result(params[3], params[4]);
    vec2 your_result = Application::planar_mapping(vertex);

    std::stringstream ss;
    ss << "------------------------------" << std::endl;
    ss << "Vertex = [" << vertex.x << ", " << vertex.y << ", " << vertex.z << "] " << std::endl;
    ss << "------------------------------" << std::endl;
    ss << "------------------------------";

    EXPECT_NEAR(expected_result.x, your_result.x, allowed_error) << ss.str();
    EXPECT_NEAR(expected_result.y, your_result.y, allowed_error) << ss.str();
}

INSTANTIATE_TEST_SUITE_P(TestingCylindricalMapping, UVCylindrical, testing::Range(0, 100));
TEST_P(UVCylindrical, TestingCylindricalMapping) {
    int csv_row = GetParam();

    std::vector<float> params = CSVLoader::read_csv_row(csv_files / "uv_cylindrical_mapping.csv", csv_row);

    vec3 vertex(params[0], params[1], params[2]);
    vec2 expected_result(params[3], params[4]);
    vec2 your_result = Application::cylindrical_mapping(vertex, params[5], params[6]);

    std::stringstream ss;
    ss << "------------------------------" << std::endl;
    ss << "Vertex = [" << vertex.x << ", " << vertex.y << ", " << vertex.z << "] start=" << params[5] << ", end=" << params[6] << std::endl;
    ss << "------------------------------" << std::endl;
    ss << "------------------------------";

    EXPECT_NEAR(expected_result.x, your_result.x, allowed_error) << ss.str();
    EXPECT_NEAR(expected_result.y, your_result.y, allowed_error) << ss.str();
}

INSTANTIATE_TEST_SUITE_P(TestingSphericalMapping, UVSpherical, testing::Range(0, 100));
TEST_P(UVSpherical, TestingSphericalMapping) {
    int csv_row = GetParam();

    std::vector<float> params = CSVLoader::read_csv_row(csv_files / "uv_spherical_mapping.csv", csv_row);

    vec3 vertex(params[0], params[1], params[2]);
    vec2 expected_result(params[3], params[4]);
    vec2 your_result = Application::spherical_mapping(vertex, params[5], params[6]);

    std::stringstream ss;
    ss << "------------------------------" << std::endl;
    ss << "Vertex = [" << vertex.x << ", " << vertex.y << ", " << vertex.z << "] start=" << params[5] << ", end=" << params[6] << std::endl;
    ss << "------------------------------" << std::endl;
    ss << "------------------------------";

    EXPECT_NEAR(expected_result.x, your_result.x, allowed_error) << ss.str();
    EXPECT_NEAR(expected_result.y, your_result.y, allowed_error) << ss.str();
}

// --- END UV UV TESTING ---

// --- START CHECKERBOARD TEXTURE ---
class CheckboardTesting : public testing::TestWithParam<int> {};

INSTANTIATE_TEST_SUITE_P(TestingCheckboard, CheckboardTesting, testing::Range(0, 100));
TEST_P(CheckboardTesting, TestingCheckboard) {
    int csv_row = GetParam();

    std::vector<float> params = CSVLoader::read_csv_row(csv_files / "checkerboard.csv", csv_row);

    Texture_3_3 texture = Texture_3_3(512, 512, true);
    Application::generate_checkboard(texture, 32);

    glm::ivec2 position(params[0], params[1]);
    Color expected_color = Color(params[2], params[3], params[4]);
    Color your_result = texture.get_pixel_color(position.x, position.y);

    std::stringstream ss;
    EXPECT_NEAR(expected_color.r, your_result.r, allowed_error);
    EXPECT_NEAR(expected_color.g, your_result.g, allowed_error);
    EXPECT_NEAR(expected_color.b, your_result.b, allowed_error);
}

// --- END CHECKERBOARD TEXTURE ---

int main(int argc, char** argv) {
    testing::InitGoogleTest(&argc, argv);

    // This does nothing, except that it prevents the Apple Clang from optimizing out glad.
    gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress));

    Configuration configuration(argv[0]);
    csv_files = configuration.get_path("csv_files", "csv/");

    return RUN_ALL_TESTS();
}
