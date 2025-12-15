#pragma once

#include <SDL3/SDL.h>
#include <unordered_map>
#include <array>

namespace Engine {

enum class KeyCode {
    // Letters
    A = SDL_SCANCODE_A, B = SDL_SCANCODE_B, C = SDL_SCANCODE_C,
    D = SDL_SCANCODE_D, E = SDL_SCANCODE_E, F = SDL_SCANCODE_F,
    G = SDL_SCANCODE_G, H = SDL_SCANCODE_H, I = SDL_SCANCODE_I,
    J = SDL_SCANCODE_J, K = SDL_SCANCODE_K, L = SDL_SCANCODE_L,
    M = SDL_SCANCODE_M, N = SDL_SCANCODE_N, O = SDL_SCANCODE_O,
    P = SDL_SCANCODE_P, Q = SDL_SCANCODE_Q, R = SDL_SCANCODE_R,
    S = SDL_SCANCODE_S, T = SDL_SCANCODE_T, U = SDL_SCANCODE_U,
    V = SDL_SCANCODE_V, W = SDL_SCANCODE_W, X = SDL_SCANCODE_X,
    Y = SDL_SCANCODE_Y, Z = SDL_SCANCODE_Z,

    // Numbers
    Num0 = SDL_SCANCODE_0, Num1 = SDL_SCANCODE_1, Num2 = SDL_SCANCODE_2,
    Num3 = SDL_SCANCODE_3, Num4 = SDL_SCANCODE_4, Num5 = SDL_SCANCODE_5,
    Num6 = SDL_SCANCODE_6, Num7 = SDL_SCANCODE_7, Num8 = SDL_SCANCODE_8,
    Num9 = SDL_SCANCODE_9,

    // Function keys
    F1 = SDL_SCANCODE_F1, F2 = SDL_SCANCODE_F2, F3 = SDL_SCANCODE_F3,
    F4 = SDL_SCANCODE_F4, F5 = SDL_SCANCODE_F5, F6 = SDL_SCANCODE_F6,
    F7 = SDL_SCANCODE_F7, F8 = SDL_SCANCODE_F8, F9 = SDL_SCANCODE_F9,
    F10 = SDL_SCANCODE_F10, F11 = SDL_SCANCODE_F11, F12 = SDL_SCANCODE_F12,

    // Special keys
    Space = SDL_SCANCODE_SPACE,
    Enter = SDL_SCANCODE_RETURN,
    Escape = SDL_SCANCODE_ESCAPE,
    Tab = SDL_SCANCODE_TAB,
    Backspace = SDL_SCANCODE_BACKSPACE,
    
    // Modifiers
    LeftShift = SDL_SCANCODE_LSHIFT,
    RightShift = SDL_SCANCODE_RSHIFT,
    LeftCtrl = SDL_SCANCODE_LCTRL,
    RightCtrl = SDL_SCANCODE_RCTRL,
    LeftAlt = SDL_SCANCODE_LALT,
    RightAlt = SDL_SCANCODE_RALT,

    // Arrow keys
    Up = SDL_SCANCODE_UP,
    Down = SDL_SCANCODE_DOWN,
    Left = SDL_SCANCODE_LEFT,
    Right = SDL_SCANCODE_RIGHT
};

enum class MouseButton {
    Left = 1,
    Middle = 2,
    Right = 3
};

class InputManager {
public:
    InputManager();
    ~InputManager() = default;

    void Update();
    void ProcessEvent(const SDL_Event& event);

    // Keyboard
    bool IsKeyDown(KeyCode key) const;
    bool IsKeyPressed(KeyCode key) const;  // Just pressed this frame
    bool IsKeyReleased(KeyCode key) const; // Just released this frame

    // Mouse
    bool IsMouseButtonDown(MouseButton button) const;
    bool IsMouseButtonPressed(MouseButton button) const;
    bool IsMouseButtonReleased(MouseButton button) const;

    float GetMouseX() const { return m_MouseX; }
    float GetMouseY() const { return m_MouseY; }
    float GetMouseDeltaX() const { return m_MouseDeltaX; }
    float GetMouseDeltaY() const { return m_MouseDeltaY; }
    float GetScrollDelta() const { return m_ScrollDelta; }

    void SetMouseCaptured(bool captured);
    bool IsMouseCaptured() const { return m_MouseCaptured; }

private:
    static constexpr int MAX_KEYS = 512;
    static constexpr int MAX_MOUSE_BUTTONS = 8;

    std::array<bool, MAX_KEYS> m_CurrentKeys{};
    std::array<bool, MAX_KEYS> m_PreviousKeys{};
    
    std::array<bool, MAX_MOUSE_BUTTONS> m_CurrentMouseButtons{};
    std::array<bool, MAX_MOUSE_BUTTONS> m_PreviousMouseButtons{};

    float m_MouseX = 0.0f;
    float m_MouseY = 0.0f;
    float m_MouseDeltaX = 0.0f;
    float m_MouseDeltaY = 0.0f;
    float m_ScrollDelta = 0.0f;

    bool m_MouseCaptured = false;
};

} // namespace Engine
