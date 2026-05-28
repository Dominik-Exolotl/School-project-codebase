// ################################################################################
// Common Framework for Computer Graphics Courses at FI MUNI.
//
// Copyright (c) Visitlab (https://visitlab.fi.muni.cz)
// All rights reserved.
// ################################################################################

#pragma once

#include "geometry_base.hpp"
#include "glad/glad.h"
#include <filesystem>
#include <vector>

/**
 * The implementation of the Geometry_Base class providing the
 *
 * @author	<a href="mailto:jan.byska@gmail.com">Jan Byška</a>
 * @author	<a href="mailto:matus.talcik@gmail.com">Matúš Talčík</a>
 *
 * TODO: Merge into the framework at the end of the semester.
 */
class GeometryHotfix : public Geometry_Base {

    // ----------------------------------------------------------------------------
    // Constructors
    // ----------------------------------------------------------------------------
  public:
    /** Creates a new empty @link GeometryHotfix object. */
    GeometryHotfix() : Geometry_Base(GL_POINTS, 0, 0, 0) {}

    /**
     * Creates a @link GeometryHotfix object.
     * @param   mode                The mode that will be used for rendering the geometry.
     * @param   elements_per_vertex The number of float values stored in the buffer for each vertex.
     * @param 	vertices_count	    The number of vertices that the created geometry will have.
     * @param 	vertices	        The actual geometry vertices.
     * @param 	indices_count 	    The number of indices wihing the geometry.
     * @param 	indices		        The actual indices.
     * @param 	position_loc  	    The location of position vertex attribute for the VAO (use -1 if not necessary).
     * @param 	normal_loc	        The location of normal vertex attribute for the VAO (use -1 if not necessary).
     * @param 	tex_coord_loc 	    The location of texture coordinates vertex attribute for the VAO (use -1 if not necessary).
     * @param 	tangent_loc   	    The location of tangent vertex attribute for the VAO (use -1 if not necessary).
     * @param 	bitangent_loc 	    The location of bitangent vertex attribute for the VAO (use -1 if not necessary).
     * @param 	color_loc	 	    The location of color vertex attribute for the VAO (use -1 if not necessary).
     */
    GeometryHotfix(GLenum mode, int elements_per_vertex, int vertices_count, const float* vertices, int indices_count,
                   const uint32_t* indices, GLint position_loc = DEFAULT_POSITION_LOC, GLint normal_loc = DEFAULT_NORMAL_LOC,
                   GLint tex_coord_loc = DEFAULT_TEX_COORD_LOC, GLint tangent_loc = DEFAULT_TANGENT_LOC,
                   GLint bitangent_loc = DEFAULT_BITANGENT_LOC, GLint color_loc = DEFAULT_COLOR_LOC)
        : Geometry_Base(mode, elements_per_vertex, vertices_count, indices_count, position_loc, normal_loc, tex_coord_loc, tangent_loc,
                        bitangent_loc, color_loc) {

        // Creates a single buffer for vertex data.
        glGenBuffers(1, &vertex_buffer);
        glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer);
        glBufferData(GL_ARRAY_BUFFER, vertex_buffer_size, vertices, GL_DYNAMIC_DRAW);
        glBindBuffer(GL_ARRAY_BUFFER, 0);

        init_vao();

        if (indices && indices_count > 0) {
            glBindVertexArray(vao); // Binds VAO

            // Creates a buffer for indices.
            glGenBuffers(1, &index_buffer);
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, index_buffer);
            glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices_count * sizeof(uint32_t), indices, GL_DYNAMIC_DRAW);

            glBindVertexArray(0); // Unbinds VAO
        }
    }

    /**
     * Creates a @link GeometryHotfix object.
     *
     * @param 	mode					The mode that will be used for rendering the geometry.
     * @param 	elements_per_vertex 	The elements per vertex.
     * @param 	interleaved_vertices	The interleaved buffer with vertex data.
     * @param 	indices					The actual indices.
     * @param 	position_loc			The location of position vertex attribute for the VAO (use -1 if not necessary).
     * @param 	normal_loc				The location of normal vertex attribute for the VAO (use -1 if not necessary).
     * @param 	tex_coord_loc			The location of texture coordinates vertex attribute for the VAO (use -1 if not	necessary).
     * @param 	tangent_loc				The location of tangent vertex attribute for the VAO (use -1 if not necessary).
     * @param 	bitangent_loc			The location of bitangent vertex attribute for the VAO (use -1 if not necessary).
     * @param 	color_loc	 	        The location of color vertex attribute for the VAO (use -1 if not necessary).
     */
    GeometryHotfix(GLenum mode, int elements_per_vertex, std::vector<float> interleaved_vertices, std::vector<uint32_t> indices = {},
                   GLint position_loc = DEFAULT_POSITION_LOC, GLint normal_loc = DEFAULT_NORMAL_LOC,
                   GLint tex_coord_loc = DEFAULT_TEX_COORD_LOC, GLint tangent_loc = DEFAULT_TANGENT_LOC,
                   GLint bitangent_loc = DEFAULT_BITANGENT_LOC, GLint color_loc = DEFAULT_COLOR_LOC)
    : GeometryHotfix(mode, elements_per_vertex, static_cast<int>(interleaved_vertices.size()), interleaved_vertices.data(),
               static_cast<int>(indices.size()), indices.data(), position_loc, normal_loc, tex_coord_loc, tangent_loc,
               bitangent_loc, color_loc) {}

    /**
     * Creates a @link GeometryHotfix object.
     *
     * @param 	mode		 	The mode that will be used for rendering the geometry.
     * @param 	positions	 	The the list vertex positions.
     * @param 	normals		 	The list of normals for each vertex.
     * @param 	colors		 	The list of colors for each vertex.
     * @param 	tex_coords   	The list of texture coordinates for each vertex.
     * @param 	tangents	 	The list of tangents for each vertex.
     * @param 	bitangents   	The list of bitangents for each vertex.
     * @param 	indices		 	The list of indices.
     * @param 	position_loc 	The location of position vertex attribute for the VAO (use -1 if not necessary).
     * @param 	normal_loc   	The location of normal vertex attribute for the VAO (use -1 if not necessary).
     * @param 	tex_coord_loc	The location of texture coordinates vertex attribute for the VAO (use -1 if not
     * 							necessary).
     * @param 	tangent_loc  	The location of tangent vertex attribute for the VAO (use -1 if not necessary).
     * @param 	bitangent_loc	The location of bitangent vertex attribute for the VAO (use -1 if not necessary).
     * @param 	color_loc	 	The location of color vertex attribute for the VAO (use -1 if not necessary).
     */
    GeometryHotfix(GLenum mode, std::vector<float> positions, std::vector<uint32_t> indices, std::vector<float> normals = {},
                   std::vector<float> colors = {}, std::vector<float> tex_coords = {}, std::vector<float> tangents = {},
                   std::vector<float> bitangents = {}, GLint position_loc = DEFAULT_POSITION_LOC, GLint normal_loc = DEFAULT_NORMAL_LOC,
                   GLint tex_coord_loc = DEFAULT_TEX_COORD_LOC, GLint tangent_loc = DEFAULT_TANGENT_LOC,
                   GLint bitangent_loc = DEFAULT_BITANGENT_LOC, GLint color_loc = DEFAULT_COLOR_LOC)
        : Geometry_Base(mode, positions, indices, normals, colors, tex_coords, tangents, bitangents, position_loc, normal_loc,
                        tex_coord_loc, tangent_loc, bitangent_loc, color_loc) {

        // Creates a single buffer for vertex data.
        glGenBuffers(1, &vertex_buffer);
        glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer);
        glBufferData(GL_ARRAY_BUFFER, vertex_buffer_size, interleaved_vertices.data(), GL_DYNAMIC_DRAW);
        glBindBuffer(GL_ARRAY_BUFFER, 0);

        init_vao();

        // Creates a buffer for indices if requested.
        if (!indices.empty()) {
            glBindVertexArray(vao); // Binds VAO

            glGenBuffers(1, &index_buffer);
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, index_buffer);
            glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(uint32_t), indices.data(), GL_DYNAMIC_DRAW);

            glBindVertexArray(0); // Unbinds VAO
        }
    }

    /**
     * Creates a new @link GeometryHotfix object from another geometry performing a deep copy.
     *
     * @param 	other	The other geometry.
     */
    GeometryHotfix(const GeometryHotfix& other) : Geometry_Base(other) {
        // Creates a single buffer for vertex data.
        glGenBuffers(1, &vertex_buffer);
        glBindBuffer(GL_COPY_READ_BUFFER, other.vertex_buffer);
        glBindBuffer(GL_COPY_WRITE_BUFFER, vertex_buffer);
        glBufferData(GL_COPY_WRITE_BUFFER, vertex_buffer_size, nullptr, GL_DYNAMIC_DRAW);
        glCopyBufferSubData(GL_COPY_READ_BUFFER, GL_COPY_WRITE_BUFFER, 0, 0, vertex_buffer_size);

        glGenBuffers(1, &index_buffer);
        glBindBuffer(GL_COPY_READ_BUFFER, other.index_buffer);
        glBindBuffer(GL_COPY_WRITE_BUFFER, index_buffer);
        glBufferData(GL_COPY_WRITE_BUFFER, draw_elements_count * sizeof(uint32_t), nullptr, GL_DYNAMIC_DRAW);
        glCopyBufferSubData(GL_COPY_READ_BUFFER, GL_COPY_WRITE_BUFFER, 0, 0, draw_elements_count * sizeof(uint32_t));

        init_vao();

        // Sets the mode and the number of vertices to draw.
        if (mode != GL_PATCHES) {
            // TODO not sure this is correct
            glBindVertexArray(vao);
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, index_buffer);
            glBindVertexArray(0);
        }
    }

    /**
     * Move constructor swapping the two geometries.
     *
     * @param 	other	The other geometry.
     */
    GeometryHotfix(GeometryHotfix&& other) : GeometryHotfix() { swap_fields(*this, other); };

    /**
     * Destroys this @link GeometryHotfix.
     */
    virtual ~GeometryHotfix() {
        glDeleteBuffers(1, &vertex_buffer);
        glDeleteBuffers(1, &index_buffer);
        glDeleteVertexArrays(1, &vao);
    }

    /**
     * Loads a geometry from a file.
     *
     * @param 	file_path	   	The file name.
     * @param 	center_vertices	A flag determining if the loaded object should be centered.
     *
     * @return	A loaded geometry.
     */
    static GeometryHotfix from_file(std::filesystem::path file_path, bool center_vertices = true);

    // ----------------------------------------------------------------------------
    // Operators
    // ----------------------------------------------------------------------------
  public:
    /**
     * The copy assignment using copy-and-swap idiom.
     *
     * @param other The other geometry that will be copied (i.e., swapped into this).
     * @return A shallow copy of the other geometry that was moved into this object.
     */
    GeometryHotfix& operator=(GeometryHotfix other) {
        swap_fields(*this, other);
        return *this;
    };

    // ----------------------------------------------------------------------------
    // Methods
    // ----------------------------------------------------------------------------
  private:
    /** Initialize Vertex Array Object for the geometry. */
    void init_vao() {
        // Creates a new VAO.
        glGenVertexArrays(1, &vao);
        // Binds the VAO.
        glBindVertexArray(vao);
        // Bind the interleaved buffer to the VAO.
        glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer);

        // Sets the vertex attributes and their parameters.
        int offset = 0;
        if (position_loc >= 0) {
            glEnableVertexAttribArray(position_loc);
            glVertexAttribPointer(position_loc, 3, GL_FLOAT, GL_FALSE, vertex_buffer_stride, static_cast<void*>(0));
            position_offset = offset;
            offset += 3;
        }
        if (normal_loc >= 0) {
            glEnableVertexAttribArray(normal_loc);
            glVertexAttribPointer(normal_loc, 3, GL_FLOAT, GL_FALSE, vertex_buffer_stride, (void*)(sizeof(float) * offset));
            normal_offset = offset;
            offset += 3;
        }
        if (color_loc >= 0) {
            glEnableVertexAttribArray(color_loc);
            glVertexAttribPointer(color_loc, 3, GL_FLOAT, GL_FALSE, vertex_buffer_stride, (void*)(sizeof(float) * offset));
            color_offset = offset;
            offset += 3;
        }
        if (tex_coord_loc >= 0) {
            glEnableVertexAttribArray(tex_coord_loc);
            glVertexAttribPointer(tex_coord_loc, 2, GL_FLOAT, GL_FALSE, vertex_buffer_stride, (void*)(sizeof(float) * offset));
            tex_coord_offset = offset;
            offset += 2;
        }
        if (tangent_loc >= 0) {
            glEnableVertexAttribArray(tangent_loc);
            glVertexAttribPointer(tangent_loc, 3, GL_FLOAT, GL_FALSE, vertex_buffer_stride, (void*)(sizeof(float) * offset));
            offset += 3;
        }
        if (bitangent_loc >= 0) {
            glEnableVertexAttribArray(bitangent_loc);
            glVertexAttribPointer(bitangent_loc, 3, GL_FLOAT, GL_FALSE, vertex_buffer_stride, (void*)(sizeof(float) * offset));
            offset += 3;
        }

        // Unbinds the VAO.
        glBindVertexArray(0);
    }
    
public:
    /**
     * Updates the texture coordinates for a specific vertex.
     * 
     * @param vertex_index The index of the vertex to update.
     * @param uv The new texture coordinates for the vertex.
     */
    void update_texture_coordinates(int vertex_index, glm::vec2 uv) const {
       // the buffer is interleaved
       glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer);
       std::array<float, 2> coords_br = {uv.x, uv.y};
       glBufferSubData(GL_ARRAY_BUFFER, (vertex_index * elements_per_vertex + tex_coord_offset) * sizeof(float), 2 * sizeof(float), coords_br.data());
       glBindBuffer(GL_ARRAY_BUFFER, 0);
   };
};