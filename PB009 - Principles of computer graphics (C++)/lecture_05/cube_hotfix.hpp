// ################################################################################
// Common Framework for Computer Graphics Courses at FI MUNI.
//
// Copyright (c) Visitlab (https://visitlab.fi.muni.cz)
// All rights reserved.
// ################################################################################

#pragma once

#include "cube.inl"
#include "glm/mat4x4.hpp"
#include "geometry_hotfix.hpp"

/** This is a workaround for PB009 lecture that should be integrated into the framework at the end of the semester. */
class CubeHotfix : public GeometryHotfix {
    // ----------------------------------------------------------------------------
    // Constructors
    // ----------------------------------------------------------------------------
  public:
    /**
     * Creates a @link Cube whose center is in (0,0,0) and the length of its side is 2 units (positions of its vertices are
     * from -1 to 1).
     */
   CubeHotfix() : GeometryHotfix(
       GL_TRIANGLES, 14, cube_vertices_count, cube_vertices, cube_indices_count, cube_indices,
       DEFAULT_POSITION_LOC, DEFAULT_NORMAL_LOC, DEFAULT_TEX_COORD_LOC, DEFAULT_TANGENT_LOC, DEFAULT_BITANGENT_LOC, -1 /*no colors*/) {}
};
