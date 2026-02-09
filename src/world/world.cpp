#include <world/world.h>



void world::initializeWorld() {
    //Application App;
    
    Application App(1600, 900);

    gui engineGui;
    engineGui.startGui(App.appWindow);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);




    std::map<std::string, shaderProgram> Programs;

    {
        shaderProgram DefaultProgram("Default");
        DefaultProgram.createShaders("Default.VS.glsl", "Default.FS.glsl");
        Programs["Default"] = DefaultProgram;
    }

    {
        shaderProgram BasicProgram("Basic");
        BasicProgram.createShaders("BasicShader.VS.glsl", "BasicShader.FS.glsl");
        Programs["Basic"] = BasicProgram;
    }

    {
        shaderProgram GeometryProgram("Geometry");
        GeometryProgram.createShaders("GeometryDemonstration.VS.glsl", "GeometryDemonstration.FS.glsl", "GeometryDemonstration.GS.glsl");
        Programs["Geometry"] = GeometryProgram;
    }

    {
        shaderProgram TextureProgram("Texture");
        TextureProgram.createShaders("TextureShader.VS.glsl", "TextureShader.FS.glsl");
        Programs["Texture"] = TextureProgram;
    }
    

    //TestMesh.setGlDrawOption(GL_LINE_STRIP);


    sceneObject CubeObject;
    //sceneObject ImportedObject("assets/models/Higia/Hygieia_C.obj");
    //sceneObject ImportedObject("assets/models/70-boschwasher/BOSCH WLG.obj");
    sceneObject ImportedObject("assets/models/sphere/sphere.obj");

    //ImportedObject.setGLDrawOption(GL_LINE_STRIP);
    CubeObject.loadFromPrimitive(CUBE);


    primitives::cube pyramid1;
    pyramid1.mesh.setGlDrawOption(GL_LINE_STRIP);
    App.inputManager.assignReferenceObject(&pyramid1);

    std::vector<sceneObject> CubeGrid;
    //unsigned int CubeLength = 4;
    unsigned int CubeWidth  = 5;

    for (unsigned int i = 0; i < CubeWidth;i++) {
        sceneObject Cube;
        Cube.loadFromPrimitive(CUBE);
        Cube.setObjectPosition(glm::vec3(0.0f + i*2, 0.0f, 0.0f));
        Cube.setObjectColor(glm::vec3(0.0f + 0.2f * i, 0.0f + 0.08f*i, 0.0f));
        Cube.setObjectName(Cube.getObjectName() + "_" + std::to_string(i));
        CubeGrid.push_back(Cube);
    }

    CubeGrid.push_back(ImportedObject);

    while (!glfwWindowShouldClose(App.appWindow))
    {
        engineTime::computeDeltaTime();
        engineGui.newGuiFrame(CubeGrid);
        App.processApplicationUpdates();
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        {
            pyramid1.translate(pyramid1.position);
            pyramid1.scale(glm::vec3(1.01f));
            pyramid1.mesh.renderMesh(Programs["Basic"], App.appCamera, pyramid1.modelTransform, glm::vec3(1.0f, 0.5f, 0.8f));
            pyramid1.modelTransform = glm::mat4(1);

        }

        for (unsigned int i = 0; i < CubeWidth; i++) {
            CubeGrid[i].Render(Programs["Basic"], App.appCamera);
        }

        ImportedObject.Render(Programs["Basic"], App.appCamera);

        engineGui.renderGuiFrame();



        glfwSwapBuffers(App.appWindow);
        glfwPollEvents();
    }

    engineGui.terminateGui();
    glfwTerminate();
}