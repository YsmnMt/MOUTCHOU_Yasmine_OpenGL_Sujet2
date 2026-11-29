#ifndef AVIONCONTROLS_H
#define AVIONCONTROLS_H

#include "controls.h"
#include "avion.h"

class AvionControls : public Controls
{
public:
    AvionControls(GLFWwindow* window, Camera *camera, Avion *avion);
    void update(float deltaTime, Shader *shader);

private:
    Avion *m_Avion;
    static constexpr float DISTANCE_CAMERA = 40.0f; //distance de la caméra derrière l'avion
    static constexpr float HAUTEUR_CAMERA = 10.0f; //distance de la caméra au-dessus de l'avion
};

#endif // AVIONCONTROLS_H
