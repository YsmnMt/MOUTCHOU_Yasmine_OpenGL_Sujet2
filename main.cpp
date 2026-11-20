#include <iostream>

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "glm/glm.hpp"
#include <vector>

#include "vertexbuffer.h"
#include "vertexarray.h"
#include "shader.h"
#include "renderer.h"
#include "camera.h"
#include "navigationcontrols.h"
#include "pointlight.h"
#include "object.h"
#include "pointlight.h"
#include "fpscontrols.h"

using namespace std;

int main()
{

    /////////////////////////Initialisation de GLFW/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    if(!glfwInit()){
        fprintf(stderr, "Failed to initialize GLFW\n");
        return -1;
    }


    glfwWindowHint(GLFW_SAMPLES, 4); //antialiasing
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); //version 3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); //version core

    #ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    #endif

    /////////////////////////Ouverture de la fenêtre/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    //définition de la taille de la fenêtre
    int width;
    int height;

    GLFWmonitor* primary = glfwGetPrimaryMonitor();
    glfwGetMonitorWorkarea(primary,nullptr,nullptr, &width, &height);


    GLFWwindow* window = glfwCreateWindow(width,height,"OpenGL_API",NULL,NULL);
    glfwSwapInterval(1);
    if (window==NULL){
        fprintf(stderr, "Failed to open GLFW window. If you have an Intel GPU, they are not 3.3 compatible. Try the 2.1 version of the tutorials.\n");
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);



    /////////////////////////Initialisation de GLEW/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    //Initialise GLEW
    glewExperimental=true;
    if (glewInit() != GLEW_OK){
        fprintf(stderr, "Failed to initialize GLEW\n");
        return -1;
    }
    glEnable(GL_CULL_FACE);



    /////////////////////////Création du renderer, qui permettra de faire les dessins///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    VertexArray va;
    va.Bind();

    /////////////////////////Instenciation de la camera///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    Camera camera(width, height);
    //On ajoute les contrôles à la camera

    /////////////////////////Instenciation des shaders///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /////////////////////////On crée un Renderer/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    Renderer renderer;

    string path="/Users/ysmnmtch/Downloads/TP1_openGL/tp1";

    /////////////////////////On crée un Shader/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    Shader shader(path+"/SimpleVertexShader.vsh", path+"/SimpleFragmentShader.fsh");
    shader.Bind();

    /////////////////////////On crée la caméra/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    //On ajoute les contrôles à la camera

    camera.Bind(&shader);



    shader.Unbind();
    shader.Bind();

    Object o(path+"/suzanne.obj",path+"/texture_suzanne.png");
    //Object o(path+"/obj/dora1.obj",path+"/textures/dora1.png");
    //Object o2("/home/FGeniet/ENSG/2022-2023/OpenGL/opengl_api_tsi/obj/dora2.obj","/home/FGeniet/ENSG/2022-2023/OpenGL/opengl_api_tsi/textures/dora2.png");
    //Object o("/home/FGeniet/ENSG/2022-2023/OpenGL/opengl_api_tsi/obj/cube2.obj","/home/FGeniet/ENSG/2022-2023/OpenGL/opengl_api_tsi/textures/marbre.png");

    glm::mat4 p = camera.getProjectionMatrix();
    glm::mat4 v = camera.getViewMatrix();
    glm::mat4 m = o.getModelMatrix();

    glm::mat4 mvp = p*v*m;




    //shader.setUniformMat4f("MVP",mvp);

    shader.setUniformMat4f("MVP",mvp);
    shader.setUniformMat4f("M", m);

    PointLight pl(glm::vec3(0,0,15), glm::vec3(1,1,1), 50);
    pl.Bind(&shader);



    /////////////////////////On crée les contrôles/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    NavigationControls controls(window, &camera,&pl, &o);

    /////////////////////////Boucle de rendu/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


    // Assure que l'on peut capturer la touche d'échappement enfoncée ci-dessous
    glfwSetInputMode(window, GLFW_STICKY_KEYS, GL_TRUE);

    //On indique la couleur de fond
    glClearColor(0.0f, 0.0f, 0.4f, 0.0f);

    //On autorise les tests de profondeur

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    float lastTime = glfwGetTime();
    float currentTime, deltaTime;
    camera.Bind(&shader);

    while(glfwGetKey(window, GLFW_KEY_ESCAPE) != GLFW_PRESS && !glfwWindowShouldClose(window)){



        ////////////////On commence par update le temps///////////////

        renderer.Clear();



        currentTime = glfwGetTime();
        deltaTime = currentTime-lastTime;
        lastTime = currentTime;


        ////////////////On bouge la camera///////////////

        o.rotationAngles.y=currentTime;
        controls.update(deltaTime, &shader);
        camera.computeMatrices(width, height);
        p = camera.getProjectionMatrix();
        v = camera.getViewMatrix();
        m = o.getModelMatrix();




        shader.setUniformMat4f("MVP",p*v*m);
        shader.setUniformMat4f("M", m);

        ////////////////On dessine///////////////




        renderer.Draw(va, o, shader);



        ////////////////Partie rafraichissement de l'image et des évènements///////////////

        //Swap buffers : frame refresh
        glfwSwapBuffers(window);
        //get the events
        glfwPollEvents();
    }
    glfwTerminate();

    return 0;
}
