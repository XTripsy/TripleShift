#ifndef TURNTIMER_H
#define TURNTIMER_H

class Entity;

class TurnTimer
{
public:
	TurnTimer() = default;
	~TurnTimer() = default;

public:
	void SetEntity(Entity* ref);
	void StartTimer();
	void ResetTimer();
	void StopTimer();
	void SetDurationTimer(float time);
	bool GetIsFinished();
	float GetDurationLeft();
	void Update();

private:
	Entity* entity;
	float duration, duration_left;
	bool bIsRunning, bIsFinished;
};

#endif