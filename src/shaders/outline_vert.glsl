#version 330 core
#include "spatial.glinc"
layout (location = 0) in vec3 vert_Pos;
layout (location = 1) in vec2 vert_UV;
layout (location = 2) in vec3 vert_Norm;

out vec2 frag_UV;

void main()
{
   frag_UV = vert_UV;
   vec3 norm = normalize(ObjectToWorldNormal(vert_Norm));
   vec4 worldPos = ObjectToWorld(vert_Pos);
   worldPos.xyz += norm * 0.075f;
   gl_Position = WorldToClip(worldPos);
}