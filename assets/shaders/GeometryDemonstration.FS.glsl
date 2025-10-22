#version 330 core
out vec4 FragColor;

in vec4 geometryColor; 

void main()
{
    FragColor = geometryColor;
}