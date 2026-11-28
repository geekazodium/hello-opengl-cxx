#version 330 core
#include "ndc_helper.glinc"
out vec4 FragColor;
void main()
{
   FragColor = vec4(fract(GetNDC()),.0f, 1.0f);
}