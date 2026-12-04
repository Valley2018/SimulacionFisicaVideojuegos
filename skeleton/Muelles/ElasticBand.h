#pragma once
#include "../Vector3D.h"
#include "../Particle/Particle.h"
#include "../Force/ElasticBandFG.h"

#include "../RenderUtils.hpp"
class ElasticBand
{
public:
	ElasticBand(Vector3D staticPos = Vector3D(0.0f, 0.0f, 0.0f), Vector3D otherPos = Vector3D(0.0f, -1.0f, 0.0f), double k = 1);
	~ElasticBand();

	void update(float dt);
	void keyPress(unsigned char key);

private:
	Particle* p1 = nullptr;
	Particle* p2 = nullptr;

	ElasticBandFG* f1 = nullptr;
	ElasticBandFG* f2 = nullptr;
	double k;
};

