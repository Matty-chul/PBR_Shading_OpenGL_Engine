#include <world/world.h>
#include <world/primitives.h>
#include <world/model.h>



void world::initializeWorld() {
    //Application App;
    
    Application App(1600, 900);

    //Model Higia("assets/models/Higia/Hygieia_C.obj");
    //Model cube_import("assets/models/Higia/Hygieia_C.obj");
    //Model cube_import("assets/models/monkey/monkey.obj");
    Model cube_import("assets/models/cube/cube_imported.obj");
    cube_import.printMeshIndices();

    //cube_import.printMeshIndices();

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    unsigned int TextureID;

    TextureID = texture::create2D_RGB_Texture("dice.png");


    shaderProgram MainProgram("Main");
    shaderProgram OutlineProgram("Geometry");
    shaderProgram TextureProgram("Texture");
    shaderProgram DefaultProgram("Default");

    DefaultProgram.createShaders("Default.VS.glsl", "Default.FS.glsl");
    MainProgram.createShaders("BasicShader.VS.glsl", "BasicShader.FS.glsl");
    OutlineProgram.createShaders("GeometryDemonstration.VS.glsl", "GeometryDemonstration.FS.glsl", "GeometryDemonstration.GS.glsl");
    TextureProgram.createShaders("TextureShader.VS.glsl", "TextureShader.FS.glsl");

    //TestMesh.setGlDrawOption(GL_LINE_STRIP);


    primitives::pyramid pyramid1;
    App.inputManager.assignReferenceObject(&pyramid1);

    while (!glfwWindowShouldClose(App.appWindow))
    {
        App.processApplicationUpdates();
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        {
            pyramid1.translate(pyramid1.position);
            pyramid1.mesh.renderMesh(MainProgram, App.appCamera, pyramid1.modelTransform,glm::vec3(1.0f,0.5f, 0.8f));
            pyramid1.modelTransform = glm::mat4(1);

        }

        {

            glm::mat4 model = glm::mat4(1);
            pyramid1.translate(glm::vec3(-3.0f, 0.0f, 0.0f));
            //model[0][0] = 0.25f;
            //model[1][1] = 0.25f;
            //model[2][2] = 0.25f;
            cube_import.RenderModel(MainProgram, App.appCamera, model);

        }




        glfwSwapBuffers(App.appWindow);
        glfwPollEvents();
    }

    glfwTerminate();
}