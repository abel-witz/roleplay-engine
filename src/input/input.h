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
    float oldMouseX;
    float oldMouseY;
    float mouseX;
    float mouseY;
    float scrollOffsetX;
    float scrollOffsetY;
    KeyState keyStates[GLFW_KEY_LAST + 1];

public:
    bool IsKeyHeld(int key);
    void SetMousePosition(float x, float y);
    void GetMousePosition(float& x, float& y);
    void GetMouseOffset(float& deltaX, float& deltaY);
    void SetScrollOffset(float x, float y);
    void UpdateKey(int key, bool held);

    void Update();
};

#endif