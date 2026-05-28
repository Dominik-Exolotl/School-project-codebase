#version 450

// ----------------------------------------------------------------------------
// Input Variables
// ----------------------------------------------------------------------------

// Task 5.2: Add a uniform variable for eye(camera) position.
// Task 5.2: Add a uniform variable for light's position and ambient+diffuse+specular terms.
// Task 5.2: Add a uniform variable for material's ambient+diffuse+specular+shininess terms.
layout(location = 0) uniform mat4 M;
layout(location = 1) uniform mat4 V;
layout(location = 2) uniform mat4 P;

layout(location = 3) uniform vec3 camera_pos;

layout(location = 4) uniform vec3 light_pos;
layout(location = 5) uniform vec3 light_amb_color;
layout(location = 6) uniform vec3 light_diff_color;
layout(location = 7) uniform vec3 light_spec_color;

layout(location = 8) uniform vec3 model_amb_color;
layout(location = 9) uniform vec3 model_diff_color;
layout(location = 10) uniform vec3 model_spec_color;
layout(location = 11) uniform float model_shininess;

// The intpolated position from the vertex shader.
layout(location = 0) in vec3 fs_position;
// The intpolated normal from the vertex shader.
layout(location = 1) in vec3 fs_normal;
// The intpolated texture coordinates from the vertex shader.
layout(location = 2) in vec2 fs_texture_coordinate;

// ----------------------------------------------------------------------------
// Output Variables
// ----------------------------------------------------------------------------

// The final output color.
layout(location = 0) out vec4 final_color;

// ----------------------------------------------------------------------------
// Main Method
// ----------------------------------------------------------------------------
void main()
{
	// Task 5.2: Compute (N)ormal, (L)ight, (E)ye, (H)alf vectors.
	// Task 5.2: Compute dot products between N and L, N and H.
	// Task 5.2: Compute material values multiplied by light's values.
	// Task 5.2: Compute final color using Blinn�Phong shading model.
	// Task 5.2: Use attenuation based on the light distance for point lights.
	// Task 5.2: Differentiate between directional and point light based on its .w value in position.
	vec3 L = normalize(light_pos - fs_position);
	vec3 N = normalize(fs_normal);
	vec3 E = normalize(camera_pos - fs_position); // V cause fuck you, why should it be E when it's V everywhere else...
	vec3 H = normalize(L + E);

	float LN = max(dot(L, N), 0);
	float HN = max(dot(H, N), 0);

	vec3 result_amb = model_amb_color * light_amb_color;
	vec3 result_diff = model_diff_color * light_diff_color;
	vec3 result_spec = model_spec_color * light_spec_color;

	vec3 result = result_amb + LN * result_diff + pow(HN, model_shininess) * result_spec;

	final_color = vec4(result, 1.0);
}
