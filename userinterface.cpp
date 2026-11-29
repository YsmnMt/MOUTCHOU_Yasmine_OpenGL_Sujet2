#include "userinterface.h"

UserInterface::UserInterface(PointLight *pl, GLFWwindow* window):
    couleurAvion(1.0f, 1.0f, 1.0f), heure(9.0f), passageTemps(true), m_pl(pl)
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
    ImGui::End();

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}
