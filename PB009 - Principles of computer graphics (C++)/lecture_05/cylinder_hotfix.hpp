// ################################################################################
// Common Framework for Computer Graphics Courses at FI MUNI.
// 
// Copyright (c) Visitlab (https://visitlab.fi.muni.cz)
// All rights reserved.
// ################################################################################

#pragma once

#include "cylinder.inl"
#include "geometry_hotfix.hpp"

/** This is a workaround for PB009 lecture that should be integrated into the framework at the end of the semester. */
class CylinderHotfix : public GeometryHotfix {
    // ----------------------------------------------------------------------------
    // Constructors
    // ----------------------------------------------------------------------------
public:
    /**
     * Creates a @link Cylinder whose center is in (0,0,0), its height is 2 (y coordinates are from -1 to 1), and its radius
     * is 0.5 (x/z coordinates are from -0.5 to 0.5)
     */
    CylinderHotfix()
        : GeometryHotfix(GL_TRIANGLE_STRIP, 14, cylinder_vertices_count, cylinder_vertices, cylinder_indices_count, cylinder_indices, 
        DEFAULT_POSITION_LOC, DEFAULT_NORMAL_LOC, DEFAULT_TEX_COORD_LOC, DEFAULT_TANGENT_LOC, DEFAULT_BITANGENT_LOC, -1 /*no colors*/) { }
};
