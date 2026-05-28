// ################################################################################
// Common Framework for Computer Graphics Courses at FI MUNI.
// 
// Copyright (c) 2021-2022 Visitlab (https://visitlab.fi.muni.cz)
// All rights reserved.
// ################################################################################

#include "../application.hpp"
#include "csv_loader.hpp"
#include <filesystem>
#include <gtest/gtest.h>
#include <string>

/** The folder with csv files. */
std::filesystem::path csv_files;

class RasterTest : public testing::TestWithParam<TestCase> {
protected:
    const int initial_width = 1280;
    const int initial_height = 720;
    Raster raster = Raster(initial_width, initial_height, 40, true);
    glm::vec2 center = {16,9};
};

class DDA_Test : public RasterTest {
};

class DDA_AA_Test : public RasterTest {
};

class Bresenham_Test : public RasterTest {
};

INSTANTIATE_TEST_SUITE_P(DDA_Test_SUITE, DDA_Test, testing::ValuesIn(test_cases));
INSTANTIATE_TEST_SUITE_P(DDA_AA_Test_SUITE, DDA_AA_Test, testing::ValuesIn(test_cases));
INSTANTIATE_TEST_SUITE_P(Bresenham_Test_SUITE, Bresenham_Test, testing::ValuesIn(test_cases));

TEST_P(DDA_Test, RasterLine) {
    const std::string test_file = "DDA_" + GetParam().file_name;
    const std::vector<std::vector<float>> raster_expected = CSVLoader::from_csv(csv_files / test_file);
    ASSERT_NE(raster_expected.size(), 0);

    Application::dda(GetParam().a, GetParam().b, raster, Color::BLACK);
    const std::vector<std::vector<float>> your_raster = raster.to_vector();

    for (int row = 0; row < raster_expected.size(); row++) {
        for (int col = 0; col < raster_expected[row].size(); col++) {
            EXPECT_FLOAT_EQ(raster_expected[row][col], your_raster[row][col])
                << "For row:" << row << " and col:" << col << " (zero based)" << std::endl
                << "Wrong point: [" << col - center.x << "," << (center.y - 1) - row << "]" << std::endl
                << "Line: " << GetParam() << std::endl
                << "Check file: tests/csv/" << test_file << std::endl
                << "------------------------------------" << std::endl
                << "------------------------------------";
        }
    }
}

TEST_P(DDA_AA_Test, RasterLine) {
    const std::string test_file = "DDA_AA_" + GetParam().file_name;
    const std::vector<std::vector<float>> raster_expected = CSVLoader::from_csv(csv_files / test_file);
    ASSERT_NE(raster_expected.size(), 0);

    Application::dda_aa(GetParam().a, GetParam().b, raster, Color::BLACK);
    const std::vector<std::vector<float>> your_raster = raster.to_vector();

    for (int row = 0; row < raster_expected.size(); row++) {
        for (int col = 0; col < raster_expected[row].size(); col++) {
            EXPECT_NEAR(raster_expected[row][col], your_raster[row][col], 0.00001)
                << "For row:" << row << " and col:" << col << " (zero based)" << std::endl
                << "Wrong point: [" << col - center.x << "," << (center.y - 1) - row << "]" << std::endl
                << "Line: " << GetParam() << std::endl
                << "Check file: tests/csv/" << test_file << std::endl
                << "------------------------------------" << std::endl
                << "------------------------------------";
        }
    }
}

TEST_P(Bresenham_Test, RasterLine) {
    const std::string test_file = "bresenham_" + GetParam().file_name;
    const std::vector<std::vector<float>> raster_expected = CSVLoader::from_csv(csv_files / test_file);
    ASSERT_NE(raster_expected.size(), 0);

    const std::string alt_test_file = "alt_bresenham_" + GetParam().file_name;
    const std::vector<std::vector<float>> alt_raster_expected = CSVLoader::from_csv(csv_files / alt_test_file);
    if (GetParam().has_alt) {
        ASSERT_NE(alt_raster_expected.size(), 0);
    }

    Application::bresenham(GetParam().a, GetParam().b, raster, Color::BLACK);
    const std::vector<std::vector<float>> your_raster = raster.to_vector();

    for (int row = 0; row < raster_expected.size(); row++) {
        for (int col = 0; col < raster_expected[row].size(); col++) {
            if (GetParam().has_alt) {
                EXPECT_TRUE(raster_expected[row][col] == your_raster[row][col] || alt_raster_expected[row][col] == your_raster[row][col])
                    << "For row:" << row << " and col:" << col << " (zero based)" << std::endl
                    << "Wrong point: [" << col - center.x << "," << (center.y - 1) - row << "]" << std::endl
                    << "Line: " << GetParam() << std::endl
                    << "Check file: tests/csv/" << test_file << " or tests/csv/" << alt_test_file << std::endl
                    << "------------------------------------" << std::endl
                    << "------------------------------------";
            } else {
                EXPECT_TRUE(raster_expected[row][col] == your_raster[row][col])
                    << "For row:" << row << " and col:" << col << " (zero based)" << std::endl
                    << "Wrong point: [" << col - center.x << "," << (center.y - 1) - row << "]" << std::endl
                    << "Line: " << GetParam() << std::endl
                    << "Check file: tests/csv/" << test_file << std::endl
                    << "------------------------------------" << std::endl
                    << "------------------------------------";
            }
        }
    }
}

int main(int argc, char** argv) {
    testing::InitGoogleTest(&argc, argv);

    // This does nothing, except that it prevents the Apple Clang from optimizing out glad.
    gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress));

    Configuration configuration(argv[0]);
    csv_files = configuration.get_path("csv_files", "csv/");

    return RUN_ALL_TESTS();
}
