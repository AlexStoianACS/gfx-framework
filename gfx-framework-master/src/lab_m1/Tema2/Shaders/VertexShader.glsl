#version 330

layout(location = 0) in vec3 v_position;
layout(location = 1) in vec3 v_normal;
layout(location = 2) in vec2 v_texture_coord;
layout(location = 3) in vec3 v_color;

uniform mat4 Model;
uniform mat4 View;
uniform mat4 Projection;
uniform vec3 object_color;
uniform int isDamaged;

out vec3 frag_normal;
out vec3 frag_color;
out vec2 tex_coord;

void main()
{
    vec3 pos = v_position;

    // used for changing damaged rail segments' visual appearance
    if (isDamaged == 1)
    {
        pos.y += 0.3;
    }

    frag_normal = v_normal;
    frag_color = object_color;
    tex_coord = v_texture_coord;

    gl_Position = Projection * View * Model * vec4(pos, 1.0);
}