#include "engine/input/InputManager.h"
#include "engine/core/Logger.h"
#include "engine/core/Application.h"
#include "engine/core/Window.h"

namespace Engine {

InputManager::InputManager()
{
    m_CurrentKeys.fill(false);
    m_PreviousKeys.fill(false);
    m_CurrentMouseButtons.fill(false);
    m_PreviousMouseButtons.fill(false);
}

void InputManager::Update()
{
    // Copy current state to previous
    m_PreviousKeys = m_CurrentKeys;
    m_PreviousMouseButtons = m_CurrentMouseButtons;

    // Reset deltas
    m_MouseDeltaX = 0.0f;
    m_MouseDeltaY = 0.0f;
    m_ScrollDelta = 0.0f;
}

void InputManager::ProcessEvent(const SDL_Event& event)
{
    switch (event.type) {
        case SDL_EVENT_KEY_DOWN:
            if (event.key.scancode < MAX_KEYS) {
                m_CurrentKeys[event.key.scancode] = true;
            }
            break;

        case SDL_EVENT_KEY_UP:
            if (event.key.scancode < MAX_KEYS) {
                m_CurrentKeys[event.key.scancode] = false;
            }
            break;

        case SDL_EVENT_MOUSE_BUTTON_DOWN:
            if (event.button.button < MAX_MOUSE_BUTTONS) {
                m_CurrentMouseButtons[event.button.button] = true;
            }
            break;

        case SDL_EVENT_MOUSE_BUTTON_UP:
            if (event.button.button < MAX_MOUSE_BUTTONS) {
                m_CurrentMouseButtons[event.button.button] = false;
            }
            break;

        case SDL_EVENT_MOUSE_MOTION:
            m_MouseX = event.motion.x;
            m_MouseY = event.motion.y;
            m_MouseDeltaX = event.motion.xrel;
            m_MouseDeltaY = event.motion.yrel;
            break;

        case SDL_EVENT_MOUSE_WHEEL:
            m_ScrollDelta = event.wheel.y;
            break;
    }
}

bool InputManager::IsKeyDown(KeyCode key) const
{
    int keyIndex = static_cast<int>(key);
    return keyIndex < MAX_KEYS && m_CurrentKeys[keyIndex];
}

bool InputManager::IsKeyPressed(KeyCode key) const
{
    int keyIndex = static_cast<int>(key);
    return keyIndex < MAX_KEYS && m_CurrentKeys[keyIndex] && !m_PreviousKeys[keyIndex];
}

bool InputManager::IsKeyReleased(KeyCode key) const
{
    int keyIndex = static_cast<int>(key);
    return keyIndex < MAX_KEYS && !m_CurrentKeys[keyIndex] && m_PreviousKeys[keyIndex];
}

bool InputManager::IsMouseButtonDown(MouseButton button) const
{
    int btnIndex = static_cast<int>(button);
    return btnIndex < MAX_MOUSE_BUTTONS && m_CurrentMouseButtons[btnIndex];
}

bool InputManager::IsMouseButtonPressed(MouseButton button) const
{
    int btnIndex = static_cast<int>(button);
    return btnIndex < MAX_MOUSE_BUTTONS && 
           m_CurrentMouseButtons[btnIndex] && 
           !m_PreviousMouseButtons[btnIndex];
}

bool InputManager::IsMouseButtonReleased(MouseButton button) const
{
    int btnIndex = static_cast<int>(button);
    return btnIndex < MAX_MOUSE_BUTTONS && 
           !m_CurrentMouseButtons[btnIndex] && 
           m_PreviousMouseButtons[btnIndex];
}

void InputManager::SetMouseCaptured(bool captured)
{
    m_MouseCaptured = captured;
    SDL_Window* window = Application::Get().GetWindow().GetNativeHandle();
    SDL_SetWindowRelativeMouseMode(window, captured);
}

} // namespace Engine
