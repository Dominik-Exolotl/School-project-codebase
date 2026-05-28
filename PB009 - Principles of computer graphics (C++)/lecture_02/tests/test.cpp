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
using glm::vec2;

/** The folder with csv files. Gets filled by CMake. */
std::filesystem::path csv_files;

// --- START PINEDA ---
class PinedaRasterTest : public testing::TestWithParam<PinedaTestCase> {};
INSTANTIATE_TEST_SUITE_P(PinedaRasterTest_SUITE, PinedaRasterTest, testing::ValuesIn(pineda_test_cases));

TEST_P(PinedaRasterTest, RasterTriangle) {
    constexpr int initial_width = 1280;
    constexpr int initial_height = 720;
    Raster raster = Raster(initial_width, initial_height, 40, vec2(0, 0), true);

    std::vector<std::vector<float>> raster_expected = CSVLoader::from_csv(csv_files / GetParam().file_name);
    ASSERT_NE(raster_expected.size(), 0);

    Application::pineda(GetParam().a, GetParam().b, GetParam().c, raster, Color::BLACK);
    std::vector<std::vector<float>> your_raster = raster.to_vector();

    for (int row = 0; row < raster_expected.size(); row++) {
        for (int col = 0; col < raster_expected[row].size(); col++) {
            EXPECT_FLOAT_EQ(raster_expected[row][col], your_raster[row][col])
                << "For row:" << row << " and col:" << col << " (zero based, from top-left)" << std::endl
                << "Triangle: " << GetParam() << std::endl
                << "Check file: tests/csv/" << GetParam().file_name << std::endl
                << "------------------------------------" << std::endl
                << "------------------------------------";
        }
    }
}
// --- END PINEDA ---

// --- START COHEN-SUTHERLAND ---
class CohenSutherlandTest : public testing::TestWithParam<int> {};
INSTANTIATE_TEST_SUITE_P(TestCohenSutherland, CohenSutherlandTest, testing::Range(0, 75));

TEST_P(CohenSutherlandTest, Clipping) {
    std::vector<float> params = CSVLoader::read_csv_row(csv_files / "cohen_sutherland.csv", GetParam());

    vec2 rectangle_a = vec2(params[0], params[1]);
    vec2 rectangle_b = vec2(params[2], params[3]);
    vec2 point_a = vec2(params[4], params[5]);
    vec2 point_b = vec2(params[6], params[7]);
    ClippingResult expected_result(vec2(params[8], params[9]), vec2(params[10], params[11]), static_cast<bool>(params[12]));
    ClippingResult your_result = Application::cohen_sutherland(rectangle_a, rectangle_b, point_a, point_b);

    if (expected_result.visible && your_result.visible) {
        EXPECT_EQ(expected_result, your_result)
            << "The test was run with the following settings: " << std::endl
            << "Rectangle [" << rectangle_a.x << "," << rectangle_a.y << "][" << rectangle_b.x << "," << rectangle_b.y << "]" << std::endl
            << "Line [" << point_a.x << "," << point_a.y << "][" << point_b.x << "," << point_b.y << "]" << std::endl
            << "Use 'Test #" << GetParam() << "' preset to check it out.";
    } else {
        ASSERT_EQ(expected_result.visible, your_result.visible)
            << "The test was run with the following settings: " << std::endl
            << "Rectangle [" << rectangle_a.x << "," << rectangle_a.y << "][" << rectangle_b.x << "," << rectangle_b.y << "]" << std::endl
            << "Line [" << point_a.x << "," << point_a.y << "][" << point_b.x << "," << point_b.y << "]" << std::endl
            << "Use 'Test #" << GetParam() << "' preset to check it out.";
    }
}

// --- END COHEN-SUTHERLAND ---

// --- START CYRUS-BECK ---
class CyrusBeckTest : public testing::TestWithParam<int> {};
INSTANTIATE_TEST_SUITE_P(TestCyrusBeck, CyrusBeckTest, testing::Range(0, 33));

TEST_P(CyrusBeckTest, Clipping) {
    int csv_row = GetParam();

    std::vector<float> params = CSVLoader::read_csv_row(csv_files / "cyrus_beck.csv", csv_row);

    vec2 triangle_a = vec2(params[0], params[1]);
    vec2 triangle_b = vec2(params[2], params[3]);
    vec2 triangle_c = vec2(params[4], params[5]);
    vec2 point_a = vec2(params[6], params[7]);
    vec2 point_b = vec2(params[8], params[9]);

    ClippingResult expected_result(vec2(params[10], params[11]), vec2(params[12], params[13]), static_cast<bool>(params[14]));
    ClippingResult your_result = Application::cyrus_beck(triangle_a, triangle_b, triangle_c, point_a, point_b);
    if (expected_result.visible && your_result.visible) {
        EXPECT_EQ(expected_result, your_result)
            << "The test was run with the following settings: " << std::endl
            << "Triangle [" << triangle_a.x << "," << triangle_a.y << "][" << triangle_b.x << "," << triangle_b.y << "][" << triangle_c.x
            << "," << triangle_c.y << "]" << std::endl
            << "Line [" << point_a.x << "," << point_a.y << "][" << point_b.x << "," << point_b.y << "]" << std::endl
            << "Use 'Test #" << GetParam() << "' preset to check it out.";
    } else {
        ASSERT_EQ(expected_result.visible, your_result.visible)
            << "The test was run with the following settings: " << std::endl
            << "Triangle [" << triangle_a.x << "," << triangle_a.y << "][" << triangle_b.x << "," << triangle_b.y << "][" << triangle_c.x
            << "," << triangle_c.y << "]" << std::endl
            << "Line [" << point_a.x << "," << point_a.y << "][" << point_b.x << "," << point_b.y << "]" << std::endl
            << "Use 'Test #" << GetParam() << "' preset to check it out.";
    }
}
// --- END CYRUS-BECK ---

int main(int argc, char** argv) {
    testing::InitGoogleTest(&argc, argv);

    // This does nothing, except that it prevents the Apple Clang from optimizing out glad.
    gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress));

    Configuration configuration(argv[0]);
    csv_files = configuration.get_path("csv_files", "csv/");

    return RUN_ALL_TESTS();
}
