#version 330 core
layout(triangles) in;

layout(line_strip, max_vertices=6) out;

uniform mat4 view;
uniform mat4 projection;

in vec4 vertexColor[]; 
out vec4 geometryColor;


void EmitPoint(vec3 position, vec3 c)
{
    geometryColor = vec4(c,1.0f);
    gl_Position = projection * view * vec4(position, 1);
    EmitVertex();
}


void main()
{

    for (int i = 0 ; i <3; i++){
        EmitPoint(gl_in[i].gl_Position.xyz, vec3(1.0f));
    }

    EndPrimitive();

    for (int i = 0 ; i <3; i++){
        EmitPoint(vec3(gl_in[i].gl_Position.x,-gl_in[i].gl_Position.y,gl_in[i].gl_Position.z), vec3(1.0f));
    }
    EndPrimitive();


    //geometryColor = vertexColor;
}