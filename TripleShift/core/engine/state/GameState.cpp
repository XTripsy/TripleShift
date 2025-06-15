#include "InputManager.h"

#include "MainMenuState.h"
#include "GameplayState.h"
#include "PauseState.h"
#include "GameOverState.h"

#include "GameState.h"

void GameState::Init()
{
	mStates[EGameState::eMainMenu] = std::make_unique<MainMenuState>();
	mStates[EGameState::eGameplayPlayerOne] = std::make_unique<GameplayState>();
	mStates[EGameState::eGameplayPlayerTwo] = std::make_unique<GameplayState>();
	mStates[EGameState::ePauseMenu] = std::make_unique<PauseState>();
	mStates[EGameState::eGameOver] = std::make_unique<GameOverState>();

	current_state = mStates[EGameState::eMainMenu].get();
	current_state->iEnter();
}

void GameState::UpdateLogic()
{
	current_state->iUpdateLogic();
}

void GameState::UpdateRenderObject()
{
	current_state->iUpdateRenderObject();
}

void GameState::UpdateRenderUI()
{
	current_state->iUpdateRenderUI();
}

void GameState::ChangeState(EGameState state)
{
	ePrevious_enum = eCurrent_enum;
	eNext_enum = state;
	current_state->iExit();
	current_state = mStates[state].get();
	eCurrent_enum = state;
	current_state->iEnter();
	eNext_enum = EGameState::eNone;
	InputManager::GetInstance().UpdateKeyBindings(eCurrent_enum);
}

state& GameState::GetCurrentState()
{
	return *current_state;
}

EGameState GameState::GetEnumState(ETrasition trasition)
{
	switch (trasition)
	{
	case ETrasition::ePrevious:
		return ePrevious_enum;
		break;
	case ETrasition::eCurrent:
		return eCurrent_enum;
		break;
	case ETrasition::eNext:
		return eNext_enum;
		break;
	}
}
