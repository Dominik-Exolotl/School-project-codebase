// ################################################################################
// Common Framework for Computer Graphics Courses at FI MUNI.
//
// Copyright (c) Visitlab (https://visitlab.fi.muni.cz)
// All rights reserved.
// ################################################################################

#include "../application.hpp"
#include <gtest/gtest.h>
#include <string>
using glm::vec2;

/** The folder with csv files. Gets filled by CMake. */
std::filesystem::path csv_files;

constexpr float allowed_error = 0.001;

std::string build_message(const std::string& name, int idx, const std::vector<vec2>& points, int t = -1, int error_point = -1,
                          std::string extra_input = "") {
    std::stringstream message;
    message << "------------------------------------" << std::endl;
    message << " --- Preset: Test (" << name << ") #" << idx << std::endl;
    message << " --- Input: ";
    for (auto i = 0; i < points.size(); i++) {
        message << "[" << points[i].x << "," << points[i].y << "] ";
    }
    if (t != -1) {
        message << "and t = " << t;
    }
    message << extra_input;

    if (error_point != -1) {
        message << std::endl << " --- Error: The coordinates of the point " << error_point << " (zero based) are wrong.";
    }
    message << std::endl << "------------------------------------";

    return message.str();
}

// --- START DE BOOR ---
class deBoor : public testing::TestWithParam<int> {};

INSTANTIATE_TEST_SUITE_P(TestDeBoor, deBoor, testing::Range(0, 16));
TEST_P(deBoor, TestDeBoor) {
    const int csv_row = GetParam();
    std::vector<float> params = CSVLoader::read_csv_row(csv_files / "de_boor.csv", csv_row);

    std::vector<vec2> points;
    for (auto i = 0; i < 10; i += 2) {
        points.push_back(vec2(params[i], params[i + 1]));
    }

    const float t = params[10];
    const auto p = static_cast<unsigned int>(params[11]);
    const auto knot_span = static_cast<unsigned int>(params[12]);
    std::vector<float> U;
    for (auto i = 13; i < params.size() - 2; i++) {
        U.push_back(params[i]);
    }
    const vec2 expected_result(params[params.size() - 2], params[params.size() - 1]);
    const vec2 your_result = Application::de_boor(points, U, p, t, p, knot_span);

    std::stringstream extra_message;
    extra_message << ", p = " << p << ", U = [";
    for (int i = 0; i < U.size() - 1; i++) {
        extra_message << U[i] << ",";
    }
    extra_message << U[U.size() - 1] << "]";

    EXPECT_NEAR(expected_result.x, your_result.x, allowed_error) << build_message("De Boor", csv_row, points, t, -1, extra_message.str());
    EXPECT_NEAR(expected_result.y, your_result.y, allowed_error) << build_message("De Boor", csv_row, points, t, -1, extra_message.str());
}

class SolveDeBoor : public testing::TestWithParam<int> {};

INSTANTIATE_TEST_SUITE_P(TestSolveDeBoor, SolveDeBoor, testing::Range(0, 12));
TEST_P(SolveDeBoor, TestSolveDeBoor) {
    const int csv_row = GetParam();
    std::vector<float> params = CSVLoader::read_csv_row(csv_files / "solve_de_boor.csv", csv_row);

    std::vector<vec2> points;
    for (auto i = 0; i < 10; i += 2) {
        points.push_back(vec2(params[i], params[i + 1]));
    }
    const auto expected_number_of_points = static_cast<unsigned int>(params[10]);
    const auto p = static_cast<unsigned int>(params[11]);
    std::vector<float> U;
    for (auto i = 12; i < params.size() - expected_number_of_points * 2; i++) {
        U.push_back(params[i]);
    }
    std::vector<vec2> expected_result;
    for (auto i = params.size() - expected_number_of_points * 2; i < params.size(); i += 2) {
        expected_result.push_back(vec2(params[i], params[i + 1]));
    }

    std::stringstream extra_message;
    extra_message << "and p = " << p << ", U = [";
    for (int i = 0; i < U.size() - 1; i++) {
        extra_message << U[i] << ",";
    }
    extra_message << U[U.size() - 1] << "]";

    std::vector<vec2> your_result = Application::solve_de_boor(points, U, expected_number_of_points, p);
    ASSERT_EQ(your_result.size(), expected_number_of_points);
    for (auto i = 0; i < expected_result.size(); i++) {
        EXPECT_NEAR(expected_result[i].x, your_result[i].x, allowed_error)
            << build_message("Solve De Boor", csv_row, points, -1, i, extra_message.str());
        EXPECT_NEAR(expected_result[i].y, your_result[i].y, allowed_error)
            << build_message("Solve De Boor", csv_row, points, -1, i, extra_message.str());
    }
}

// --- END DE BOOR ---

int main(int argc, char** argv) {
    testing::InitGoogleTest(&argc, argv);

    // This does nothing, except that it prevents the Apple Clang from optimizing out glad.
    gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress));

    Configuration configuration(argv[0]);
    csv_files = configuration.get_path("csv_files", "csv/");

    return RUN_ALL_TESTS();
}
