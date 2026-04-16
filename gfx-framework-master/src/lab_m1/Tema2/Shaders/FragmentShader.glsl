#version 330

in vec3 frag_normal;
in vec3 frag_color;
in vec2 tex_coord;

layout(location = 0) out vec4 out_color;

uniform float time;
uniform int isDamaged;

void main()
{
    vec3 final_color = frag_color;


    // used for changing damaged rail segments' colors
    if (isDamaged == 1) 
    {
        float flicker = abs(sin(time * 15.0));

        vec3 darkRed = vec3(0.4, 0.0, 0.0);
        vec3 brightRed = vec3(1.0, 0.0, 0.0);

        final_color = mix(darkRed, brightRed, flicker);
    }

    out_color = vec4(final_color, 1.0);
}