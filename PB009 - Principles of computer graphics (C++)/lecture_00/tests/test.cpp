// ###############################################################################
// Common Framework for Computer Graphics Courses at FI MUNI.
//
// Copyright (c) 2021-2022 Visitlab (https://visitlab.fi.muni.cz)
// All rights reserved.
// ################################################################################

#include "../application.hpp"
#include <gtest/gtest.h>

TEST(Lecture00Test, TestAdd) {
    const glm::vec2 v0(0, 0);
    const glm::vec2 v1(3, 4);
    const glm::vec2 v2(-3, -4);

    EXPECT_EQ(Application::add(v0, v0), v0) << "Adding two zero vectors together results in the zero vector.";
    EXPECT_EQ(Application::add(v0, v1), v1) << "Adding the zero vector to vector 'v' results in vector 'v'.";
    EXPECT_EQ(Application::add(v1, v2), v0) << "Adding two opposite vectors with equal magnitude results in the zero vector.";
}

TEST(Lecture00Test, TestMultiplyScalar) {
    const glm::vec2 v0(0, 0);
    const glm::vec2 v1(3, 4);
    const glm::vec2 v2(-3, -4);

    EXPECT_EQ(Application::mult_scalar(v0, 1), v0) << "Multiplying a zero vector results in the zero vector.";
    EXPECT_EQ(Application::mult_scalar(v1, 0), v0) << "Multiplying by 0 gives the zero vector.";
    EXPECT_EQ(Application::mult_scalar(v1, 1), v1) << "Multiplying by 1 does not change a vector.";
    EXPECT_EQ(Application::mult_scalar(v1, 2), glm::vec2(6, 8));
    EXPECT_EQ(Application::mult_scalar(v2, -1), v1) << "Multiplying by -1 gives the additive inverse.";
}

TEST(Lecture00Test, TestMagnitude) {
    const glm::vec2 v0(0, 0);
    const glm::vec2 v1(3, 4);
    const glm::vec2 v2(3, -4);

    EXPECT_EQ(Application::len(v0), 0) << "Magnitude of the zero vector is 0.";
    EXPECT_EQ(Application::len(v1), 5);
    EXPECT_EQ(Application::len(v2), 5) << "Magnitude is always positive or zero.";
}

int main(int argc, char** argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
