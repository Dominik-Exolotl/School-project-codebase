// ################################################################################
// Common Framework for Computer Graphics Courses at FI MUNI.
// 
// Copyright (c) Visitlab (https://visitlab.fi.muni.cz)
// All rights reserved.
// ################################################################################

#include "application.hpp"

/**
 * This method fills a defined triangle using the Pineda algorithm.
 * 
 * The pixel will be colored only if its center falls inside the triangle (or on its edge!).
 * The pixel coordinates correspond to the lower left corner of the pixel. 
 * Therefore, to determine if a pixel is inside the triangle, you need to check if its center is inside the triangle.
 * To obtain the center of the pixel in window space, add 0.5 to the y-axis and 0.5 to the x-axis.
 * 
 * Pay special attention to the triangle's winding order, whether it's clockwise or counterclockwise.
 * The coordinates are not sorted in any particular order and can have negative values.
 *
 * @param a         The first point of the triangle.
 * @param b         The second point of the triangle.
 * @param c         The third point of the triangle.
 * @param raster    The raster on which the triangle should be rendered.
 * @param color     The color of the fill.
 *
 * Tips:
 * - Use glm::min and glm::max functions to find the larger or smaller value.
 * - Use glm::clamp to clamp a float between two float values.
 *
 * The glm::vec2 is a simple vector representation.
 * To create a new vector, use:
 *      glm::vec2 a = glm::vec2(x, y);
 * To access the x and y values, use:
 *      float x = a.x;
 *      float y = a.y;
 * You can perform vector operations such as addition, subtraction, etc.:
 *      glm::vec2 ba = b - a;
 * However, be careful as glm::vec2 is type-sensitive. For example,
 *      glm::vec2(2.0f, 1.0f) * 1;
 * will not work because the vector is float and the 1 is an integer. Instead, use:
 *      glm::vec2(2.0f, 1.0f) * 1.f;
 */

static float to_line(glm::vec2 a, glm::vec2 b, float x, float y) {
    return (b.y - a.y) * (x - a.x) - (b.x - a.x) * (y - a.y);
}

static bool in_triang(glm::vec2 a, glm::vec2 b, glm::vec2 c, float x, float y) {
    return (to_line(a, b, x, y) <= 0 && to_line(b, c, x, y) <= 0 && to_line(c, a, x, y) <= 0) ||
        (to_line(a, b, x, y) >= 0 && to_line(b, c, x, y) >= 0 && to_line(c, a, x, y) >= 0);
}

void Application::pineda(glm::vec2 a, glm::vec2 b, glm::vec2 c, Raster& raster, Color color) {
    glm::vec2 left_down_corn = glm::vec2((int) glm::min(a.x, glm::min(b.x, c.x)) - 1, (int) glm::min(a.y, glm::min(b.y, c.y)) - 1);
    glm::vec2 right_up_corn = glm::vec2((int) glm::max(a.x, glm::max(b.x, c.x)) + 1, (int) glm::max(a.y, glm::max(b.y, c.y)) + 1);

    for (int i = glm::max((int) left_down_corn.x, 0); i < glm::min((int) right_up_corn.x, raster.get_width()); i++) {
        for (int j = glm::max((int) left_down_corn.y, 0); j < glm::min((int) right_up_corn.y, raster.get_height()); j++) {
            if (in_triang(a, b, c, i + 0.5, j + 0.5)) {
                raster.set_pixel_color(round(i), round(j), color);
            }
        }
    }
}

/**
 * This method finds the intersection(s) of a line with an axis-aligned rectangle using the Cohen-Sutherland algorithm.
 * 
 * The rectangle is defined by two points, each representing one of its opposite corners.
 * The line is defined by its two end points.
 * Note that both the rectangle and line points are not ordered in any particular way and can have negative values.
 * 
 * @param rect_point_a   The first point of the rectangle (one of the corners).
 * @param rect_point_b   The second point of the rectangle (opposite corner).
 * @param line_point_a   The first point of the line.
 * @param line_point_b   The second point of the line.
 * 
 * @return              A ClippingResult object that consists of two points and a visible flag.
 *                      When no clipping occurs, the result should contain the original points, and the visible flag should be set to true.
 *                      If there is a need for clipping, set the corresponding point to a new location and update the visible flag to true.
 *                      If the line is completely hidden, set the visible flag to false - the positions of clipped points do not matter in this case.
 *
 * Tips:
 * - Use the bit shift operator: << (e.g., unsigned char code = 1 << 2; // gives you 00000100)
 * - To perform a bitwise AND operation, use the bit AND operator: &
 * - To perform a bitwise OR operation, use the bit OR operator: |
 */

int in_square(glm::vec2 max, glm::vec2 min, glm::vec2 a) {
    return (a.y > max.y) << 3 | (a.y < min.y) << 2 | (a.x > max.y) << 1 | (a.x < min.x);
}

glm::vec2 clip_by_axis(glm::vec2 max, glm::vec2 min,
                       glm::vec2 a, glm::vec2 b, int code) {
    if (code >> 3 & 1) {
        return glm::vec2(a.x + (max.y - a.y) * (b.x - a.x) / (b.y - a.y), max.y);
    }
    else if (code >> 2 & 1) {
        return glm::vec2(a.x + (min.y - a.y) * (b.x - a.x) / (b.y - a.y), min.y);
    }
    else if (code >> 1 & 1) {
        return glm::vec2(max.x, a.y + (max.x - a.x) * (b.y - a.y) / (b.x - a.x));
    }
    else {
        return glm::vec2(min.x, a.y + (min.x - a.x) * (b.y - a.y) / (b.x - a.x));
    }
}

ClippingResult Application::cohen_sutherland(glm::vec2 rect_point_a, glm::vec2 rect_point_b, glm::vec2 line_point_a,
                                             glm::vec2 line_point_b) {
    glm::vec2 x, y, max, min;

    x = (rect_point_a.x >= rect_point_b.x) ? glm::vec2(rect_point_a.x, rect_point_b.x) : glm::vec2(rect_point_b.x, rect_point_a.x);
    y = (rect_point_a.y >= rect_point_b.y) ? glm::vec2(rect_point_a.y, rect_point_b.y) : glm::vec2(rect_point_b.y, rect_point_a.y);
    max = glm::vec2(x.x, y.x);
    min = glm::vec2(x.y, y.y);

    int c_a, c_b;
    c_a = in_square(max, min, line_point_a);
    c_b = in_square(max, min, line_point_b);

    while ((c_a & c_b) == 0 && (c_a | c_b) != 0) {

        glm::vec2 change_to = clip_by_axis(max, min, line_point_a, line_point_b, c_a != 0 ? c_a : c_b);

        if (c_a != 0) {
            line_point_a = change_to;
            c_a = in_square(max, min, line_point_a);
        }
        else {
            line_point_b = change_to;
            c_b = in_square(max, min, line_point_b);
        }

    }

    if ((c_a & c_b) != 0) {
        return ClippingResult(line_point_a, line_point_b, false);
    }
    else {
        return ClippingResult(line_point_a, line_point_b, true);
    }
}

/** 
 * This method finds the intersection(s) of a line with a triangle using the Cyrus-Beck algorithm.
 * 
 * The point coordinates are not sorted in any particular order and can have negative values.
 * Pay special attention to the winding order of the triangle, whether it is clockwise or counterclockwise.
 *
 * @param triangle_a    The first point of the triangle.
 * @param triangle_b    The second point of the triangle.
 * @param triangle_c    The third point of the triangle.
 * @param line_point_a  The first point of the line.
 * @param line_point_b  The second point of the line.
 *
 * @return              A ClippingResult object that consists of two points and a visible flag.
 *                      When no clipping occurs, the result should contain the original points and the visible flag should be set to true.
 *                      If clipping is necessary, set the corresponding point to a new location and update the visible flag to true.
 *                      If the line is completely hidden, set the visible flag to false - the positions of clipped points do not matter in this case.
 *
 * Tips:
 * - You can use glm::dot to find the dot product of two vectors:
 *      float dot_n_AB = glm::dot(normal, vecAB);
 */
ClippingResult Application::cyrus_beck(glm::vec2 triangle_a, glm::vec2 triangle_b, glm::vec2 triangle_c, glm::vec2 line_point_a,
                                       glm::vec2 line_point_b) {

    ClippingResult r = ClippingResult(line_point_a, line_point_b, false); 

    float t_min = 0;
    float t_max = 1;
    float t_i;
    int cw_flag = to_line(triangle_a, triangle_b, triangle_c.x, triangle_c.y) > 0 ? 1 : -1;
    glm::vec2 n, e;
    glm::vec2 points[3] = { triangle_a, triangle_b, triangle_c };
    glm::vec2 ab = line_point_b - line_point_a;

    for (int i = 0; i < 3; i++) {

        n = glm::vec2(points[i].y - points[(i + 1) % 3].y, points[(i + 1) % 3].x - points[i].x) * cw_flag;

        if (glm::dot(n, ab) == 0 && glm::dot(n, line_point_a - points[i]) > 0) {
            return r;
        }
        if (glm::dot(n, ab) == 0) {
            continue;
        }

        t_i = glm::dot(-n, line_point_a - points[i]) / glm::dot(n, line_point_b - line_point_a);
        if (glm::dot(n, ab) < 0) {
            t_min = glm::max(t_i, t_min);
        }
        if (glm::dot(n, ab) > 0) {
            t_max = glm::min(t_i, t_max);
        }
    }

    if (t_min <= t_max) {
        return ClippingResult(line_point_a + t_min * ab, line_point_a + t_max * ab, true);
    }
   
    return r;
}
