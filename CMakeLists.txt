cmake_minimum_required(VERSION 3.5)

project(tp1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(tp1 main.cpp
    renderer.h renderer.cpp
    vertexarray.h vertexarray.cpp
    shader.h shader.cpp
    vertexbuffer.h vertexbuffer.cpp
    SimpleVertexShader.vsh SimpleFragmentShader.fsh
    object.h object.cpp
    uvbuffer.h uvbuffer.cpp
    texture.h texture.cpp
    stb_image.h stb_image.cpp
    camera.h camera.cpp
    controls.h controls.cpp
    navigationcontrols.h navigationcontrols.cpp
    fpscontrols.h fpscontrols.cpp
    indexbuffer.h indexbuffer.cpp
    pointlight.h pointlight.cpp
    userinterface.h userinterface.cpp
    imgui/imgui.cpp imgui/imgui_draw.cpp imgui/imgui_tables.cpp imgui/imgui_widgets.cpp imgui/imgui_demo.cpp
    imgui/backends/imgui_impl_glfw.cpp imgui/backends/imgui_impl_opengl3.cpp
    avion.h avion.cpp
    avioncontrols.h avioncontrols.cpp)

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


