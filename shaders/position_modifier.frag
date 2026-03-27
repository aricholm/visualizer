#version 460 core

out vec4 FragColor;

in vec2 TexCoord;

uniform sampler2D tex;

uniform vec2 offset;

void main() {
    vec2 coord = TexCoord + offset;
    FragColor = texture(tex, coord);
}