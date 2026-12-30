#pragma once
#include <RmlUi/Core.h>
#include "RmlUi_Renderer_GL3.h"
#include "RmlUi_Platform_GLFW.h"

class MainMenu {
private:
    struct ApplicationData
    {
        bool show_text = true;
        Rml::String animal = "dog";
    } my_data;
    
    Rml::ElementDocument* document;
    Rml::Context* context;
public:
    MainMenu(Rml::Context* context);
    ~MainMenu();
};