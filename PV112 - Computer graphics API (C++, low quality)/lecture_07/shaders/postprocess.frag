#version 450

// ----------------------------------------------------------------------------
// Input Variables
// ----------------------------------------------------------------------------

layout(binding = 0) uniform sampler2D input_image;

// ----------------------------------------------------------------------------
// Output Variables
// ----------------------------------------------------------------------------

// The final output color.
layout(location = 0) out vec4 final_color;

// ----------------------------------------------------------------------------
// Local Variables
// ----------------------------------------------------------------------------

// Gaussian kernel
const float gaussBlurKernel[3][3] = {
	{1.0 / 16.0, 2.0 / 16.0, 1.0 / 16.0},
	{2.0 / 16.0, 4.0 / 16.0, 2.0 / 16.0},
	{1.0 / 16.0, 2.0 / 16.0, 1.0 / 16.0}
};

// Edge detection convolution kernel
const float edgeDetectionKernel[3][3] = {
	{-1.0, -1.0, -1.0},
	{-1.0,  8.0, -1.0},
	{-1.0, -1.0, -1.0}
};

// ----------------------------------------------------------------------------
// Main Method
// ----------------------------------------------------------------------------

void main() {
	vec3 color = texelFetch(input_image, ivec2(gl_FragCoord.xy), 0).rgb;

	// --------------------------------------------------------------------------
	// Task 7.3: Apply post-process effects (grayscale, convolution kernels).
	// --------------------------------------------------------------------------
	// Use texelFetch(https://www.khronos.org/registry/OpenGL-Refpages/gl4/html/texelFetch.xhtml)
	// to retrieve exact pixel and gl_FragCoord.xy to retrieve the coordinates of the fragment 
	// currently being processed.
	//
	// - make the color grayscale (https://en.wikipedia.org/wiki/Grayscale)
	// - apply a convolution kernel (https://en.wikipedia.org/wiki/Kernel_(image_processing))
	
	// float grayscale_color = 0.2126 * color.r + 0.7152 * color.g + 0.0722 * color.b;
	// final_color = vec4(grayscale_color, grayscale_color, grayscale_color, 1.0);	

	final_color = vec4(0.0, 0.0, 0.0, 0.0);
	for (int i = -1; i <= 1; i++){
		for (int j = -1; i <= 1; i++){
			final_color += texelFetch(input_image, ivec2(gl_FragCoord.x + i, gl_FragCoord.y + j)) * edgeDetectionKernel[i][j];
		}
	}
}