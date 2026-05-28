// ################################################################################
// Common Framework for Computer Graphics Courses at FI MUNI.
//
// Copyright (c) Visitlab (https://visitlab.fi.muni.cz)
// All rights reserved.
// ################################################################################

#include "application.hpp"

/**
 * A method for computing the normal vector of a triangle.
 *
 * @param 	triangle	A list of three points in 3D space, representing a triangle.
 *
 * @return	A 3D vector, representing the normal vector.
 * 			
 * 			Note:    Ensure the correct orientation of the normal vector.
 * 			         The correct orientation is counterclockwise.
 * 			
 * 			Tips:    Use glm::cross to compute the cross product.
 * 			         Access triangle vertices using triangle[0], triangle[1], triangle[2].
 */
glm::vec3 Application::compute_triangle_normal(const std::vector<glm::vec3>& triangle) { 
    return glm::cross(triangle[1] - triangle[0], triangle[2] - triangle[1]);
}

static float to_line(glm::vec2 a, glm::vec2 b, float x, float y) {
    return (b.y - a.y) * (x - a.x) - (b.x - a.x) * (y - a.y);
}

static glm::vec4 transform(glm::vec3 point, const std::vector<glm::mat4> matrices) {
    glm::vec4 to_transform = glm::vec4(point, 1);
    for (int j = 0; j < matrices.size(); j++) {
        to_transform = matrices[j] * to_transform;
    }
    return to_transform;
}

static glm::vec3 ndc_transform(glm::vec3 point, const std::vector<glm::mat4> matrices) {
    glm::vec4 to_transform = transform(point, matrices);
    return glm::vec3(to_transform.x, to_transform.y, to_transform.z) / to_transform.w;
}


/**
 * Back face culling is a process that removes triangles when they face away from the camera. In modern GPUs, this
 * process is usually done after the projection of the triangle into the NDC space. The process utilizes the edge
 * function (remember Pineda's algorithm). Setup the edge function along one of the triangle edges and determine
 * weather the third point is on the right or left side.
 *
 * @param 	triangle		 	A list of three points in 3D space, representing a triangle in the world coordinates.
 * @param 	view_matrix		 	A 4x4 matrix of homogenous transformation, representing the position and orientation
 * 								of the view frustum.
 * @param 	projection_matrix	A 4x4 matrix of homogenous transformation, representing the shape of the view frustum.
 *
 * @return	True, if the triangle should be removed.
 * 			
 * 			Tips:    Access triangle vertices using triangle[0], triangle[1], triangle[2].
 *                   Think about how do you get into NDC space (projection matrix brings you only to clip space).
 */
bool Application::back_face_culling(const std::vector<glm::vec3>& triangle, const glm::mat4& view_matrix, const glm::mat4& projection_matrix) {
    std::vector<glm::vec3> transformed;
    std::vector<glm::mat4> transformations;
    transformations.push_back(view_matrix);
    transformations.push_back(projection_matrix);
    for (int i = 0; i < 3; i++) {
        transformed.push_back(ndc_transform(triangle[i], transformations));
    }
    return to_line(glm::vec2(transformed[0].x, transformed[0].y), glm::vec2(transformed[1].x, transformed[1].y), transformed[2].x, transformed[2].y) > 0;
}

/**
 * A helper method that computes the axis-aligned bounding box (AABB) of a triangle.
 *
 * @param 	triangles	A list of triangles. Each triangle is represented as a vector three points in 3D space.
 *
 * @return	A pair of points, which represent the minimum and maximum points of the axis-aligned bounding box, respectively.
 * 			
 * 			Note:    The first point of the pair should be the minimum coordinate, and the second point should be the
 * 			maximum.  
 * 			
 * 			Tips:    You can use the glm::min and glm::max functions.
 *                   You can iterate over the triangles -> for (const std::vector<glm::vec3>& triangle : triangles)
 * 			         Access the triangle vertices using triangle[0], triangle[1], triangle[2].
 * 			         To access or set the x coordinate of the first point, use: bounding_box.first.x (similarly for other coordinates or the second point).
 */
std::pair<glm::vec3, glm::vec3> Application::bounding_box(const std::vector<std::vector<glm::vec3>>& triangles) {
    glm::vec3 maximum = triangles[0][0];
    glm::vec3 minimum = triangles[0][0];
    for (std::vector triangle : triangles) {
        for (int i = 0; i < 3; i++) {
            maximum = glm::vec3(glm::max(maximum.x, triangle[i].x), glm::max(maximum.y, triangle[i].y), glm::max(maximum.z, triangle[i].z));
            minimum = glm::vec3(glm::min(minimum.x, triangle[i].x), glm::min(minimum.y, triangle[i].y), glm::min(minimum.z, triangle[i].z));
        }
    }
    return std::pair<glm::vec3, glm::vec3>(minimum, maximum);
}

/**
 * Frustum culling is a process that removes objects (bunnies in our case) that are certainly outside the visible
 * field. The bunny is removed only if its bounding box is entirely on one side of the frustum. In other words,
 * there will be cases when the bounding box will be outside the frustum but it will still be accepted (green), see
 * the lecture (or test case #15) for details.
 *
 * @param 	bounding_box	 	A bounding box computed in @link bounding_box method (in local space of the bunny
 * 								model).
 * @param 	model_matrix	 	A 4x4 matrix of homogenous transformation, used to transform a bunny model into the world space.
 * @param 	view_matrix		 	A 4x4 matrix of homogenous transformation, representing the position and orientation
 * 								of the view frustum.
 * @param 	projection_matrix	A 4x4 matrix of homogenous transformation, representing the shape of the view frustum.
 *
 * @return	True, when the object should be removed.
 * 			Note: If all corners of the bounding box are outside of the frustum, but the bounding box still
 * 			intersects the frustum, the bunny should not be removed. Also, remember that the bounding box is axis-
 * 			aligned only in local space of the model, and not in the world space.
 * 			What more, it is no longer a box in NDC.
 * 			
 * 			Tips:    Remember that bounding_box returns vec3 but the view_matrix and projection_matrix are 4x4. To make the vec4
 * 			         from vec3, simply use glm:vec4(bb.first, w).
 */
bool Application::frustum_culling(const std::pair<glm::vec3, glm::vec3>& bounding_box, const glm::mat4& model_matrix, const glm::mat4& view_matrix,
                                  const glm::mat4& projection_matrix) {
    int positionBits = 0;
    std::vector<glm::mat4> transformations;
    transformations.push_back(model_matrix);
    transformations.push_back(view_matrix);
    transformations.push_back(projection_matrix);
    for (int i = 0; i < 8; i++) {
        glm::vec4 transformed = transform(
                                    glm::vec3(
                                            i & 1 ? bounding_box.first.x : bounding_box.second.x,
                                            (i >> 1) & 1 ? bounding_box.first.y : bounding_box.second.y,
                                            (i >> 2) & 1 ? bounding_box.first.z : bounding_box.second.z),
                                    transformations);
        float clip_val = transformed.w;
        positionBits = positionBits | (transformed.x <= clip_val) << 5 | (transformed.x >= -clip_val) << 4 | (transformed.y <= clip_val) << 3 | (transformed.y >= -clip_val) << 2 |
                            (transformed.z <= clip_val) << 1 | (transformed.z >= -clip_val);
        if (positionBits == 0b111111) {
            return false;
        }

    }
    return true;
}
