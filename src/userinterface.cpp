#include "userinterface.h"

UserInterface::UserInterface(PointLight *pl, Avion *avion, GLFWwindow* window):
    couleurAvion(1.0f, 1.0f, 1.0f), heure(9.0f), passageTemps(true), m_pl(pl), m_avion(avion)
{
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330 core");
    ImGui::StyleColorsDark();
}

UserInterface::~UserInterface()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void UserInterface::Draw()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    ImGui::Begin("Réglages", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
    ImGui::ColorEdit3("Couleur de l'avion",&couleurAvion.x);
    ImGui::SliderFloat("Puissance du soleil",&m_pl->power, 0.0f, 10000000.0f, "%.0f");
    ImGui::SliderFloat("Heure", &heure, 0.0f, 24.0f, "%.1f h");
    ImGui::Checkbox("Le temps passe", &passageTemps);

    //informations de vol
    glm::vec3 position = m_avion->getPosition();
    float longitude = position.x / 500.0f * 180.0f; //x de -500 à 500 donne une longitude de -180° à 180°
    float latitude = -position.z / 500.0f * 90.0f; //même principe que la ligne au-dessus mais pour z, donnant une latitude de -90 à 90 (le nord est du côté des z négatifs)

    ImGui::Separator(); //sépare les commandes et les informations de vol
    ImGui::Text("Vitesse actuelle : %.0f", m_avion->getVitesse());
    ImGui::Text("Altitude de vol : %.0f", position.y);
    ImGui::Text("Latitude : %.2f° %s", glm::abs(latitude), latitude >= 0 ? "N" : "S");
    ImGui::Text("Longitude : %.2f° %s", glm::abs(longitude), longitude >= 0 ? "E" : "O");
    ImGui::Text("Nombre de crashs : %d", m_avion->getNombreCrashs());
    ImGui::End();

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}
