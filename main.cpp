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
#include "pointlight.h"
#include "object.h"
#include "avion.h"
#include "avioncontrols.h"
#include "userinterface.h"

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

    Object modeleAvion(path+"/avion_ligne.obj",path+"/avion_bryanair.png");
    Avion avion(glm::vec3(0, 50, 0));

    /////////////////////////On crée le sol/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    float demiCote = 500.0f;

    //Mis en place des sommets

    std::vector<glm::vec3> solSommets = {
        glm::vec3(-demiCote, 0, -demiCote), glm::vec3(-demiCote, 0, demiCote), glm::vec3( demiCote, 0, demiCote),
        glm::vec3(-demiCote, 0, -demiCote), glm::vec3( demiCote, 0, demiCote), glm::vec3( demiCote, 0, -demiCote)
    };

    std::vector<glm::vec2> solUV = {
        glm::vec2(0, 1), glm::vec2(0, 0), glm::vec2(1, 0),
        glm::vec2(0, 1), glm::vec2(1, 0), glm::vec2(1, 1)
    };

    //Mis en place des normales du sol

    std::vector<glm::vec3> solNormales(6, glm::vec3(0, 1, 0));

    Object sol(solSommets, solUV, solNormales, path+ "/carteMonde_Nasa-Topo.jpg");

    glm::mat4 p = camera.getProjectionMatrix();
    glm::mat4 v = camera.getViewMatrix();
    glm::mat4 m = avion.getModelMatrix();

    glm::mat4 mvp = p*v*m;

    shader.setUniformMat4f("MVP",mvp);
    shader.setUniformMat4f("M", m);

     /////////////////////////On crée le soleil, la lumière ponctuelle autour du plan/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    const float rayonSoleil = 2000.0f;
    const float heuresParSeconde = 24.0f/60.0f;

    PointLight soleil(glm::vec3(rayonSoleil, 0, 0), glm::vec3(1, 1, 1), 4000000.0f);

    UserInterface reglages(&soleil, window);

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

    AvionControls pilotage(window, &camera, &avion);

    while(glfwGetKey(window, GLFW_KEY_ESCAPE) != GLFW_PRESS && !glfwWindowShouldClose(window)){

        ////////////////On commence par update le temps///////////////

        renderer.Clear();

        currentTime = glfwGetTime();
        deltaTime = currentTime-lastTime;
        lastTime = currentTime;

        ////////////////On met à jour le soleil, l'avion et la caméra///////////////

        if(reglages.passageTemps)
            reglages.heure += heuresParSeconde * deltaTime;
        if(reglages.heure >= 24.0f)
            reglages.heure -= 24.0f;

        float angleSoleil = (reglages.heure - 6.0f)/24.0f * 2.0f * 3.14f;

        soleil.position = glm::vec3(rayonSoleil * cos(angleSoleil), rayonSoleil * sin(angleSoleil), 0);
        soleil.Bind(&shader);
        pilotage.update(deltaTime, &shader);
        camera.computeMatrices(width, height);
        camera.Bind(&shader);

        p = camera.getProjectionMatrix();
        v = camera.getViewMatrix();
        m = avion.getModelMatrix();

        shader.setUniformMat4f("MVP",p*v*m);
        shader.setUniformMat4f("M", m);

        ////////////////On dessine///////////////

        shader.setUniform3fv("objectColor", reglages.couleurAvion);

        renderer.Draw(va, modeleAvion, shader);

        ////////////////Dessin du sol///////////////

        glm::mat4 matSol = sol.getModelMatrix();
        shader.setUniformMat4f("MVP", p*v*matSol);
        shader.setUniformMat4f("M", matSol);
        shader.setUniform3fv("objectColor", glm::vec3(1, 1, 1)); //afin que la carte garde ses vraies couleurs, choix du blanc

        renderer.Draw(va, sol, shader);

        reglages.Draw(); //l'interface est dessinée à la fin pour qu'elle reste au-dessus de la scène

        ////////////////Partie rafraichissement de l'image et des évènements///////////////

        //Swap buffers : frame refresh
        glfwSwapBuffers(window);
        //get the events
        glfwPollEvents();
    }
    glfwTerminate();

    return 0;
}
