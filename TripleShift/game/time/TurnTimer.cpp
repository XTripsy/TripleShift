#include <iostream>

#include "TimeManager.h"

#include "TurnTimer.h"

void TurnTimer::StartTimer()
{
	duration_left = duration;
	bIsRunning = true;
}

void TurnTimer::ResetTimer()
{
	duration_left = duration;
	bIsFinished = false;
}

void TurnTimer::StopTimer()
{
	bIsRunning = false;
}

void TurnTimer::SetDurationTimer(float time)
{
	duration = time;
}

bool TurnTimer::GetIsFinished()
{
	return bIsFinished;
}

float TurnTimer::GetDurationLeft()
{
	return duration_left;
}

void TurnTimer::Update()
{
	if (!bIsRunning) return;

	duration_left -= TimeManager::GetInstance().GetDeltaTime();

	if (duration_left > 0.0f) return;

	duration_left = 0.0f;
	bIsRunning = false;
	bIsFinished = true;
}
