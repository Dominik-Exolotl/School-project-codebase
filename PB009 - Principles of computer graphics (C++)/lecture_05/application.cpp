// ################################################################################
// Common Framework for Computer Graphics Courses at FI MUNI.
//
// Copyright (c) Visitlab (https://visitlab.fi.muni.cz)
// All rights reserved.
// ################################################################################

#include "application.hpp"

glm::vec3 hadamard_schur(glm::vec3 u, glm::vec3 v) {
    return glm::vec3(u.x * v.x, u.y * v.y, u.z * v.z);
}

/**
 * Implementation of the Phong lighting model computed in object vertices.
 * You will implement the light model using ambient, diffuse, and specular components.
 * Please make sure that you are implementing the original Phong model and not the Blinn-Phong model, as the results can be slightly different and the tests may fail.
 *
 * @param ka An ambient coefficient pre-multiplied with light intensity (marked in slides as Ia).
 * @param kd A diffuse coefficient.
 * @param ks A specular coefficient.
 * @param N A unit surface normal.
 * @param V A unit view vector pointing to the camera.
 * @param h A specular exponent.
 * @param lights A vector of pairs. In each pair, the first component is a vector pointing to the light (in slides marked as L).
 *               The second component is a vector containing the light's color.
 *
 * Note: Instead of having n - the number of lights as a separate input (as in slides), you get a vector of all lights.
 *       You can access the number of lights using lights.size().
 *
 * Useful functions:
 * glm::dot(v1, v2) - computes the dot product of two vectors
 * glm::min(a, b) - computes the minimum of two values
 * glm::max(a, b) - computes the maximum of two values
 * glm::pow(x, y) - computes x^y (x power y)
 * Color(float r, float g, float b) - accepts colors in range 0.0 - 1.0.
 * lights.size() - retrieves the number of lights
 * lights[i].first - retrieves the vector pointing to the light for light number 'i'
 * lights[i].second - retrieves vector containing the light's color for light number 'i'
 *
 * @return The resulting color for given vertex.
 */
Color Application::phong_lighting_model(glm::vec3 ka, glm::vec3 kd, glm::vec3 ks, float h, glm::vec3 N, glm::vec3 V,
    std::vector<std::pair<glm::vec3, glm::vec3>> lights) {
    glm::vec3 result = ka;
    for (std::pair<glm::vec3, glm::vec3> light : lights) {
        if (glm::dot(N, light.first) <= 0) {
            continue;
        }
        result += (light.second * kd) * glm::dot(N, light.first);
        glm::vec3 Ri = 2 * glm::dot(N, light.first) * N - light.first;
        if (glm::dot(Ri, V) > 0){
            result += (light.second * ks) * glm::pow(glm::dot(Ri, V), h);
        }
    }
    return Color(result.x, result.y, result.z, 1);
}

/**
 * Generates a simple black and white checkboard texture with specified pattern size.
 * The patern should be generated in the texture provided as an argument starting with a 
 * black square in the bottom left corner (where 0,0 is in OpenGL textures).
 * See the interactive syllabi in IS for the image of the patern you need to generate.
 * 
 * Usefull methods:
 * texture.get_width() - returns the width of the texture
 * texture.get_height() - returns the height of the texture
 * Color::BLACK - a constant representing black color
 * Color::WHITE - a constant representing white color
 * texture.set_pixel_color(x, y, color) - sets the color of the pixel at position x, y
 *
 * @param pattern_size The size of a single rectangle on the checkboard (in pixels).
 */
void Application::generate_checkboard(Texture_3_3& texture, int pattern_size) {
    for (int i = 0; i < texture.get_width(); i++) {
        for (int j = 0; j < texture.get_height(); j++) {
            texture.set_pixel_color(i, j, (i / pattern_size) % 2 == (j / pattern_size) % 2 ? Color::BLACK : Color::WHITE);
        }
    }
}

/**
 * This function computes the UV coordinates at a vertex assuming plannar mapping in XY plane.
 * Assume that all objects are in range [-1, 1] in all dimensions.
 *
 * @param vertex A point in space.
 *
 * @return The UV for the specified vertex.
 */
glm::vec2 Application::planar_mapping(glm::vec3 vertex) { 
    return glm::vec2((vertex.x + 1) / 2, (vertex.y + 1) / 2); 
}

/**
 * This function computes the UV coordinates at a vertex assuming cylindrical mapping.
 * Assume that all objects are in range [-1, 1] in all dimensions.
 * 
 * Useful functions:
 * glm::length(v) - computes the length of a vector
 * std::acos() - computes the arccosine of a value
 * std::atan2() - computes the arctangent of a value
 * M_PI - a constant representing PI
 * Color(float r, float g, float b) - accepts colors in range 0.0 - 1.0.
 *
 * @param vertex A point in space.
 * @param start A boolean indicating whether the vertex is the starting vertex on the seam.
 * @param end A boolean indicating whether the vertex is the ending vertex on the seam.
 *
 * @return The UV for the specified vertex. Note that you are supposed to return u=0 for the 
 *         starting vertex and u=1 for the ending vertex. You are also expected to return u=0, v=0 
 *         for vertices for which the atan2 function is not defined.
 */
glm::vec2 Application::cylindrical_mapping(glm::vec3 vertex, bool start, bool end) { 
    if (vertex.x == 0 && vertex.z == 0) {
        return glm::vec2(0, 0);
    }
    float u = start ? 0 : (end ? 1 : (atan2(vertex.z, vertex.x) + glm::pi<float>()) / (2 * glm::pi<float>()));
    return glm::vec2(u, (vertex.y + 1) / 2);
}

/**
 * This function computes the UV coordinates at a vertex assuming spherical mapping.
 * Assume that all objects are in the range [-1, 1] in all dimensions.
 *
 * Useful functions:
 * x % y - performs modulo operation between x and y (note that bot x and y has to be integers)
 * glm::length(v) - computes the length of a vector
 * std::acos() - computes the arccosine of a value
 * std::atan2() - computes the arctangent of a value
 * M_PI - a constant representing PI
 * Color(float r, float g, float b) - accepts colors in the range 0.0 - 1.0.
 *
 * @param vertex A point in space.
 * @param start A boolean indicating whether the vertex is the starting vertex on the seam.
 * @param end A boolean indicating whether the vertex is the ending vertex on the seam.
 *
 * @return The UV for the specified vertex. Note that you are supposed to return u=0 for the 
 *         starting vertex and u=1 for the ending vertex. You are also expected to return u=0, v=0 
 *         for vertices for which the atan2 function is not defined.
 */
glm::vec2 Application::spherical_mapping(glm::vec3 vertex, bool start, bool end) {
    float r = glm::sqrt(glm::pow2(vertex.x) + glm::pow2(vertex.y) + glm::pow2(vertex.z));
    float v = acos(vertex.y / r);
    if (vertex.x == 0 && vertex.z == 0 || v == 0 || v == glm::pi<float>()) {
        return glm::vec2(0, 0);
    }
    float u = start ? 0 : (end ? 1 : (atan2(vertex.z, vertex.x) + glm::pi<float>()) / (2 * glm::pi<float>()));
    return glm::vec2(u, v / glm::pi<float>());
}
