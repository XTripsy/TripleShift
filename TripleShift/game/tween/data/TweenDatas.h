#ifndef TWEENDATAS_H
#define TWEENDATAS_H

#include <variant>

#include <glm/fwd.hpp>

#include "Transform.h"
#include "Sprite.h"
#include <memory>

using TargetList = std::variant<std::shared_ptr<Transform>, std::shared_ptr<Sprite>>;
using DataList = std::variant<int, float, glm::vec3, glm::vec2, Transform, Sprite>;

enum class ETweenType
{
	eTweenTransform,
	eTweenPosition,
	eTweenRotation,
	eTweenScale
};

struct TweenDatas
{
	ETweenType type;
	TargetList target;
	DataList start;
	DataList end;
	float duration;
	float elapsed_duration;
};

#endif
