#include "TweenManager.h"

#include "TweenTransform.h"

//TweenTransform::TweenTransform(Transform& temp) : target(temp) {}
TweenTransform::TweenTransform(std::shared_ptr<Transform> temp) : target(temp) {}

void TweenTransform::IActivate(const DataList& start, const DataList& end, float duration, ETweenType type)
{
	TargetList variant = target;
	//TargetList* ptr_variant = &variant;
	TweenManager::GetInstance().RegisterTween(variant, start, end, duration, type);
}
