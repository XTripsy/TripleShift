#ifndef TWEENTRANSFORM_H
#define TWEENTRANSFORM_H

#include "interface/InterfaceTween.h"
#include "TweenDatas.h"
#include <memory>

class TweenTransform : InterfaceTween
{
public:
	TweenTransform(/*Transform& temp*/std::shared_ptr<Transform> temp);
	~TweenTransform() = default;

private:
	//Transform& target;
	std::shared_ptr<Transform> target;

public:
	virtual void IActivate(const DataList& start, const DataList& end, float duration, ETweenType type) override;
};

#endif
