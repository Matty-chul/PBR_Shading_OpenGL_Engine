#include <world/world.h>
#include <core/gui.h>
#include <world/primitives.h>
#include <world/model.h>



void world::initializeWorld() {
    //Application App;
    
    Application App(1600, 900);
    gui::startGui(App.appWindow);


    //Model cube_import("assets/models/Higia/Hygieia_C.obj");
    Model cube_import("assets/models/sphere/sphere.obj");
    //cube_import.printMeshIndices();
    //cube_import.CountTrianglesPerMesh();

    cube_import.setGLDrawOption(GL_LINE_STRIP);


    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    //unsigned int TextureID;

    //TextureID = texture::create2D_RGB_Texture("dice.png");


    shaderProgram MainProgram("Main");
    shaderProgram OutlineProgram("Geometry");
    shaderProgram TextureProgram("Texture");
    shaderProgram DefaultProgram("Default");

    DefaultProgram.createShaders("Default.VS.glsl", "Default.FS.glsl");
    MainProgram.createShaders("BasicShader.VS.glsl", "BasicShader.FS.glsl");
    OutlineProgram.createShaders("GeometryDemonstration.VS.glsl", "GeometryDemonstration.FS.glsl", "GeometryDemonstration.GS.glsl");
    TextureProgram.createShaders("TextureShader.VS.glsl", "TextureShader.FS.glsl");

    //TestMesh.setGlDrawOption(GL_LINE_STRIP);


    primitives::cube pyramid1;
    pyramid1.mesh.setGlDrawOption(GL_LINE_STRIP);
    App.inputManager.assignReferenceObject(&pyramid1);

    std::vector <Mesh>  testplanes;

    int nPlanes = 3;
    for (int i = 0; i < nPlanes; i++) {
        Mesh testplane;

        for (unsigned int j = 0; j < (5 * (i+1)); j++) {

            testplane.vertices.insert(
                testplane.vertices.end(),
                { Vertex(glm::vec3(-1.0f + j, 0.0f,  0.0f), glm::vec3(0), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec2(0.0f, 0.0f)),
                  Vertex(glm::vec3(-1.0f + j, 0.0f, -1.0f), glm::vec3(0), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec2(0.0f, 0.0f)),
                  Vertex(glm::vec3( 0.0f + j, 0.0f,  0.0f), glm::vec3(0), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec2(0.0f, 0.0f)),
                  Vertex(glm::vec3( 0.0f + j, 0.0f, -1.0f), glm::vec3(0), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec2(0.0f, 0.0f)) }
            );
            testplane.indices.insert(
                testplane.indices.end(),
                {
                    0 + j*2, 2 + j*2, 1 + j*2,
                    2 + j*2, 1 + j*2, 3 + j*2,
                }
                );
            testplane.setupMesh();
            //testplane.setGlDrawOption(GL_LINE_STRIP);
        }
        testplanes.insert(testplanes.end(),testplane);
    }

    while (!glfwWindowShouldClose(App.appWindow))
    {
        engineTime::computeDeltaTime();
        gui::newGuiFrame();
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


        {
            for ( int i = 0; i < nPlanes; i++) {
                glm::mat4 model = glm::mat4(1);
                glm::translate(model, glm::vec3(1.5f * i, 0.0f, 0.0f ));
                glm::scale(model, glm::vec3(0.5f * (i+1)));
                testplanes[i].renderMesh(MainProgram, App.appCamera, model, glm::vec3(0.0f, 0.0f, 0.0f + 0.1f * (i+1)));
            }
        }

        gui::renderGuiFrame();



        glfwSwapBuffers(App.appWindow);
        glfwPollEvents();
    }

    gui::terminateGui();
    glfwTerminate();
}