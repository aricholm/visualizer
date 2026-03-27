#version 460 core

out vec4 FragColor;

in vec2 TexCoord;

uniform sampler2D tex;

uniform vec2 scale;

void main() {
    vec2 coord = (TexCoord - 0.5) * scale + 0.5;
    FragColor = texture(tex, coord);
}