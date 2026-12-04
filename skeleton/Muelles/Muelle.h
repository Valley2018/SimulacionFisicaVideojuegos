#pragma once
#include "../Vector3D.h"
#include "../Particle/Particle.h"
#include "../Force/AnchoredSpringFG.h"
#include "../Force/GravityGen.h"

#include "../RenderUtils.hpp"

class Muelle
{
public:
	enum springType {NORMAL, DOBLE};

	Muelle(Vector3D staticPos = Vector3D(0.0f, 0.0f, 0.0f), Vector3D otherPos = Vector3D(0.0f, -1.0f, 0.0f), double k = 1, springType type = NORMAL, float restingDistance = 10.0f, float b = 0.0f);
	~Muelle();

	void update(float dt);
	void keyPress(unsigned char key);

private:
	Particle* p1 = nullptr;
	Particle* p2 = nullptr;

	SpringForceGenerator* f1 = nullptr;
	SpringForceGenerator* f2 = nullptr;
	GravityGen* g = nullptr;
	double k;
	springType t;
};

