#version 330 core
#include "spatial.glinc"
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 vert_UV;

out vec2 frag_UV;

void main()
{
   frag_UV = vert_UV;
   gl_Position = ObjectToClip(aPos);
}