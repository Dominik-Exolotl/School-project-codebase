// ################################################################################
// Common Framework for Computer Graphics Courses at FI MUNI.
//
// Copyright (c) 2021-2022 Visitlab (https://visitlab.fi.muni.cz)
// All rights reserved.
// ################################################################################

#include "application.hpp"

///////////////// Useful methods and code tips: //////////////
// - raster.get_pixel_color(x, y);
// - raster.get_height();
// - raster.get_width();
// - raster.set_pixel_color(x, y, Color::RED);
// - raster.set_pixel_color_grayscale(x, y, intensity); -> intensity in range <0, 1>
// - glm::vec2.x;
// - glm::vec2.y;
// - Color(red, green, blue); -> values in range <0, 1>
// - Color::interpolate(c1, c2, t); -> c1/c2 are objects of the type Color
//                                  -> t is the interpolation factor in range <0, 1>,
//                                  -> zero being the first color, 1 the second color
// - Color::interpolate(Color::BLACK, Color::WHITE, 0.5); -> returns middle gray color
// - abs(integer); -> returns absolute value of an integer
// - fabs(float);  -> returns absolute value of a float
// - round(float); -> returns the rounded version of a float
//////////////////////////////////////////////////////////////

/**
 * Renders a line defined by two points 'start' and 'end' into the given raster using the Digital Differential Analyzer (DDA) algorithm.
 *
 * WARNING:The point coordinates are not sorted and can have negative values.
 * IMPORTANT: Fill the first and last positions also (with the line color, not the handle color)!
 *
 * @param start  The first (yellow) point.
 * @param end    The second (orange) point.
 * @param raster The raster on which the line should be rendered.
 * @param color  The color of the line.
 */
void Application::dda(glm::vec2 start, glm::vec2 end, Raster& raster, Color color) {

    glm::vec2 n = glm::vec2(start.x, start.y);
    glm::vec2 u = glm::vec2(end.x - start.x, end.y - start.y);

    float line_coeff = u.y / u.x;
    int steps = glm::max(abs(u.x), abs(u.y)) + 1;

    for (int i = 0; i < steps; i++) {
        raster.set_pixel_color(round(n.x), round(n.y), color);

        n.x += (end.x < start.x ? -1 : 1) * glm::min((float)1, abs(1 / line_coeff));
        n.y += (end.y < start.y ? -1 : 1) * glm::min((float)1, abs(line_coeff));
    }
}

/**
 * Renders a line defined by two points start and end into the given raster using the Digital Differential Analyzer (DDA) algorithm with
 * anti-aliasing.
 *
 * WARNING: The point coordinates are not sorted and can have negative values.
 * IMPORTANT: Fill the first and last positions also (with the line color, not the handle color)!
 *
 * The rounding error for every pixel determines the intensity of the color.
 * For example, if the pixel position is 95% correct for one position and 5% correct for the other, use these ratios to compute the
 * intensity. This algorithm uses two pixels to raster the line in each step: above and below the line for x-major lines, and left and right
 * for y-major lines.
 *
 * @param start  The first (yellow) point.
 * @param end    The second (orange) point.
 * @param raster The raster on which the line should be rendered.
 * @param color  The color of the line.
 */
void Application::dda_aa(glm::vec2 start, glm::vec2 end, Raster& raster, Color color) {

    glm::vec2 n = glm::vec2(start.x, start.y);
    glm::vec2 u = glm::vec2(end.x - start.x, end.y - start.y);

    float line_coeff = abs(u.y) / abs(u.x);
    int steps = glm::max(abs(u.x), abs(u.y)) + 1;

    for (int i = 0; i < steps; i++) {
        int low_x = floor(n.x);
        int low_y = floor(n.y);
        bool x_axis = abs(u.x) >= abs(u.y); // says which coordinate is used as the stepping one

        float ratio = x_axis ? abs(n.y - low_y) / 1 : abs(n.x - low_x) / 1; // ratio of how much the lower pixel is adjacent to the line
        
        raster.set_pixel_color_grayscale(low_x, low_y, ratio);
        raster.set_pixel_color_grayscale(x_axis ? low_x : low_x + 1,
                                         x_axis ? low_y + 1 : low_y,
                                         1 - ratio);

        n.x += (end.x < start.x ? -1 : 1) * glm::min((float) 1, 1 / line_coeff);
        n.y += (end.y < start.y ? -1 : 1) * glm::min((float) 1, line_coeff);
    }
}

/**
 * This method renders a line defined by two points start and end into the given raster using the raster using the Bresenham's
 * algorithm.
 *
 * WARNING: The point coordinates are not sorted and can have negative values.
 * IMPORTANT: Fill the first and last positions also (with the line color, not the handle color)!
 * IMPORTANT: Bresenham's algorithm is designed to work with integers only. If you use floating point types,
 * you will lose points. And you will be bitten by a squirrel.
 *
 *
 * @param start		The first (yellow) point.
 * @param end		The second (orange) point.
 * @param raster	The raster on which the line should be rendered.
 * @param color		The color of the line.
 */
void Application::bresenham(glm::vec2 start, glm::vec2 end, Raster& raster, Color color) {
    
    glm::vec2 u = glm::vec2(end.x - start.x, end.y - start.y);

    // flips along the xy axis -> flips x and y
    bool xy_flip = abs(u.x) < abs(u.y);
    if (xy_flip) {
        start = glm::vec2(start.y, start.x);
        end = glm::vec2(end.y, end.x);
        u = glm::vec2(u.y, u.x);
    }

    // flips the start and the end
    if (start.x > end.x) {
        glm::vec2 interim = glm::vec2(end.x, end.y);
        end = glm::vec2(start.x, start.y);
        start = glm::vec2(interim.x, interim.y);
        u = -u;
    }

    // flips along the y axis
    bool y_flip = u.y < 0;
    if (y_flip) {
        end = glm::vec2(end.x, -end.y);
        u = glm::vec2(u.x, -u.y);
    }

    glm::vec2 n = glm::vec2(start.x, start.y);

    int d = 2 * u.y - u.x;
    
    // performs the bresenham algorithms with minimal changes
    while (n.x != end.x) {

        raster.set_pixel_color((xy_flip ? n.y : n.x),
                               (xy_flip ? n.x : n.y),
                               color);

        n.x++;
        if (d > 0) {
            n.y += (y_flip ? -1 : 1);
            d -= 2 * u.x;
        }
        d += 2 * u.y;

    }
    raster.set_pixel_color((xy_flip ? n.y : n.x),
                           (xy_flip ? n.x : n.y),
                           color);

}