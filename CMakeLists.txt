cmake_minimum_required(VERSION 3.5)

project(tp1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(tp1 src/main.cpp
    src/renderer.h src/renderer.cpp
    src/vertexarray.h src/vertexarray.cpp
    src/shader.h src/shader.cpp
    src/vertexbuffer.h src/vertexbuffer.cpp
    shaders/SimpleVertexShader.vsh shaders/SimpleFragmentShader.fsh
    src/object.h src/object.cpp
    src/uvbuffer.h src/uvbuffer.cpp
    src/texture.h src/texture.cpp
    src/stb_image.h src/stb_image.cpp
    src/camera.h src/camera.cpp
    src/controls.h src/controls.cpp
    src/indexbuffer.h src/indexbuffer.cpp
    src/pointlight.h src/pointlight.cpp
    src/userinterface.h src/userinterface.cpp
    src/imgui/imgui.cpp src/imgui/imgui_draw.cpp src/imgui/imgui_tables.cpp src/imgui/imgui_widgets.cpp src/imgui/imgui_demo.cpp
    src/imgui/backends/imgui_impl_glfw.cpp src/imgui/backends/imgui_impl_opengl3.cpp
    src/avion.h src/avion.cpp
    src/avioncontrols.h src/avioncontrols.cpp
    README.md)

target_compile_definitions(tp1 PRIVATE DOSSIER_PROJET="${CMAKE_CURRENT_SOURCE_DIR}")

if(APPLE)
    find_package(glfw3 REQUIRED)
    find_package(GLEW REQUIRED)
    find_package(OpenGL REQUIRED)
    include_directories(/opt/homebrew/include /usr/local/include)
    add_compile_definitions(GL_SILENCE_DEPRECATION GLM_ENABLE_EXPERIMENTAL)
    target_link_libraries(tp1 glfw GLEW::GLEW OpenGL::GL)
else()
    target_link_libraries(tp1 glfw GLEW libGLEW.so libGLU.so libGL.so )
endif()

include(GNUInstallDirs)
install(TARGETS tp1
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)


