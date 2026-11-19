// ################################################################################
// Common Framework for Computer Graphics Courses at FI MUNI.
// 
// Copyright (c) Visitlab (https://visitlab.fi.muni.cz)
// All rights reserved.
// ################################################################################

#include "application.hpp"

/**
 * This method should compute the binomial coefficient "n choose k". 
 * Note that you should also handle the cases when k < 0 or k > n (in both cases, return 0).
 *
 * @param n The upper index in the binomial coefficient.
 * @param k The lower index in the binomial coefficient.
 * @return The binomial coefficient "n choose k".
 */
int Application::binomial_coefficient(int n, int k) {
    if (k > n || k < 0) {
        return 0;
    }
    long larger = k > (n / 2) ? k : n - k;
    long smaller = k <= (n / 2) ? k : n - k;
    unsigned long long upper_coeff = 1;
    int i = larger + 1;
    while (i <= n) {
        upper_coeff *= i;
        i++;
    }
    return upper_coeff / glm::factorial(smaller);
}

/**
 * This method computes the value of the k-th Bernstein basis function of degree n for parameter u: B_k,n(u).
 * The method represents the univariate polynomial of variable u.
 * 
 * HINT: The function std::pow(base, exp) computes the value of base raised to the power exp.
 * HINT: Use binomial_coefficient(n, k) to compute the binomial coefficient.
 *
 * @param k The index of the Bernstein polynomial.
 * @param n The degree of the Bernstein polynomial.
 * @param u The parameter of the Bernstein polynomial (one of the local coordinates of the vertex within the lattice).
 * @return The value of the univariate Bernstein basis function.
 */
double Application::bernstein_basis(int k, int n, double u) {
    return ((double) binomial_coefficient(n, k)) * std::pow(u, k) * std::pow(1 - u, n - k); // no edge case, binom will be zero if so, lazy evaluation handles it
}

/**
 * This method should compute the local coordinates of the given vertex within the lattice (before lattice transformation).
 * Your task is to find the local coordinates (s,t,u) of the given vertex X within the lattice.
 * Return the coordinates as glm::vec3(s,t,u).
 * 
 * HINT: The function glm::dot(glm::vec3 a, glm::vec3 b) computes the dot product between vectors a and b.
 * HINT: The function glm::cross(glm::vec3 a, glm::vec3 b) computes the cross product between vectors a and b.
 *
 * @param X The global coordinates of the transformed vertex.
 * @param X0 The global coordinates of the lattice origin.
 * @param S The vector of the S axis of the lattice.
 * @param T The vector of the T axis of the lattice.
 * @param U The vector of the U axis of the lattice.
 * @return The local coordinates of the point X within the lattice.
 */
glm::vec3 Application::find_local_coordinates(const glm::vec3& X, const glm::vec3& X0, const glm::vec3& S, const glm::vec3& T, const glm::vec3& U) {
    double s = glm::dot(glm::cross(T, U), X - X0) / glm::dot(glm::cross(T, U), S);
    double t = glm::dot(glm::cross(S, U), X - X0) / glm::dot(glm::cross(S, U), T);
    double u = glm::dot(glm::cross(S, T), X - X0) / glm::dot(glm::cross(S, T), U);

    return glm::vec3(s, t, u);
    // return X0 + s * S + t * T + u * U;

    // return glm::vec3(0,0,0); // <- replace this with your implementation
}

/**
 * This method should compute the transformed positions of object vertices.
 * Your task is to iterate over all mesh vertices (provided in the list original_mesh_vertices),
 * calculate their deformed positions, and update the corresponding vertex position in the list deformable_mesh_vertices.
 * 
 * HINTS:
 * - You will need to find the lattice origin (the control point with the lowest x, y, z coordinates).
 * - You will need to find the lattice vectors S, T, U. In this particular case, the lattice is always 
 *   aligned with the global X, Y, Z axes. Thus, vector S is in the x direction, and its size should 
 *   be the size of the lattice in this direction. 
 * - Working with the lattice control points:
 *      - To get the number of control points in one direction of the lattice, use 'control_points.points_per_axis' (of type int).
 *      - To access the lattice point positions before transformation, use 'control_points.original_positions' (of type Ffd_cube_array).
 *      - To access the lattice point positions after transformation, use 'control_points.deformed_positions' (of type Ffd_cube_array).
 *      - The class Ffd_cube_array has several useful functions:
 *              - getMinCoords() returns the glm::vec3 with the lowest control point coordinates. 
 *              - getMaxCoords() returns the glm::vec3 with the highest control point coordinates.
 *              - at(int i, int j, int k) returns the glm::vec3 of the lattice point at the indices (i, j, k). 
 * 
 * - To update the vertex position, use vertex.position = new_position; where vertex is a currently processed 
 *   vertex from the deformable_mesh_vertices and new_position is a glm::vec3(x,y,z) with the new position to be set.
 * 
 * - To iterate over the vertices in the lists, you can use the following code:
 *   auto it_new = deformable_mesh_vertices.begin();
 *   auto it_original = original_mesh_vertices.begin();
 *   while (it_new != deformable_mesh_vertices.end() && it_original != original_mesh_vertices.end()) {
 *      Vertex& vertex_new = *it_new; 
 *      Vertex& vertex_original = *it_original;
 *      ++it_new;
        ++it_original;
 *   }
 *
 * @param control_points The control points of the lattice.
 * @param original_mesh_vertices The list of the mesh vertices before transformation.
 * @param deformable_mesh_vertices The list of the mesh vertices of the transformed mesh.
 */
void Application::free_form_deformation(ControlPoints& control_points, std::list<Vertex>& original_mesh_vertices, std::list<Vertex>& deformable_mesh_vertices) {

    // Your code for computing latice origin and S,T,U vectors goes here...

    int lmn = control_points.points_per_axis;
    glm::vec3 X00 = control_points.original_positions.at(0, 0, 0);
    glm::vec3 S0 = control_points.original_positions.at(lmn - 1, 0, 0) - X00;
    glm::vec3 T0 = control_points.original_positions.at(0, lmn - 1, 0) - X00;
    glm::vec3 U0 = control_points.original_positions.at(0, 0, lmn - 1) - X00;

    auto it_new = deformable_mesh_vertices.begin();
    auto it_original = original_mesh_vertices.begin();

    while (it_new != deformable_mesh_vertices.end() && it_original != original_mesh_vertices.end()) {
        Vertex& vertex_new = *it_new;
        Vertex& vertex_original = *it_original;

        // The rest of your code goes here...

        
        auto stu = find_local_coordinates(vertex_original.position, X00, S0, T0, U0);
        glm::vec3 sum_i = glm::vec3(0, 0, 0);
        for (int i = 0; i < lmn; i++) {
            glm::vec3 sum_j = glm::vec3(0, 0, 0);
            for (int j = 0; j < lmn; j++) {
                glm::vec3 sum_k = glm::vec3(0, 0, 0);
                for (int k = 0; k < lmn; k++) {
                    sum_k += bernstein_basis(k, lmn-1, stu.z) * control_points.deformed_positions.at(i, j, k);
                }
                sum_j += bernstein_basis(j, lmn-1, stu.y) * sum_k;
            }
            sum_i += bernstein_basis(i, lmn-1, stu.x) * sum_j;
        }
        vertex_new.position = sum_i;
        

        ++it_new;
        ++it_original;
    }
}

