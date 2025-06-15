#include <GLFW/glfw3.h>

#include "GameManager.h"

#include "InputManager.h"

void InputManager::UpdateKeyBindings(EGameState turn)
{
    switch (turn)
    {
    case EGameState::eMainMenu:
        mKeyBindings = mMainMenuKeyBindings;
        break;
    case EGameState::eGameplayPlayerOne:
        mKeyBindings = mPlayerOneKeyBindings;
        break;
    case EGameState::eGameplayPlayerTwo:
        mKeyBindings = mPlayerTwoKeyBindings;
        break;
    case EGameState::ePauseMenu:
        mKeyBindings = mPauseMenuKeyBindings;
        break;
    case EGameState::eGameOver:
        mKeyBindings = mGameOverKeyBindings;
        break;
    case EGameState::eNone:
        break;
    default:
        break;
    }
}

void InputManager::InvokeBinding(const auto& bind, EInputEventType type)
{
	if (bind.actionCommand[int(type)]) bind.actionCommand[int(type)]->Execute();
	if (bind.functionCommand_f[int(type)]) bind.functionCommand_f[int(type)]();
}

bool InputManager::IsKeyDown(int key)
{
	return !mPreviousKeys[key] && mCurrentKeys[key];
}

bool InputManager::IsKeyHold(int key)
{
	return mPreviousKeys[key] && mCurrentKeys[key];
}

bool InputManager::IsKeyReleased(int key)
{
	return mPreviousKeys[key] && !mCurrentKeys[key];
}

void InputManager::iInit()
{
    UpdateKeyBindings(GameManager::GetInstance().GetGameState().GetEnumState(ETrasition::eCurrent));
}

void InputManager::iUpdate()
{
    mPreviousKeys = mCurrentKeys;

    for (int key = 0; key < GLFW_KEY_LAST; ++key)
    {
        mCurrentKeys[key] = glfwGetKey(GameManager::GetInstance().GetWindow(), key) == GLFW_PRESS;

        if (mKeyBindings.count(key))
        {
            const auto& binding = mKeyBindings[key];

            if (IsKeyDown(key)) InvokeBinding(binding, EInputEventType::ePress);
            if (IsKeyHold(key)) InvokeBinding(binding, EInputEventType::eHold);
            if (IsKeyReleased(key)) InvokeBinding(binding, EInputEventType::eRelease);
        }
    }
}

void InputManager::iShutdown()
{

}
