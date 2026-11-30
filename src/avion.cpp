#include "avion.h"
#include <algorithm>
#include <cmath>
#include "glm/gtc/matrix_transform.hpp"

Avion::Avion(glm::vec3 positionDepart, float angleDepart) :
    position(positionDepart), vitesse(VITESSE_MIN), angleHorizontal(angleDepart), angleVertical(0.0f), angleRoulis(0.0f), sensVirage(0.0f),
    positionInitiale(positionDepart), angleInitial(angleDepart), nombreCrashs(0)
{
}

//Méthode afin que la vitesse augmente mais ne dépasse jamais la vitesse max définie dans avion.h
void Avion::accelerer(float deltaTime)
{
    vitesse = std::min(vitesse + ACCELERATION * deltaTime, VITESSE_MAX);
}

void Avion::ralentir(float deltaTime)
{
    vitesse = std::max(vitesse - ACCELERATION * deltaTime, VITESSE_MIN);
}

void Avion::tourner(float deltaTime, float sens)
{
    angleHorizontal += sens * VITESSE_ROTATION * deltaTime;
    sensVirage = sens;
}

void Avion::incliner(float deltaTime, float sens)
{
    angleVertical = glm::clamp(angleVertical + sens * VITESSE_ROTATION * deltaTime,
                               ANGLE_VERTICAL_MIN, ANGLE_VERTICAL_MAX);
}

//L'avion avance tout droit dans la direction vers laquelle son nez pointe
void Avion::avancer(float deltaTime)
{
    float roulisCible = -sensVirage * ROULIS_MAX; //l'inclinaison visée de l'avion, environ 30° d'un côté et 0 si l'utilisateur ne tourne pas l'avion
    angleRoulis += (roulisCible - angleRoulis) * std::min(1.0f, VITESSE_ROULIS * deltaTime);
    sensVirage = 0.0f;
    position += getDirection() * vitesse * deltaTime;
    position.y = std::min(position.y, ALTITUDE_MAX);

    //passage d'un pôle : on ressort 180° de longitude plus loin (en repartant dans l'autre sens)
    if (position.z < -DEMI_COTE_CARTE || position.z > DEMI_COTE_CARTE)
    {
        position.z = glm::clamp(position.z, -DEMI_COTE_CARTE, DEMI_COTE_CARTE);
        position.x += DEMI_COTE_CARTE;
        angleHorizontal += 3.14f;
    }

    //passage est-ouest : en sortant d'un côté du plan, on revient par le côté opposé
    if(position.x > DEMI_COTE_CARTE)
        position.x -= 2.0f * DEMI_COTE_CARTE;
    if(position.x < -DEMI_COTE_CARTE)
        position.x += 2.0f * DEMI_COTE_CARTE;

    //crash car l'avion touche le sol
    if(position.y < ALTITUDE_MIN)
        redemarrer();
}

void Avion::redemarrer()
{
    position = positionInitiale;
    angleHorizontal = angleInitial;
    angleVertical = 0.0f;
    angleRoulis = 0.0f;
    vitesse = VITESSE_MIN;
    nombreCrashs++;
}

glm::vec3 Avion::getPosition() const
{
    return position;
}

float Avion::getVitesse() const
{
    return vitesse;
}

int Avion::getNombreCrashs() const
{
    return nombreCrashs;
}

//Méthode qui transforme les deux angles en la direction vers laquelle pointe le nez de l'avion
glm::vec3 Avion::getDirection() const
{
    return glm::vec3(cos(angleVertical) * sin(angleHorizontal),
                     sin(angleVertical),
                     cos(angleVertical) * cos(angleHorizontal));
}

//Matrice qui place et oriente l'avion avant le dessin de celui-ci
glm::mat4 Avion::getModelMatrix() const
{
    glm::mat4 m=glm::translate(glm::mat4(1.0f), position);
    m = glm::rotate(m, angleHorizontal, glm::vec3(0, 1, 0));
    m = glm::rotate(m, -angleVertical, glm::vec3(1, 0, 0));
    m = glm::rotate(m, angleRoulis, glm::vec3(0, 0, 1));
    m = glm::rotate(m, -3.14f/2.0f, glm::vec3(0, 1, 0));
    return m;
}

