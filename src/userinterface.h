#ifndef USERINTERFACE_H
#define USERINTERFACE_H

#include "pointlight.h"
#include "avion.h"
#include "imgui/imgui.h"
#include "imgui/backends/imgui_impl_glfw.h"
#include "imgui/backends/imgui_impl_opengl3.h"

class UserInterface
{
public:
    UserInterface(PointLight *pl, Avion *avion, GLFWwindow* window);
    ~UserInterface();

    void Draw();

    glm::vec3 couleurAvion;
    float heure;
    bool passageTemps; //cochée (true) : l'heure avance automatiquement; décochée (false): on la règle à la main

private:
    PointLight *m_pl;
    Avion *m_avion;
};

#endif // USERINTERFACE_H
