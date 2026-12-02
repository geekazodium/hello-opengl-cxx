#version 330 core
#include "ndc_helper.glinc"
in vec2 frag_UV;

out vec4 FragColor;

uniform sampler2D screenTex;
uniform sampler2D outlineTex;

#define KERNEL_SIZE (8.)

void main()
{
   vec3 albedo = texture(screenTex, frag_UV).xyz;
   vec3 outline = vec3(0);
   vec2 offset;
   for(offset.y = -KERNEL_SIZE; offset.y <= KERNEL_SIZE; offset.y += 1.){
      for(offset.x = -KERNEL_SIZE; offset.x <= KERNEL_SIZE; offset.x += 1.){
         float mask = step(0., KERNEL_SIZE - length(offset));
         outline += mask * (1. - texture(outlineTex, frag_UV + offset * viewportParams.zw).xyz);
      }
   }
   outline /= (KERNEL_SIZE * 2. + 1.);
   outline /= (KERNEL_SIZE * 2. + 1.);
   outline = (1. - exp(-outline * 2.5));
   //outline *= 1;
   outline = 1 - outline;
   FragColor = vec4(albedo * outline, 1.);
}