#version 330 core

in vec3 FragmentPosition;
in vec3 VertexNormal;
out vec4 FragColor;

uniform vec3 objectColor;
uniform vec3 lightColor;
uniform vec3 lightPosition;
uniform vec3 eyePosition;

void main()
{
    float ambientStrength = 0.1f;
    float specularStrength = 0.8f;

    vec3 norm = normalize(VertexNormal);
    vec3 lightDir = normalize(lightPosition - FragmentPosition); 

    vec3 eyeDirection     = normalize (eyePosition - FragmentPosition);
    vec3 reflectDirection = reflect   (-lightDir, norm);

    vec3 ambient = ambientStrength * lightColor;

    float diff = max(dot(norm, lightDir), 0.0);
    vec3  diffuse = diff * lightColor;

    float spec = pow(max(dot(eyeDirection, reflectDirection), 0.0), 128);
    vec3 specular = specularStrength * spec * lightColor; 

    
    vec3 result = (ambient + diffuse + specular ) *objectColor;
    FragColor = vec4(result,1.0f);
}