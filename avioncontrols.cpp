#include "avioncontrols.h"

AvionControls::AvionControls(GLFWwindow *window, Camera *camera, Avion *avion)
    : Controls(window, camera), m_Avion(avion)
{
}

void AvionControls::update(float deltaTime, Shader *shader)
{
    //Touches pour augmenter la vitesse : Z ou ↑
    if (glfwGetKey(m_Window, GLFW_KEY_W)==GLFW_PRESS
        || glfwGetKey(m_Window, GLFW_KEY_Z)==GLFW_PRESS
        || glfwGetKey(m_Window, GLFW_KEY_UP)==GLFW_PRESS)
        m_Avion->accelerer(deltaTime);

    //Touches pour diminuer la vitesse : S ou ↓
    if (glfwGetKey(m_Window, GLFW_KEY_S)==GLFW_PRESS
        || glfwGetKey(m_Window, GLFW_KEY_DOWN)==GLFW_PRESS)
       m_Avion->ralentir(deltaTime);

    //Touches pour tourner l'avion vers la gauche : Q ou ←
    if (glfwGetKey(m_Window, GLFW_KEY_A)==GLFW_PRESS
        || glfwGetKey(m_Window, GLFW_KEY_Q)==GLFW_PRESS
        || glfwGetKey(m_Window, GLFW_KEY_LEFT)==GLFW_PRESS)
        m_Avion->tourner(deltaTime, 1.0f);

    //Touches pour tourner l'avion vers la droite : D ou →
    if (glfwGetKey(m_Window, GLFW_KEY_D)==GLFW_PRESS
        || glfwGetKey(m_Window, GLFW_KEY_RIGHT)==GLFW_PRESS)
        m_Avion->tourner(deltaTime, -1.0f);

    //Touche pour incliner l'avion vers le haut : barre d'espace
    if (glfwGetKey(m_Window, GLFW_KEY_SPACE)==GLFW_PRESS)
        m_Avion->incliner(deltaTime, 1.0f);

    //Touche pour incliner l'avion vers le bas : shift (gauche ou droite)
    if (glfwGetKey(m_Window, GLFW_KEY_LEFT_SHIFT)==GLFW_PRESS
        || glfwGetKey(m_Window, GLFW_KEY_RIGHT_SHIFT)==GLFW_PRESS)
        m_Avion->incliner(deltaTime, -1.0f);

    m_Avion->avancer(deltaTime); //Ligne nécessaire afin que l'avion avance en tout temps, même sans toucher aux commandes

    /////////////////////////Mise en place de la caméra//////////////////////////

    //Caméra derrière et au-dessus de l'avion
    glm::vec3 positionAvion = m_Avion->getPosition();
    glm::vec3 directionAvion = m_Avion->getDirection();
    m_Camera->position = positionAvion - directionAvion * DISTANCE_CAMERA +
                         glm::vec3(0, HAUTEUR_CAMERA, 0);

    //Caméra qui tourne vers l'avion
    glm::vec3 visionCam = glm::normalize(positionAvion - m_Camera->position);
    m_Camera->horizontalAngle = atan2(visionCam.x, visionCam.z);
    m_Camera->verticalAngle = asin(visionCam.y);

    shader->setUniform3fv("ambiantLight", glm::vec3(0.2, 0.2, 0.2));
}
