#pragma once
#include "ForceGenerator.h"
#include "../Vector3D.h"

//Generador de gravedad. Se desactiva/activa con 'g'.
class BuoyancyFG : public ForceGenerator
{
public:
	BuoyancyFG(float h, float v, float d, Particle* liquid) : _height(h), _volume(v), _liquid_density(d), activated(true), fuerza(0, 0, 0), _liquid_particle(liquid){

	}

	virtual ~BuoyancyFG() {
		delete _liquid_particle;
	}


	virtual void setForce(Particle* p) override { 
		if (!activated) {
			fuerza = Vector3D(0, 0, 0);
			return;
		}
		float h = p->getPos().y;
		float h0 = _liquid_particle->getPos().y + 0.25f;

		float immersed = 0.0f;

		if (h - h0 > _height * 0.5) {
			immersed = 0.0f;
		}
		else if (h0 - h > _height * 0.5) {
			immersed = 1.0f;
		}
		else {
			immersed = (h0 - h) / _height + 0.5;
		}

		fuerza.y = _liquid_density * _volume * immersed * _gravity;

		p->applyForce(fuerza);
	}
	Vector3D getForce() override {return fuerza;}

	void keyPressed(unsigned char key) {
		if (key == 'G') activated = !activated;
	}
	virtual bool isActivated() override { return activated; }

	void setObjectVolume(float v) { _volume += v; }
	float getObjectVolume() { return _volume; }

private:
	Vector3D fuerza;
	float _height;
	float _volume;
	float _liquid_density;
	float _gravity = 9.8f;

	Particle* _liquid_particle;

	bool activated;
};

