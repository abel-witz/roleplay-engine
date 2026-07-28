#ifndef INPUT_H
#define INPUT_H

#include <GLFW/glfw3.h>

class Input {
public:
    struct KeyState {
        bool pressed;
        bool released;
        bool held;
    };

private:
    float lastMouseX;
    float lastMouseY;
    float mouseX;
    float mouseY;
    float scrollOffsetX;
    float scrollOffsetY;
    KeyState keyStates[GLFW_KEY_LAST + 1];

public:
    void SetMousePosition(float x, float y);
    void SetScrollOffset(float x, float y);
    void UpdateKey(int key, bool held);
};

#endif