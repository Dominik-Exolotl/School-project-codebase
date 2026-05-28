#version 450

// ----------------------------------------------------------------------------
// Input Variables
// ----------------------------------------------------------------------------

// The buffer with data about camera.
layout(binding = 0, std140) uniform Camera {
    mat4 projection;
    mat4 view;
    vec3 position;
} camera;

// Task 8.2: Replace the single light with SSBO containing dynamic array of lights.
// The buffer with data about light.
struct Light {
    vec4 position;
    vec4 ambient_color;
    vec4 diffuse_color;
    vec4 specular_color;
};

layout(binding = 1, std430) buffer Lights {
	Light lights[];
};

// Task 8.4: Replace the single object with SSBO containing dynamic array of objects.
// The buffer with data about object.
struct Object {
	mat4 model_matrix;
	vec4 ambient_color;
	vec4 diffuse_color;
	vec4 specular_color;
};

layout(binding = 2, std430) buffer Objects {
	Object objects[];
};

// The intpolated position from the vertex shader.
layout(location = 0) in vec3 fs_position;
// The intpolated normal from the vertex shader.
layout(location = 1) in vec3 fs_normal;
layout(location = 2) in flat int fs_instance_id;

// ----------------------------------------------------------------------------
// Output Variables
// ----------------------------------------------------------------------------

// The final output color.
layout(location = 0) out vec4 final_color;

// ----------------------------------------------------------------------------
// Main Method
// ----------------------------------------------------------------------------
void main() {
    vec3 color_sum = vec3(0.0);

    // Task 8.4: Obtain the object from buffer using the instance ID that was forwarded from the vrtex shader.
    Object object = objects[gl_InstanceID];

    // Task 8.2: Iterate over all lights with for loop (use .length() on a SSBO to retrieve its length).
    for (int i = 0; i < lights.length(); i++) {

        vec3 light_vector = lights[i].position.xyz - fs_position * lights[i].position.w;
        vec3 L = normalize(light_vector);
        vec3 N = normalize(fs_normal);
        vec3 E = normalize(camera.position - fs_position);
        vec3 H = normalize(L + E);

        float NdotL = max(dot(N, L), 0.0);
        float NdotH = max(dot(N, H), 0.0001);

        vec3 ambient = object.ambient_color.rgb * lights[i].ambient_color.rgb;
        vec3 diffuse = object.diffuse_color.rgb * lights[i].diffuse_color.rgb;
        vec3 specular = object.specular_color.rgb * lights[i].specular_color.rgb;

        vec3 color = ambient.rgb + NdotL * diffuse.rgb + pow(NdotH, object.specular_color.w) * specular;
        color /= (length(light_vector) * length(light_vector));

        color_sum += color;
        // Task 8.2: The for cycle ends here.
    }
    
    color_sum = color_sum / (color_sum + 1.0);   // tone mapping
    color_sum = pow(color_sum, vec3(1.0 / 2.2)); // gamma correction
    final_color = vec4(color_sum, 1.0);
}
