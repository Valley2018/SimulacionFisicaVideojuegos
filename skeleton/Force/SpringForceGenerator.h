#pragma once
#include "ForceGenerator.h"
#include "../core.hpp"

//Generador de fuerzas de un muelle
class SpringForceGenerator : public ForceGenerator {
public:
	SpringForceGenerator(double _k, double _distance, Particle* _p, float _b = 0.0f) :
		k(_k), distance(_distance),  particle(_p), b(_b){

	}

	virtual void setForce(Particle* p) override{
		Vector3D relativePos = particle->getPos() - p->getPos();
		Vector3D amortiguamiento = p->getSpeed() * -b;

		const float length = relativePos.magnitude();
		const float delta_x = length - distance;

		force = relativePos * delta_x * k + amortiguamiento;

		p->applyForce(force);
	}
	void setK(double _k) { k = _k; }

	Vector3D getForce() override { return force; }
	bool isActivated() override { return activated; }

	void keyPressed(unsigned char key) override {
		if (key == 'S') activated = !activated;
	}
protected:
	double k;
	double distance;
	float b;
	Particle* particle;
	Vector3D force;

private:

	bool activated;

};