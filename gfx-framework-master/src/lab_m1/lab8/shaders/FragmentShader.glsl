#version 330

// Input
in vec3 world_position;
in vec3 world_normal;

// Uniforms for light properties
uniform vec3 light_direction;
uniform vec3 light_position;
uniform vec3 eye_position;

uniform float material_kd;
uniform float material_ks;
uniform int material_shininess;

// TODO(student): Declare any other uniforms

uniform vec3 object_color;
uniform bool spotlightMode;
uniform float spot_cutoff;

// new sources of light
uniform vec3 light_position2;
uniform vec3 object_color2;


// Output
layout(location = 0) out vec4 out_color;

vec3 point_light_contribution(vec3 light_position, vec3 object_color)
{

    vec3 N = normalize(world_normal);

    float ambient_light = 0.25;
    vec3 ambient = ambient_light * material_kd * object_color;

    vec3 L = normalize(light_position - world_position);
    vec3 diffuse_light = material_kd * object_color * max(dot(N, L), 0.0);


    vec3 V = normalize(eye_position - world_position);
    vec3 H = normalize(L + V);
    vec3 specular_light = material_ks * object_color * pow(max(dot(N, H), 0.0), material_shininess);
    

    return ambient_light + diffuse_light + specular_light;
}



void main()
{
    // TODO(student): If (and only if) the light is a spotlight, we need to do
    // some additional things.

    vec3 L = normalize(light_position - world_position);

    float light_att_factor = 1 / (1 + distance(light_position, world_position), 2);

    if (spotlightMode)
    {
        float spot_light = dot(-L, light_direction);
        float spot_light_limit = cos(radians(spot_cutoff));

        if (spot_light > spot_light_limit)
        {
            float linear_att = (spot_light - spot_light_limit) / (1.0 - spot_light_limit);
            light_att_factor = pow(linear_att, 2);
        }
        else
        {
            light_att_factor = 0.0;
        }
    }


    // TODO(student): Write pixel out color

    vec3 result1 = point_light_contribution(light_position, object_color);
    vec3 result2 = point_light_contribution(light_position2, object_color2);

    vec3 color = (result1 + result2) * light_att_factor;

    out_color = vec4(color, 1.0);

}