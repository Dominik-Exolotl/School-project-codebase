#version 330 core

//-----------------------------------------------------------------------------
// Input Variables
// ----------------------------------------------------------------------------
in VertexData
{
	vec3 position_ws;	  // The vertex position in world space.
	vec3 normal_ws;		  // The vertex normal in world space.
	vec2 tex_coord;		  // The vertex texture coordinates.
	vec4 fragment_color;  // The output color that will be interpolated in fragment shader. 
} in_data;

// The texture that will be displayed.
uniform sampler2D texture_to_depict;
uniform bool show_uv;

// ----------------------------------------------------------------------------
// Output Variables
// ----------------------------------------------------------------------------
// The final output color.
layout(location = 0) out vec4 final_color;

// ----------------------------------------------------------------------------
// Main Method
// ----------------------------------------------------------------------------
void main() {
	if(show_uv)    
		final_color = vec4(in_data.tex_coord,0,1);
	else
		final_color = vec4(texture(texture_to_depict, in_data.tex_coord).rgb, 1.0);
}