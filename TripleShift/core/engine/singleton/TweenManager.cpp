#include "TimeManager.h"

#include "TweenManager.h"

void TweenManager::RegisterTween(TargetList target, DataList start, DataList end, float duration, ETweenType type)
{
	TweenDatas data;
    data.type = type;
    data.target = target;
	data.start = start;
	data.end = end;
	data.duration = duration;

	tweens.push_back(data);
}

void TweenManager::UpdateTweenTransform(TargetList target, DataList start, DataList end)
{

}

void TweenManager::iInit()
{

}

void TweenManager::iUpdate()
{
    for (auto& tween : tweens)
    {
        tween.elapsed_duration += TimeManager::GetInstance().GetDeltaTime();
        float alpha = std::min(1.0f, tween.elapsed_duration / tween.duration);

        switch (tween.type)
        {
        case ETweenType::eTweenTransform:
            UpdateTweenTransform(tween.target, tween.start, tween.start);
            break;
        case ETweenType::eTweenPosition:
            break;
        case ETweenType::eTweenRotation:
            break;
        case ETweenType::eTweenScale:
            break;
        default:
            break;
        }
    }

    /*tweens.erase(
        std::remove_if(tweens.begin(), tweens.end(),
            [](const tweens& t) {
                return t.elapsedTime >= t.duration;
            }),
        tweens.end()
    );*/
}

void TweenManager::iShutdown()
{

}
