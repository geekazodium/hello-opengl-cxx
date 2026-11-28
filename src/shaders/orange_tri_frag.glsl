#version 330 core
out vec4 FragColor;
void main()
{
   FragColor = vec4(fract(gl_FragCoord.xyz * .01f), 1.0f);
}