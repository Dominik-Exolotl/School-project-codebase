// ################################################################################
// Common Framework for Computer Graphics Courses at FI MUNI.
// 
// Copyright (c) 2021-2022 Visitlab (https://visitlab.fi.muni.cz)
// All rights reserved.
// ################################################################################

#include "application.hpp"

/** 
 * This method receives two vectors a, b and returns a new vector that represents their sum.
 * <p>
 * Note that the glm::vec2 class has public members x, y that can be used to obtain the value of respective vector components.
 * 
 * @param a The first vector.
 * @param b The second vector.
 * 
 * @return The vector representing the sum of the two input vectors.
 */
glm::vec2 Application::add(glm::vec2 a, glm::vec2 b) { 
    return a+b; 
}

/** 
 * This method receives a vector and a scalar and returns a new vector that represents the result of the vector-scalar multiplication.
 * <p>
 * Note that the glm::vec2 class has public members x, y that can be used to obtain the value of the respective vector components.
 * 
 * @param vector The vector to use.
 * @param scalar The scalar to use.
 * 
 * @return The vector representing the results of the vector-scalar multiplication.
 */
glm::vec2 Application::mult_scalar(glm::vec2 vector, float scalar) { 
    return vector*scalar; 
}

/** 
 * This method computes the length (magnitude) of a vector.
 * <p>
 * Note that the glm::vec2 class has public members x, y that can be used to obtain the value of the respective vector components.
 * 
 * @param vector The vector for which the length will be computed.
 * 
 * @return The computed vector length.
 */
double Application::len(glm::vec2 vector) { 
    return glm::length(vector);
}
