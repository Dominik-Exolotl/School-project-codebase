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
#include <tuple>
using glm::vec2, glm::vec3;

/** The folder with csv files. Gets filled by CMake. */
std::filesystem::path csv_files;

// ----------------------------------------------------------------------------
// BinomialCoefficientTest
// ----------------------------------------------------------------------------
class BinomialCoefficientTestSuite : public ::testing::TestWithParam<std::tuple<int, int, int>> {};
INSTANTIATE_TEST_SUITE_P(BinomialCoefficientTest, BinomialCoefficientTestSuite,
                         ::testing::Values(std::make_tuple(-1, 1, 0), // Invalid: n < 0
                                           std::make_tuple(1, -1, 0), // Invalid: k < 0
                                           std::make_tuple(5, 6, 0),  // Invalid: n < k
                                           std::make_tuple(0, 0, 1), std::make_tuple(1, 1, 1), std::make_tuple(3, 3, 1),
                                           std::make_tuple(46, 0, 1), std::make_tuple(23, 1, 23), std::make_tuple(65, 2, 2080),
                                           std::make_tuple(27, 0, 1), std::make_tuple(60, 1, 60), std::make_tuple(41, 3, 10660),
                                           std::make_tuple(28, 1, 28), std::make_tuple(87, 2, 3741), std::make_tuple(31, 2, 465),
                                           std::make_tuple(8, 6, 28), std::make_tuple(95, 3, 138415), std::make_tuple(71, 3, 57155),
                                           std::make_tuple(47, 5, 1533939), std::make_tuple(19, 9, 92378)));

TEST_P(BinomialCoefficientTestSuite, BinomialCoefficientTest) {
    int n, k, expected;
    std::tie(n, k, expected) = GetParam();

    EXPECT_EQ(Application::binomial_coefficient(n, k), expected);
}

// ----------------------------------------------------------------------------
// BernsteinBasisTest
// ----------------------------------------------------------------------------
class BernsteinBasisTestSuite : public ::testing::TestWithParam<std::tuple<int, int, double, double>> {};
INSTANTIATE_TEST_SUITE_P(BernsteinBasisTest, BernsteinBasisTestSuite,
                         ::testing::Values(std::make_tuple(1, 3, 0.5, 0), std::make_tuple(4, 4, 0.3, 0.0081), std::make_tuple(8, 3, 1.0, 0),
                                           std::make_tuple(5, 3, 0.0, 0), std::make_tuple(8, 3, 0.5, 0.21875),
                                           std::make_tuple(6, 3, 0.4, 0.27648), std::make_tuple(6, 3, 0.5, 0.3125),
                                           std::make_tuple(6, 3, 0.6, 0.27648), std::make_tuple(6, 3, 1.0, 0)));
TEST_P(BernsteinBasisTestSuite, BernsteinBasisTest) {
    int k, n;
    double u, expected;
    std::tie(k, n, u, expected) = GetParam();
    EXPECT_NEAR(Application::bernstein_basis(n, k, u), expected, 0.0001);
}

// ----------------------------------------------------------------------------
// FindLocalCoordinatesTest
// ----------------------------------------------------------------------------
class FindLocalCoordinatesTestSuite
    : public ::testing::TestWithParam<std::tuple<double, double, double, double, double, double, double, double, double, double, double,
                                                 double, double, double, double, double, double, double>> {};
INSTANTIATE_TEST_SUITE_P(
    FindLocalCoordinatesTest, FindLocalCoordinatesTestSuite,
        ::testing::Values(std::make_tuple(0.942809,0,-0.333333,-0.571405,-0.916497,-0.433333,1.61421,0,0,0,1.83299,0,0,0,1.53333,0.93805,0.5,0.0652174), // Tetrahedron
                        std::make_tuple(-0.471405,0.816497,-0.333333,-0.571405,-0.916497,-0.433333,1.61421,0,0,0,1.83299,0,0,0,1.53333,0.0619497,0.945444,0.0652174),  // Tetrahedron
                        std::make_tuple(-0.471405,-0.816497,-0.333333,-0.571405,-0.916497,-0.433333,1.61421,0,0,0,1.83299,0,0,0,1.53333,0.0619497,0.0545556,0.0652174),  // Tetrahedron
                        std::make_tuple(0,0,1,-0.571405,-0.916497,-0.433333,1.61421,0,0,0,1.83299,0,0,0,1.53333,0.353983,0.5,0.934783),  // Tetrahedron
                        std::make_tuple(-0.333333,-0.5,-0.166667,-0.433333,-0.6,-0.266667,0.866667,0,0,0,1.2,0,0,0,0.533333,0.115385,0.0833333,0.1875),  // T-Shape
                        std::make_tuple(0,-0.5,-0.166667,-0.433333,-0.6,-0.266667,0.866667,0,0,0,1.2,0,0,0,0.533333,0.5,0.0833333,0.1875),  // T-Shape
                        std::make_tuple(0,-0.166667,-0.166667,-0.433333,-0.6,-0.266667,0.866667,0,0,0,1.2,0,0,0,0.533333,0.5,0.361111,0.1875),  // T-Shape
                        std::make_tuple(0.333333,-0.166667,-0.166667,-0.433333,-0.6,-0.266667,0.866667,0,0,0,1.2,0,0,0,0.533333,0.884615,0.361111,0.1875),  // T-Shape
                        std::make_tuple(0.333333,0.166667,-0.166667,-0.433333,-0.6,-0.266667,0.866667,0,0,0,1.2,0,0,0,0.533333,0.884615,0.638889,0.1875),  // T-Shape
                        std::make_tuple(0,0.166667,-0.166667,-0.433333,-0.6,-0.266667,0.866667,0,0,0,1.2,0,0,0,0.533333,0.5,0.638889,0.1875),  // T-Shape
                        std::make_tuple(0,0.5,-0.166667,-0.433333,-0.6,-0.266667,0.866667,0,0,0,1.2,0,0,0,0.533333,0.5,0.916667,0.1875),  // T-Shape
                        std::make_tuple(-0.333333,0.5,-0.166667,-0.433333,-0.6,-0.266667,0.866667,0,0,0,1.2,0,0,0,0.533333,0.115385,0.916667,0.1875),  // T-Shape
                        std::make_tuple(-0.333333,0.166667,-0.166667,-0.433333,-0.6,-0.266667,0.866667,0,0,0,1.2,0,0,0,0.533333,0.115385,0.638889,0.1875),  // T-Shape
                        std::make_tuple(-0.333333,-0.166667,-0.166667,-0.433333,-0.6,-0.266667,0.866667,0,0,0,1.2,0,0,0,0.533333,0.115385,0.361111,0.1875),  // T-Shape
                        std::make_tuple(-0.333333,-0.5,0.166667,-0.433333,-0.6,-0.266667,0.866667,0,0,0,1.2,0,0,0,0.533333,0.115385,0.0833333,0.8125),  // T-Shape
                        std::make_tuple(0,-0.5,0.166667,-0.433333,-0.6,-0.266667,0.866667,0,0,0,1.2,0,0,0,0.533333,0.5,0.0833333,0.8125),  // T-Shape
                        std::make_tuple(0,-0.166667,0.166667,-0.433333,-0.6,-0.266667,0.866667,0,0,0,1.2,0,0,0,0.533333,0.5,0.361111,0.8125),  // T-Shape
                        std::make_tuple(0.333333,-0.166667,0.166667,-0.433333,-0.6,-0.266667,0.866667,0,0,0,1.2,0,0,0,0.533333,0.884615,0.361111,0.8125),  // T-Shape
                        std::make_tuple(0.333333,0.166667,0.166667,-0.433333,-0.6,-0.266667,0.866667,0,0,0,1.2,0,0,0,0.533333,0.884615,0.638889,0.8125),  // T-Shape
                        std::make_tuple(0,0.166667,0.166667,-0.433333,-0.6,-0.266667,0.866667,0,0,0,1.2,0,0,0,0.533333,0.5,0.638889,0.8125),  // T-Shape
                        std::make_tuple(0,0.5,0.166667,-0.433333,-0.6,-0.266667,0.866667,0,0,0,1.2,0,0,0,0.533333,0.5,0.916667,0.8125),  // T-Shape
                        std::make_tuple(-0.333333,0.5,0.166667,-0.433333,-0.6,-0.266667,0.866667,0,0,0,1.2,0,0,0,0.533333,0.115385,0.916667,0.8125),  // T-Shape
                        std::make_tuple(-0.333333,0.166667,0.166667,-0.433333,-0.6,-0.266667,0.866667,0,0,0,1.2,0,0,0,0.533333,0.115385,0.638889,0.8125),  // T-Shape
                        std::make_tuple(-0.333333,-0.166667,0.166667,-0.433333,-0.6,-0.266667,0.866667,0,0,0,1.2,0,0,0,0.533333,0.115385,0.361111,0.8125),  // T-Shape
                        std::make_tuple(-0.5,-0.5,-0.125,-0.6,-0.6,-0.225,1.2,0,0,0,1.2,0,0,0,0.45,0.0833333,0.0833333,0.222222),  // Torus
                        std::make_tuple(0.5,-0.5,-0.125,-0.6,-0.6,-0.225,1.2,0,0,0,1.2,0,0,0,0.45,0.916667,0.0833333,0.222222),  // Torus
                        std::make_tuple(0.5,0.5,-0.125,-0.6,-0.6,-0.225,1.2,0,0,0,1.2,0,0,0,0.45,0.916667,0.916667,0.222222),  // Torus
                        std::make_tuple(-0.5,0.5,-0.125,-0.6,-0.6,-0.225,1.2,0,0,0,1.2,0,0,0,0.45,0.0833333,0.916667,0.222222),  // Torus
                        std::make_tuple(-0.25,-0.25,-0.125,-0.6,-0.6,-0.225,1.2,0,0,0,1.2,0,0,0,0.45,0.291667,0.291667,0.222222),  // Torus
                        std::make_tuple(0.25,-0.25,-0.125,-0.6,-0.6,-0.225,1.2,0,0,0,1.2,0,0,0,0.45,0.708333,0.291667,0.222222),  // Torus
                        std::make_tuple(0.25,0.25,-0.125,-0.6,-0.6,-0.225,1.2,0,0,0,1.2,0,0,0,0.45,0.708333,0.708333,0.222222),  // Torus
                        std::make_tuple(-0.25,0.25,-0.125,-0.6,-0.6,-0.225,1.2,0,0,0,1.2,0,0,0,0.45,0.291667,0.708333,0.222222),  // Torus
                        std::make_tuple(-0.5,-0.5,0.125,-0.6,-0.6,-0.225,1.2,0,0,0,1.2,0,0,0,0.45,0.0833333,0.0833333,0.777778),  //Torus
                        std::make_tuple(0.5,-0.5,0.125,-0.6,-0.6,-0.225,1.2,0,0,0,1.2,0,0,0,0.45,0.916667,0.0833333,0.777778),  // Torus
                        std::make_tuple(0.5,0.5,0.125,-0.6,-0.6,-0.225,1.2,0,0,0,1.2,0,0,0,0.45,0.916667,0.916667,0.777778),  // Torus
                        std::make_tuple(-0.5,0.5,0.125,-0.6,-0.6,-0.225,1.2,0,0,0,1.2,0,0,0,0.45,0.0833333,0.916667,0.777778),  // Torus
                        std::make_tuple(-0.25,-0.25,0.125,-0.6,-0.6,-0.225,1.2,0,0,0,1.2,0,0,0,0.45,0.291667,0.291667,0.777778),  // Torus
                        std::make_tuple(0.25,-0.25,0.125,-0.6,-0.6,-0.225,1.2,0,0,0,1.2,0,0,0,0.45,0.708333,0.291667,0.777778),  // Torus
                        std::make_tuple(0.25,0.25,0.125,-0.6,-0.6,-0.225,1.2,0,0,0,1.2,0,0,0,0.45,0.708333,0.708333,0.777778),  // Torus
                        std::make_tuple(-0.25,0.25,0.125,-0.6,-0.6,-0.225,1.2,0,0,0,1.2,0,0,0,0.45,0.291667,0.708333,0.777778)  // Torus
));

TEST_P(FindLocalCoordinatesTestSuite, FindLocalCoordinatesTest) {
    double Xx, Xy, Xz, X0x, X0y, X0z, Sx, Sy, Sz, Tx, Ty, Tz, Ux, Uy, Uz, expectedS, expectedT, expectedU;
    std::tie(Xx, Xy, Xz, X0x, X0y, X0z, Sx, Sy, Sz, Tx, Ty, Tz, Ux, Uy, Uz, expectedS, expectedT, expectedU) = GetParam();
    glm::vec3 X(Xx, Xy, Xz);
    glm::vec3 X0(X0x, X0y, X0z);
    glm::vec3 S(Sx, Sy, Sz);
    glm::vec3 T(Tx, Ty, Tz);
    glm::vec3 U(Ux, Uy, Uz);
    glm::vec3 result = Application::find_local_coordinates(X, X0, S, T, U);
    EXPECT_NEAR(result.x, expectedS, 0.0001);
    EXPECT_NEAR(result.y, expectedT, 0.0001);
    EXPECT_NEAR(result.z, expectedU, 0.0001);
}

// ----------------------------------------------------------------------------
// FFDTest
// ----------------------------------------------------------------------------
class FFDTestSuite : public testing::TestWithParam<int> {};
INSTANTIATE_TEST_SUITE_P(FFDTest, FFDTestSuite, testing::Range(0, 15));

TEST_P(FFDTestSuite, FFDTest) {
    std::vector<float> params = CSVLoader::read_csv_row(csv_files / "generate_free_form_deformation.csv", GetParam());

    Application::ControlPoints control_points;
    control_points.deformed_positions;

    if (params[0] == 0) {
        control_points.name = "Tetrahedron";
    } else if (params[0] == 1) {
        control_points.name = "T-Shape";
    } else if (params[0] == 2) {
        control_points.name = "Torus";
    }

    control_points.distance = params[1];
    control_points.points_per_axis = (int)params[2];
    control_points.deformed_positions.setSize((int)control_points.distance);
    control_points.deformed_positions.clear();

    std::map<std::string, std::shared_ptr<Application::MeshWithGeometry>> original_meshes;
    std::map<std::string, std::shared_ptr<Application::MeshWithGeometry>> deformable_meshes;
    Application::create_original_meshes(original_meshes, deformable_meshes);
    Application::create_control_points(original_meshes, control_points);

    int index = 3;
    for (int z = 0; z < control_points.points_per_axis; z++) {
        for (int y = 0; y < control_points.points_per_axis; y++) {
            for (int x = 0; x < control_points.points_per_axis; x++) {
                glm::vec3& position = control_points.deformed_positions.at(x, y, z);
                position.x = params[index];
                position.y = params[index + 1];
                position.z = params[index + 2];
                index += 3;
            }
        }
    }

    Application::free_form_deformation(control_points, original_meshes[control_points.name]->mesh->vertices,
                                       deformable_meshes[control_points.name]->mesh->vertices);

    auto deformable_mesh_vertices = deformable_meshes[control_points.name]->mesh->vertices;
    auto it = deformable_mesh_vertices.begin();
    while (it != deformable_mesh_vertices.end()) {
        EXPECT_NEAR(it->position.x, params[index], 0.0001);
        EXPECT_NEAR(it->position.y, params[index + 1], 0.0001);
        EXPECT_NEAR(it->position.z, params[index + 2], 0.0001);
        index += 3;
        ++it;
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
