#ifndef TURNTIMER_H
#define TURNTIMER_H

class TurnTimer
{
public:
	TurnTimer() = default;
	~TurnTimer() = default;

public:
	void StartTimer();
	void ResetTimer();
	void StopTimer();
	void SetDurationTimer(float time);
	bool GetIsFinished();
	float GetDurationLeft();
	void Update();

private:
	float duration, duration_left;
	bool bIsRunning, bIsFinished;
};

#endif