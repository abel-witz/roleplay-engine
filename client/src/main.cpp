#include <enet/enet.h>
#include <glad/glad.h>
#include <iostream>
#include "game/game.h"
#include "graphics/shader.h"
#include <GLFW/glfw3.h>
#include <RmlUi/Core.h>
#include "RmlUi_Renderer_GL3.h"
#include "RmlUi_Platform_GLFW.h"

Game game;

void mouse_callback(GLFWwindow *window, double xpos, double ypos);
void mouse_button_callback(GLFWwindow *window, int button, int action, int mods);
void scroll_callback(GLFWwindow *window, double xoffset, double yoffset);
void process_input(GLFWwindow *window);

struct ApplicationData
{
    bool show_text = true;
    Rml::String animal = "dog";
} my_data;

int main(void)
{
    if (enet_initialize() != 0)
    {
        fprintf(stderr, "An error occurred while initializing ENet.\n");
        return EXIT_FAILURE;
    }
    atexit(enet_deinitialize);

    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    GLFWwindow *window = glfwCreateWindow(1920, 1131, "Roleplay Engine", NULL, NULL);
    if (!window)
    {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGL())
    {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        glfwTerminate();
        return -1;
    }

    glViewport(0, 0, 1920, 1131);
    glfwMakeContextCurrent(window);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);
    glfwSetKeyCallback(window, [](GLFWwindow* window, int key, int scancode, int action, int mods) {
        RmlGLFW::ProcessKeyCallback(Rml::GetContext("main"), key, action, mods);
    });

    glfwSetCharCallback(window, [](GLFWwindow* window, unsigned int codepoint) {
        RmlGLFW::ProcessCharCallback(Rml::GetContext("main"), codepoint);
    });
    glfwSetCursorEnterCallback(window, [](GLFWwindow* window, int entered) {
    RmlGLFW::ProcessCursorEnterCallback(Rml::GetContext("main"), entered);
});
    glfwSetScrollCallback(window, scroll_callback);
    glEnable(GL_DEPTH_TEST);
    //glDisable(GL_CULL_FACE);
    glDepthFunc(GL_LESS);

    RenderInterface_GL3 renderInterface;
    renderInterface.SetViewport(1920, 1131);
    Rml::SetRenderInterface(&renderInterface);

    SystemInterface_GLFW platform;
    platform.SetWindow(window);
    Rml::SetSystemInterface(&platform);

    Rml::Initialise();
    Rml::Context *context = Rml::CreateContext("main", Rml::Vector2i(1920, 1131), &renderInterface);
    context->EnableMouseCursor(true);

    Rml::LoadFontFace("./assets/LatoLatin-Regular.ttf");
    Rml::LoadFontFace("./assets/NotoEmoji-Regular.ttf", true);

    // Set up data bindings to synchronize application data.
    if (Rml::DataModelConstructor constructor = context->CreateDataModel("animals"))
    {
        constructor.Bind("show_text", &my_data.show_text);
        constructor.Bind("animal", &my_data.animal);
    }

    Rml::ElementDocument *document = context->LoadDocument("./assets/demo.rml");
    if (document)
        document->Show();

    // Replace and style some text in the loaded document.
    Rml::Element *element = document->GetElementById("world");
    element->SetInnerRML(reinterpret_cast<const char *>(u8"🌍"));
    element->SetProperty("font-size", "1.5em");

    Shader shader("./assets/shaders/vertex_shader.glsl", "./assets/shaders/fragment_shader.glsl");
    game.SetShader(&shader);

    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();
        context->Update();
        process_input(window);
        
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        game.Update();
        shader.use();
        game.Draw();
        
        renderInterface.BeginFrame();
        context->Render();
        renderInterface.EndFrame();

        glfwSwapBuffers(window);
    }
    document->Close();
    Rml::Shutdown();
    glfwTerminate();
    return 0;
}

void mouse_callback(GLFWwindow *window, double xpos, double ypos)
{
    game.GetInput().SetMousePosition(xpos, ypos);
    RmlGLFW::ProcessCursorPosCallback(Rml::GetContext("main"), window, xpos, ypos, 0);
}

void mouse_button_callback(GLFWwindow *window, int button, int action, int mods)
{
    RmlGLFW::ProcessMouseButtonCallback(Rml::GetContext("main"), button, action, mods);
}

void scroll_callback(GLFWwindow *window, double xoffset, double yoffset)
{
    game.GetInput().SetScrollOffset(xoffset, yoffset);
}

void process_input(GLFWwindow *window)
{
    for (int key = 0; key <= GLFW_KEY_LAST; ++key)
    {
        int state = glfwGetKey(window, key);
        bool held = (state == GLFW_PRESS || state == GLFW_REPEAT);
        game.GetInput().UpdateKey(key, held);
    }
}