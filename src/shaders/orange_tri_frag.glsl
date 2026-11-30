#version 330 core
#include "ndc_helper.glinc"
in vec2 frag_UV;

out vec4 FragColor;

uniform sampler2D texture;

void main()
{
   FragColor = vec4(frag_UV,.3, 1.0f);
}