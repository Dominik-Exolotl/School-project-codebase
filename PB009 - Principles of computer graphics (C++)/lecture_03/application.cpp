// ################################################################################
// Common Framework for Computer Graphics Courses at FI MUNI.
// 
// Copyright (c) Visitlab (https://visitlab.fi.muni.cz)
// All rights reserved.
// ################################################################################

#include "application.hpp"

/**
 * This method takes control points of a B-spline curve and returns a number of equidistant points along the curve.
 * The method must work for an arbitrary number of control points greater than 3 and should build a curve controlled
 * by all of them. The method must work for an arbitrary degree of the curve from 0 to the maximum degree (i.e.,
 * number of points - 1).
 * 
 * Use the function 'findKnotSpan' to find the index of the lowest applicable knot.
 * 
 * Use the function 'de_boor' here to compute the position of each point!
 *
 * @param 	control_points	The set of control points that define the B-spline curve.
 * 							   	 To access a point, simply refer to it by its position: control_points[0]. When you
 * 							   	 need an explicit coordinate, use a dot: control_points[0].x. The points are defined
 * 							   	 in ascending order.
 * @param 	U			  	A knot vector. It can look, for example, like this: [0, 0, 0.25, 0.5, 0.75, 1, 1].
 * @param 	steps		  	The number of points to be drawn on the curve (i.e., the number of points you are
 * 							expected to return). The returned points should be equally spaced along the parameter t
 * 							in the range <0,1> (see in input of 'findKnotSpan' and 'de_boor' methods). Both the
 * 							beginning and end must be included as well, therefore the minimum number of steps is 2.
 * @param 	p			  	The degree of the curve.
 *
 * @return	A vector (in the programming sense) of points in the xy space.
 */
std::vector<glm::vec2> Application::solve_de_boor(std::vector<glm::vec2> control_points, std::vector<float> U, int steps, unsigned int p) {
    std::vector<glm::vec2> result;
    for (int s = 0; s < steps; s++) {
        float t = U[p] + ((float) s / glm::max(1, steps - 1)) * (U[control_points.size()] - U[p]);
        unsigned int l = Application::findKnotSpan(U, t, p);
        glm::vec2 point = Application::de_boor(control_points, U, p, t, p, l);
        result.push_back(point);
    }
    return result;
};

/**
 * This method finds the index of the lowest applicable knot. Use it in the 'solve_de_boor' function.
 *
 * @param 	U	A knot vector. It can look, for example, like this: [0, 0, 0.25, 0.5, 0.75, 1, 1].
 * @param 	t	The parameter indicating the position on the curve, within the range <0,1>.
 * @param 	p	The degree of the curve.
 *
 * @return	The index of the lowest applicable knot.
 */
unsigned int Application::findKnotSpan(std::vector<float> U, float t, unsigned int p) {
    for (int i = p; i < U.size() - p - 1; i++) {
        if (t >= U[i] && t <= U[i + 1]) {
            return i;
        }
    }
    return U[U.size() - p - 2];
}

/**
 * This method solves a B-spline curve for a single parameter t. It should be used in the 'solve_de_boor' function.
 *
 * @param 	control_points	The set of control points that define the B-spline curve. To access a point, simply refer
 * 							to it by its position: control_points[0]. When you need an explicit coordinate, use a
 * 							dot: control_points[0].x. The points are defined in ascending order.
 * @param 	U			  	A knot vector. It might, for example, look like this: [0, 0, 0.25, 0.5, 0.75, 1, 1].
 * @param 	p			  	The degree of the curve.
 * @param 	t			  	The parameter indicating the position on the curve, within the range <0,1>.
 * @param 	k			  	The number defining the depth of the recursion. Refer to the lecture for more details.
 * @param 	i			  	The index of the knot. Refer to the lecture for more details.
 *
 * @return	The XY coordinates of the computed point along the curve.
 */
glm::vec2 Application::de_boor(std::vector<glm::vec2> control_points, std::vector<float> U, unsigned int p, float t, unsigned int k, unsigned int i) {
    if (k == 0) {
        return control_points[i];
    }
    float alpha_k = U[i + p - k + 1] - U[i] != 0.0 ? (t - U[i]) / (U[i + p - k + 1] - U[i]) : 0;
    glm::vec2 ret_val = (1 - alpha_k) * de_boor(control_points, U, p, t, k - 1, i - 1) + alpha_k * de_boor(control_points, U, p, t, k - 1, i);
    return ret_val;
}