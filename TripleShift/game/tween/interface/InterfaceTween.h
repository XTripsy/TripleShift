#ifndef INTERFACETWEEN_H
#define INTERFACETWEEN_H

#include "TweenDatas.h"

class InterfaceTween
{
public:
	InterfaceTween() = default;
	virtual ~InterfaceTween() = default;

public:
	virtual void IActivate(const DataList& start, const DataList& end, float duration, ETweenType type) = 0;
};

#endif