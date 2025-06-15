#ifndef RENDERMANAGER_H
#define RENDERMANAGER_H

#include "singleton.h"

class RenderManager : public singleton<RenderManager>
{
public:
	RenderManager() = default;
	~RenderManager() = default;

public:
	virtual void iInit() override;
	virtual void iUpdate() override;
	virtual void iShutdown() override;
};

#endif