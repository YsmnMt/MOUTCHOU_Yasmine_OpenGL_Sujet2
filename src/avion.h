#ifndef AVION_H
#define AVION_H

#include "glm/glm.hpp"

class Avion
{
public:
    Avion(glm::vec3 positionDepart, float angleDepart);

    //Les commandes du mode de contrôle de l'avion pour l'utilisateur

    void accelerer(float deltaTime);
    void ralentir(float deltaTime);
    void tourner(float deltaTime, float sens); //+1 = gauche, -1 = droite
    void incliner(float deltaTime, float sens); //+1 = monter, -1 = descendre
    void avancer(float deltaTime);

    glm::vec3 getPosition() const;
    float getVitesse() const;
    int getNombreCrashs() const;
    glm::vec3 getDirection() const;
    glm::mat4 getModelMatrix() const;

private:
    glm::vec3 position;
    float vitesse;
    float angleHorizontal;
    float angleVertical;
    float angleRoulis; //inclinaison des ailes lors d'un virage à gauche ou à droite
    float sensVirage;

    glm::vec3 positionInitiale;
    float angleInitial; //pour revenir au départ suite à un crash
    int nombreCrashs;
    void redemarrer();

    static constexpr float VITESSE_MIN = 10.0f;
    static constexpr float VITESSE_MAX = 50.0f;

    static constexpr float ANGLE_VERTICAL_MAX = 0.5f; //environ 30° vers le haut
    static constexpr float ANGLE_VERTICAL_MIN = -0.5f; //environ 30° vers le bas

    static constexpr float ACCELERATION = 15.0f;
    static constexpr float VITESSE_ROTATION = 0.8f;

    static constexpr float ROULIS_MAX = 0.5f;
    static constexpr float VITESSE_ROULIS = 3.0f;

    static constexpr float ALTITUDE_MIN = 3.0f; //altitude minimale, en dessous l'avion touche le sol
    static constexpr float ALTITUDE_MAX = 200.0f;

    static constexpr float DEMI_COTE_CARTE = 500.0f; //même valeur que la variable demiCote dans main.cpp
};

#endif // AVION_H
