#version 330 core
#include "spatial.glinc"
layout (location = 0) in vec3 aPos;

void main()
{
   gl_Position = ObjectToClip(aPos);
}