//#include <glad/glad.h>
//#include <GLFW/glfw3.h>

#include <core/camera.h>
#include <core/shaders.h>
#include <core/mesh.h>
#include <core/application.h>
#include <core/texture.h>

#include <iostream>



//#include <glm/glm.hpp>
//#include <glm/gtc/matrix_transform.hpp>
//#include <glm/gtc/type_ptr.hpp>







int main()
{

    Application App(1600,900);

    
    {

        std::vector<Vertex> vertices{
            Vertex(glm::vec3(0.5f,0.5f,0.0f),glm::vec3(0.0f),glm::vec3(1.0f,0.0f,0.0f),glm::vec2(0.0f)),
            Vertex(glm::vec3(1.0f,0.5f,0.0f),glm::vec3(0.0f),glm::vec3(1.0f,1.0f,0.0f),glm::vec2(0.0f)),
            Vertex(glm::vec3(0.5f,1.0f,0.0f),glm::vec3(0.0f),glm::vec3(1.0f,1.0f,1.0f),glm::vec2(0.0f)),
            Vertex(glm::vec3(1.0f,1.0f,0.0f),glm::vec3(0.0f),glm::vec3(0.0f,0.0f,1.0f),glm::vec2(0.0f))
        };
        std::vector<unsigned int>indices{
            0,1,2,
            2,3,1
        };


    }
    {
        std::vector<Vertex> vertices = {

       Vertex(glm::vec3(-0.5f, -0.5f,  0.5f), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(1.0f, 0.0f, 0.0f), glm::vec2(0.0f, 0.0f)),
       Vertex(glm::vec3(0.5f, -0.5f,  0.5f), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec2(1.0f, 0.0f)),
       Vertex(glm::vec3(0.5f,  0.5f,  0.5f), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec2(1.0f, -1.0f)),
       Vertex(glm::vec3(-0.5f,  0.5f,  0.5f), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(1.0f, 1.0f, 1.0f), glm::vec2(0.0f, -1.0f)),

       Vertex(glm::vec3(-0.5f, -0.5f, -0.5f), glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3(1.0f, 0.0f, 1.0f), glm::vec2(1.0f, 0.0f)),
       Vertex(glm::vec3(0.5f, -0.5f, -0.5f), glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3(0.0f, 1.0f, 1.0f), glm::vec2(0.0f, 0.0f)),
       Vertex(glm::vec3(0.5f,  0.5f, -0.5f), glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3(0.2f, 0.2f, 0.2f), glm::vec2(0.0f, -1.0f)),
       Vertex(glm::vec3(-0.5f,  0.5f, -0.5f), glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3(0.8f, 0.8f, 0.8f), glm::vec2(1.0f, -1.0f))
        };

        std::vector<unsigned int> indices = {

            0, 1, 2,
            2, 3, 0,


            4, 6, 5,
            6, 4, 7,


            4, 0, 3,
            3, 7, 4,


            1, 5, 6,
            6, 2, 1,


            3, 2, 6,
            6, 7, 3,


            4, 5, 1,
            1, 0, 4
        };
        
    
    }
    {
       

    }

    std::vector<Vertex> vd{
    Vertex(glm::vec3(-0.5f,1.5f,0.5f),glm::vec3(0), glm::vec3(1.0f,0.0f,0.0f),glm::vec2(0.0f,-1.0f)),
    Vertex(glm::vec3(-0.5f,-1.5f,0.5f),glm::vec3(0), glm::vec3(1.0f,0.0f,0.0f),glm::vec2(0.0f,0.0f)),
    Vertex(glm::vec3(0.5f,1.5f,0.5f),glm::vec3(0), glm::vec3(1.0f,0.0f,0.0f),glm::vec2(1.0f,-1.0f)),
    Vertex(glm::vec3(0.5f,-1.5f,0.5f),glm::vec3(0), glm::vec3(1.0f,0.0f,0.0f),glm::vec2(1.0f,0.0f)),

    Vertex(glm::vec3(-0.5f,1.5f,-0.5f),glm::vec3(0), glm::vec3(1.0f,1.0f,0.0f),glm::vec2(0.0f,-1.0f)),
    Vertex(glm::vec3(-0.5f,-1.5f,-0.5f),glm::vec3(0),glm::vec3(1.0f,1.0f,0.0f),glm::vec2(0.0f,0.0f)),
    Vertex(glm::vec3(0.5f,1.5f,-0.5f),glm::vec3(0), glm::vec3(1.0f,1.0f,0.0f),glm::vec2(1.0f,-1.0f)),
    Vertex(glm::vec3(0.5f,-1.5f,-0.5f),glm::vec3(0), glm::vec3(1.0f,1.0f,0.0f),glm::vec2(0.0f,-1.0f)),
    };

    std::vector<unsigned int> vi{
        0,1,3,
        2,0,3,
        4,5,7,
        6,4,7,
        4,0,2,
        6,4,2,
        5,1,3,
        7,5,3,
        4,5,1,
        0,4,1,
        2,3,7,
        6,2,7

    };

    std::vector<Vertex> vertices = {

       Vertex(glm::vec3(-0.5f, 0.0f,  0.5f), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(1.0f, 1.0f, 0.0f), glm::vec2(0.0f, 0.0f)),
       Vertex(glm::vec3(0.0f, 1.5f,  0.0f), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(0.2f, 0.2f, 0.0f), glm::vec2(0.5f, -1.0f)),
       Vertex(glm::vec3(0.5f,  0.0f,  0.5f), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(1.0f, 1.0f, 0.0f), glm::vec2(1.0f, 0.0f)),
       Vertex(glm::vec3(0.5f,  0.0f,  -0.5f), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(1.0f, 1.0f, 0.0f), glm::vec2(1.0f, 0.0f)),
       Vertex(glm::vec3(-0.5f, 0.0f, -0.5f), glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3(1.0f, 1.0f, 0.0f), glm::vec2(0.0f, 0.0f)),

    };

    std::vector<unsigned int> indices = {

        0, 1, 2,
        2,1,3,
        3,1,4,
        4,1,0,
        2,0,4,
        2,4,3
    };



   

    Mesh PyramidMesh(vertices, indices);


    vertices = {
    Vertex(glm::vec3(-0.5f, -0.5f, -0.5f), glm::vec3(0), glm::vec3(0.5f, 0.0f, 0.8f), glm::vec2(0.0f, 0.0f)),
    Vertex(glm::vec3(0.5f, -0.5f, -0.5f), glm::vec3(0), glm::vec3(0.5f, 0.0f, 0.8f), glm::vec2(1.0f, 0.0f)),
    Vertex(glm::vec3(0.5f,  0.5f, -0.5f), glm::vec3(0), glm::vec3(0.5f, 0.0f, 0.8f), glm::vec2(1.0f, 1.0f)),
    Vertex(glm::vec3(-0.5f,  0.5f, -0.5f), glm::vec3(0), glm::vec3(0.5f, 0.0f, 0.8f), glm::vec2(0.0f, 1.0f)),

    Vertex(glm::vec3(-0.5f, -0.5f,  0.5f), glm::vec3(0), glm::vec3(0.5f, 0.0f, 0.8f), glm::vec2(0.0f, 0.0f)),
    Vertex(glm::vec3(0.5f, -0.5f,  0.5f), glm::vec3(0), glm::vec3(0.5f, 0.0f, 0.8f), glm::vec2(1.0f, 0.0f)),
    Vertex(glm::vec3(0.5f,  0.5f,  0.5f), glm::vec3(0), glm::vec3(0.5f, 0.0f, 0.8f), glm::vec2(1.0f, 1.0f)),
    Vertex(glm::vec3(-0.5f,  0.5f,  0.5f), glm::vec3(0), glm::vec3(0.5f, 0.0f, 0.8f), glm::vec2(0.0f, 1.0f)),
    };

    indices = {
        0, 1, 2,  2, 3, 0,
        4, 5, 6,  6, 7, 4,
        4, 5, 1,  1, 0, 4,
        7, 6, 2,  2, 3, 7,
        5, 6, 2,  2, 1, 5,
        4, 7, 3,  3, 0, 4
    };

    Mesh CuboidMesh(vertices, indices);

    vertices = {
    Vertex(glm::vec3(-1.0f, 0.0f, 0.0f), glm::vec3(0), glm::vec3(0.5f, 0.0f, 0.8f), glm::vec2(0.0f, 0.0f)),
    Vertex(glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(0), glm::vec3(0.5f, 0.0f, 0.8f), glm::vec2(1.0f, 0.0f)),
    Vertex(glm::vec3(-1.0f, 2.0f,  0.0f), glm::vec3(0), glm::vec3(0.5f, 0.0f, 0.8f), glm::vec2(0.0f, -1.0f)),
    Vertex(glm::vec3(1.0f, 2.0f,  0.0f), glm::vec3(0), glm::vec3(0.5f, 0.0f, 0.8f), glm::vec2(1.0f, -1.0f))
    };

    indices = {
        0, 1, 2,
        2, 3, 1
    };

    Mesh PlaneMesh(vertices, indices);


    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    unsigned int TextureID;
    
    //TextureID = texture::create2D_RGB_Texture("kill_me_please.png");
    //TextureID = texture::create2D_RGB_Texture("onlyfans.jpg");
    TextureID = texture::create2D_RGB_Texture("dice.png");



    shaderProgram MainProgram("Main",1);
    shaderProgram OutlineProgram("Geometry", 2);
    shaderProgram TextureProgram("Texture",3);

    MainProgram.linkShaders("BasicShader.VS.glsl","BasicShader.FS.glsl");
    OutlineProgram.linkShaders("GeometryDemonstration.VS.glsl", "GeometryDemonstration.FS.glsl", "GeometryDemonstration.GS.glsl");
    TextureProgram.linkShaders("TextureShader.VS.glsl", "TextureShader.FS.glsl");

    //TestMesh.setGlDrawOption(GL_LINE_STRIP);

    while (!glfwWindowShouldClose(App.appWindow))
    {
        App.processApplicationUpdates();
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);


        {
            glm::mat4 model = glm::mat4(1);
            model = glm::scale(model, (float)abs(sin(glfwGetTime())) * glm::vec3(1.0f, 1.0f, 1.0f));
            PyramidMesh.renderMesh(MainProgram, App.appCamera, model);
        
        }

        {
            glm::mat4 model = glm::mat4(1);
            //model = glm::translate(model, glm::vec3(3.0f, 0.0f, 0.0f));
            model = glm::rotate(model, (float)glfwGetTime() * glm::radians(45.0f), glm::vec3(0.0f, 1.0f, 0.0f));
            model = glm::scale(model, glm::vec3(1.2f));
            PyramidMesh.renderMesh(OutlineProgram, App.appCamera, model);
        }

        {
            glm::mat4 model = glm::mat4(1);
            model = glm::translate(model, glm::vec3(3.0f, 0.0f, 0.0f));

            CuboidMesh.renderMesh(MainProgram, App.appCamera, model);
        }


        {
            glm::mat4 model = glm::mat4(1);
            model = glm::translate(model, glm::vec3(6.0f, 0.0f, 0.0f));
            //model = glm::rotate(model, (float)glfwGetTime() * glm::radians(60.0f), glm::vec3(0.0f, 1.0f, 0.0f));
            model = glm::scale(model,glm::vec3(1.5f));
            PlaneMesh.renderMesh(TextureProgram, App.appCamera, model);
        }




        glfwSwapBuffers(App.appWindow);
        glfwPollEvents();
    }

    glfwTerminate();

    return 0;
}




