#ifndef TWEENMANAGER_H
#define TWEENMANAGER_H

#include <vector>

#include "singleton.h"
#include "TweenDatas.h"

class TweenManager : public singleton<TweenManager>
{
public:
	TweenManager() = default;
	~TweenManager() = default;

public:
	void RegisterTween(TargetList target, DataList start, DataList end, float duration, ETweenType type);

private:
	void UpdateTweenTransform(TargetList target, DataList start, DataList end);
	/*void UpdateTweenPosition();
	void UpdateTweenRotation();
	void UpdateTweenScale();*/

private:
	std::vector<TweenDatas> tweens;

public:
	virtual void iInit() override;
	virtual void iUpdate() override;
	virtual void iShutdown() override;
};

#endif
