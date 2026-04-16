#version 330

// Input
in vec2 texcoord;

// Uniform properties
uniform sampler2D texture_1;
uniform sampler2D texture_2;
// TODO(student): Declare various other uniforms
uniform bool useMix;
uniform bool isGlobe;
uniform float time;

// Output
layout(location = 0) out vec4 out_color;


void main()
{
    // BONUS
    vec2 tex_coord = texcoord;

    if (isGlobe) {
        tex_coord.x += time * 0.5f;
    }


    // TODO(student): Calculate the out_color using the texture2D() function.
    vec4 color1 = texture2D(texture_1, tex_coord);
    vec4 color = color1;

    if (useMix) {
        vec4 color2 = texture2D(texture_2, tex_coord);
        color = mix(color1, color2, 0.5f);
    }

    if (color.a < 0.5) {
        discard;
    }

    out_color = color;

}
