#include <iostream>
#include <format>
#include <algorithm>

#include "Entity.h"
#include "TextBlock.h"

#include "TimeManager.h"

#include "TurnTimer.h"

void TurnTimer::SetEntity(Entity* ref)
{
	entity = ref;
}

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

	int total_seconds = static_cast<int>(std::max(0.0f, duration_left));

	int minutes = total_seconds / 60;
	int seconds = total_seconds % 60;

	std::string time_format = std::format("{:02}:{:02}", minutes, seconds);

	entity->GetComponent<TextBlock>(11101)->label = time_format;

	if (duration_left > 0.0f) return;

	duration_left = 0.0f;
	bIsRunning = false;
	bIsFinished = true;
}
