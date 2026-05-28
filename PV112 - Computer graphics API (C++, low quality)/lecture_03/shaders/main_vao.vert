#version 450

// ----------------------------------------------------------------------------
// Input Variables
// ----------------------------------------------------------------------------
// The position of the current vertex that is being processed.
layout(location = 5) in vec3 position;
// The color of the current vertex that is being processed.
layout(location = 6) in vec3 color_in;

// ----------------------------------------------------------------------------
// Output Variables
// ----------------------------------------------------------------------------

// Task 3.8: Define the output variable for color.
layout(location = 0) out vec3 color_out;

// ----------------------------------------------------------------------------
// Main Method
// ----------------------------------------------------------------------------
void main()
{
    // Task 3.8: Output color to fragment shader (set the output value).
    color_out = color_in;
    gl_Position = vec4(position, 1.0);
}