#include <world/world.h>
#include <world/primitives.h>


void world::initializeWorld() {
    //Application App;
    Application App(1600, 900);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    unsigned int TextureID;

    TextureID = texture::create2D_RGB_Texture("dice.png");



    shaderProgram MainProgram("Main");
    shaderProgram OutlineProgram("Geometry");
    shaderProgram TextureProgram("Texture");

    MainProgram.createShaders("BasicShader.VS.glsl", "BasicShader.FS.glsl");
    OutlineProgram.createShaders("GeometryDemonstration.VS.glsl", "GeometryDemonstration.FS.glsl", "GeometryDemonstration.GS.glsl");
    TextureProgram.createShaders("TextureShader.VS.glsl", "TextureShader.FS.glsl");

    //TestMesh.setGlDrawOption(GL_LINE_STRIP);

    primitives::plane plane1;
    primitives::pyramid pyramid1, pyramid2;

    pyramid2.color = ORANGE;

    App.inputManager.assignReferenceObject(&pyramid1);

    while (!glfwWindowShouldClose(App.appWindow))
    {
        App.processApplicationUpdates();
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


        pyramid1.translate(pyramid1.position);
        pyramid1.rotate((float)glfwGetTime() * glm::radians(60.0f),glm::vec3(0.0f,1.0f,0.0f));

        pyramid2.translate(pyramid2.position);
        pyramid2.translate(glm::vec3(0.0f, 0.0f, 3.0f), &pyramid1);
        pyramid2.scale(glm::vec3(0.4f));

        pyramid1.mesh.renderMesh(MainProgram, App.appCamera, pyramid1.modelTransform, pyramid1.color);
        pyramid2.mesh.renderMesh(MainProgram, App.appCamera, pyramid2.modelTransform, pyramid2.color);

        pyramid1.modelTransform = glm::mat4(1);
        pyramid2.modelTransform = glm::mat4(1);


        {
            glm::mat4 model = glm::mat4(1);
            model = glm::translate(model, glm::vec3(6.0f, 0.0f, 0.0f));
            //model = glm::rotate(model, (float)glfwGetTime() * glm::radians(60.0f), glm::vec3(0.0f, 1.0f, 0.0f));
            model = glm::scale(model, glm::vec3(1.5f));
            plane1.mesh.renderMesh(TextureProgram, App.appCamera, model);
        }




        glfwSwapBuffers(App.appWindow);
        glfwPollEvents();
    }

    glfwTerminate();
}