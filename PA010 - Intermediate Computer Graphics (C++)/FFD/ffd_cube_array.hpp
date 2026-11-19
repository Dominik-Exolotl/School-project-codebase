// ################################################################################
// Common Framework for Computer Graphics Courses at FI MUNI.
//
// Copyright (c) Visitlab (https://visitlab.fi.muni.cz)
// All rights reserved.
// ################################################################################

#pragma once
#include "glm/glm.hpp"
#include <stdexcept>
#include <vector>

/*
 * Class for representing a 3D array of elements. Allows easy access to elements using 3D coordinates.
 */
class Ffd_cube_array {
public:
    /**
     * Constructor for creating an instance of Ffd_cube_array.
     *
     * @param size The size of the 3D array.
     */
    Ffd_cube_array(int size)
        : size(size) {
    }

    /**
     * A method for accessing the element at specific index.
     *
     * @param i Index of the lattice element in S direction.
     * @param j Index of the lattice element in T direction.
     * @param k Index of the lattice element in U direction.
     * @return The lattice element at position i, j, k.
     */
    glm::vec3& at(int i, int j, int k) {
        const int index = i + size * (j + size * k);
        if (isInside(i, j, k) && index < data.size()) {
            return data[index];
        }
        throw std::out_of_range("Index out of range.");
    }

    /**
     * Checks if the given indices are inside the 3D array.
     *
     * @param i Index of the lattice element in S direction.
     * @param j Index of the lattice element in T direction.
     * @param k Index of the lattice element in U direction.
     * @return True if the indices are inside the 3D array, false otherwise.
     */
    int isInside(int i, int j, int k) const {
        return i < size && j < size && k < size && i >= 0 && j >= 0 && k >= 0;
    }

    /**
     * Gets the size of the 3D array.
     *
     * @return The size of the 3D array.
     */
    int getSize() const { return size; }

    /**
     * Sets the size of the 3D array.
     *
     * @param size The new size of the 3D array.
     */
    void setSize(int size) { this->size = size; }

    /**
     * Adds a new element to the 3D array.
     *
     * @param value The value to be added.
     */
    void pushBack(const glm::vec3& value) { data.push_back(value); }

    /**
     * Clears all elements from the 3D array.
     */
    void clear() { data.clear(); }

    /**
     * Finds the lowest coordinates of all elements in the 3D array.
     * Works only for T equal to glm::vec3.
     *
     * @return The lowest coordinates of all elements in the 3D array.
     */
    glm::vec3 getMinCoords() {
        glm::vec3 minCoords = data.front();
        for (glm::vec3& vertex : data) {
            minCoords.x = std::min(minCoords.x, vertex.x);
            minCoords.y = std::min(minCoords.y, vertex.y);
            minCoords.z = std::min(minCoords.z, vertex.z);
        }
        return minCoords;
    }

    /**
     * Finds the highest coordinates of all elements in the 3D array.
     * Works only for T equal to glm::vec3.
     *
     * @return The highest coordinates of all elements in the 3D array.
     */
    glm::vec3 getMaxCoords() {
        glm::vec3 maxCoords = data.front();
        for (glm::vec3& vertex : data) {
            maxCoords.x = std::max(maxCoords.x, vertex.x);
            maxCoords.y = std::max(maxCoords.y, vertex.y);
            maxCoords.z = std::max(maxCoords.z, vertex.z);
        }
        return maxCoords;
    }

private:
    int size;
    std::vector<glm::vec3> data;
};
