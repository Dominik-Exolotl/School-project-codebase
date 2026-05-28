// ################################################################################
// Common Framework for Computer Graphics Courses at FI MUNI.
//
// Copyright (c) Visitlab (https://visitlab.fi.muni.cz)
// All rights reserved.
// ################################################################################

#include "../application.hpp"
#include "csv_loader.hpp"
#include <gtest/gtest.h>
#include <string>
using glm::vec3, glm::vec4, glm::mat4;

/** The folder with csv files. Gets filled by CMake. */
std::filesystem::path csv_files;

/** The allowed error for testing float values. */
constexpr float float_eps = 0.001;

/** Test loader, that loads the presets from csv files. */
TestCasesLoader test_loader;

// --- START NORMAL VECTOR ---
class NormalVector : public testing::TestWithParam<int> {};
INSTANTIATE_TEST_SUITE_P(TestNormalVector, NormalVector, testing::Range(0, TestCasesLoader::normal_test_count));

TEST_P(NormalVector, TestNormalVector) {
    // Workaround for the fact that the tests cases are initialized during runtime.
    NormalTestCase test_case = test_loader.normal_test_cases[GetParam()];
    glm::vec3 expected_result = test_case.expected_result;

    const vec3 your_result = Application::compute_triangle_normal(test_case.triangle);

    std::stringstream message;
    message << test_case << std::endl;
    message << "Your Result = [" << your_result.x << "," << your_result.y << "," << your_result.z << "]";
    message << "Check preset '" << test_case.name << "'" << std::endl;

    EXPECT_GE(glm::length(your_result), float_eps) << "-----------------------------" << std::endl
                                                   << "It is expected to return non-zero vector." << std::endl
                                                   << message.str() << std::endl
                                                   << "-----------------------------";

    const float collinear = glm::length(glm::cross(your_result, expected_result));
    EXPECT_LE(collinear, float_eps) << "-----------------------------" << std::endl
                                    << "The returned normal is not collinear with the expected normal." << std::endl
                                    << message.str() << std::endl
                                    << "-----------------------------";

    const int sign = glm::sign(glm::dot(your_result, expected_result));
    EXPECT_EQ(sign, 1) << "-----------------------------" << std::endl
                       << "The returned normal has the opposite orientation from the expected." << std::endl
                       << message.str() << std::endl
                       << "-----------------------------";
}

// --- END NORMAL VECTOR ---

// --- START BOUNDING BOX ---
class BoundingBox : public testing::TestWithParam<int> {};

INSTANTIATE_TEST_SUITE_P(TestBoundingBox, BoundingBox, testing::Range(0, TestCasesLoader::bounding_box_test_count));
TEST_P(BoundingBox, TestBoundingBox) {
    // Workaround for the fact that the tests cases are initialized during runtime.
    BoundingBoxTestCase test_case = test_loader.bounding_box_test_cases[GetParam()];
    std::pair<glm::vec3, glm::vec3> expected_result = test_case.expected_result;

    std::pair<vec3, vec3> your_result = Application::bounding_box({test_case.triangle});

    std::stringstream message;
    message << "-----------------------------" << std::endl;
    message << test_case << std::endl << "Your Result = ";
    message << "[" << your_result.first.x << "," << your_result.first.y << "," << your_result.first.z << "]";
    message << "[" << your_result.second.x << "," << your_result.second.y << "," << your_result.second.z << "]" << std::endl;
    message << "Check preset '" << test_case.name << "'" << std::endl;
    message << "-----------------------------";

    bool exactly_the_same = std::abs(expected_result.first.x - your_result.first.x) < float_eps &&
                            std::abs(expected_result.first.y - your_result.first.y) < float_eps &&
                            std::abs(expected_result.first.z - your_result.first.z) < float_eps &&
                            std::abs(expected_result.second.x - your_result.second.x) < float_eps &&
                            std::abs(expected_result.second.y - your_result.second.y) < float_eps &&
                            std::abs(expected_result.second.z - your_result.second.z) < float_eps;
    bool same_but_switched = std::abs(expected_result.first.x - your_result.second.x) < float_eps &&
                             std::abs(expected_result.first.y - your_result.second.y) < float_eps &&
                             std::abs(expected_result.first.z - your_result.second.z) < float_eps &&
                             std::abs(expected_result.second.x - your_result.first.x) < float_eps &&
                             std::abs(expected_result.second.y - your_result.first.y) < float_eps &&
                             std::abs(expected_result.second.z - your_result.first.z) < float_eps;

    EXPECT_TRUE(exactly_the_same || same_but_switched) << message.str();
}

// --- END BOUNDING BOX ---

// --- START BACK FACE CULLING ---
class BackFaceCulling : public testing::TestWithParam<int> {};

INSTANTIATE_TEST_SUITE_P(TestBackFaceCulling, BackFaceCulling, testing::Range(0, TestCasesLoader::backface_test_count));
TEST_P(BackFaceCulling, TestBackFaceCulling) {
    const BackFaceTestCase test_case = test_loader.backface_test_cases[GetParam()];
    const bool expected_result = test_case.expected_result;
    const bool your_result = Application::back_face_culling(test_case.triangle, test_case.view_matrix, test_case.projection_matrix);

    std::stringstream message;
    message << "-----------------------------" << std::endl;
    message << test_case << std::endl << "Your Result = " << (your_result ? "TRUE" : "FALSE") << std::endl;
    message << "Check preset '" << test_case.name << "'" << std::endl;
    message << "-----------------------------";

    EXPECT_EQ(expected_result, your_result) << message.str();
}

// --- END BACK FACE CULLING ---

// --- START FRUSTUM CULLING ---
class FrustumCulling : public testing::TestWithParam<int> {};

INSTANTIATE_TEST_SUITE_P(TestFrustumCulling, FrustumCulling, testing::Range(0, TestCasesLoader::frustum_test_count));
TEST_P(FrustumCulling, TestFrustumCulling) {
    const FrustumTestCase test_case = test_loader.frustum_test_cases[GetParam()];
    const bool expected_result = test_case.expected_result;

     // We cannot load bunny (we would need OpenGL context) so we hardcoded the bounding box.
    constexpr std::pair<vec3, vec3> bounding_box = {{-0.5,-0.5,-0.5},{0.5,0.5,0.5}};
    const bool your_result = Application::frustum_culling(bounding_box, test_case.model_matrix, test_case.view_matrix, test_case.projection_matrix);

    std::stringstream message;
    message << "-----------------------------" << std::endl;
    message << test_case << std::endl << "Your Result = " << (your_result ? "TRUE" : "FALSE") << std::endl;
    message << "Check preset '" << test_case.name << "'" << std::endl;
    message << "-----------------------------";

    EXPECT_EQ(expected_result, your_result);
}

// --- END FRUSTUM CULLING ---

int main(int argc, char** argv) {
    testing::InitGoogleTest(&argc, argv);

    // This does nothing, except that it prevents the Apple Clang from optimizing out glad.
    gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress));

    Configuration configuration(argv[0]);
    csv_files = configuration.get_path("csv_files", "csv/");

    test_loader = TestCasesLoader(csv_files);

    return RUN_ALL_TESTS();
}
