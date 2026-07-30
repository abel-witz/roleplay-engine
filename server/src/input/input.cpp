#include "input.h"

void Input::SetMousePosition(float x, float y) {
    mouseX = x;
    mouseY = y;
}

void Input::GetMousePosition(float& x, float& y) {
    x = mouseX;
    y = mouseY;
}

void Input::GetMouseOffset(float& deltaX, float& deltaY) {
    deltaX = mouseX - oldMouseX;
    deltaY = mouseY - oldMouseY;
}

void Input::UpdateKey(int key, bool held) {
    if (keyStates[key].held != held) {
        if (held) {
            keyStates[key].pressed = true;
            keyStates[key].released = false;
        } else {
            keyStates[key].pressed = false;
            keyStates[key].released = true;
        }
    } else {
        keyStates[key].pressed = false;
        keyStates[key].released = false;
    }

    keyStates[key].held = held;
}

void Input::SetScrollOffset(float x, float y) {
    scrollOffsetX = x;
    scrollOffsetY = y;
}

bool Input::IsKeyHeld(int key) {
    return keyStates[key].held;
}

void Input::Update() {
    scrollOffsetX = 0.0f;
    scrollOffsetY = 0.0f;
    oldMouseX = mouseX;
    oldMouseY = mouseY;
}