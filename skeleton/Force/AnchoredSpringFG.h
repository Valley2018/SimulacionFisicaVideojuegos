#pragma once
#include "SpringForceGenerator.h"
#include "../core.hpp"

//Generador de fuerzas de un muelle anclado a un punto estático con amortiguamiento. Utiliza el SpringForceGenerator.
class AnchoredSpringFG : public SpringForceGenerator {
public:
	AnchoredSpringFG(double k, double resting, const Vector3& anchor_pos, float b) :
	SpringForceGenerator(k, resting, nullptr, b){
		particle = new Particle(anchor_pos, Vector3D(0, 0, 0), Vector3D(0, 0, 0), 1.0f, 0.0f, -1.0f, 0.5f, Vector4(1.0, 1.0, 1.0, 1.0), Particle::BOX);

	}
	~AnchoredSpringFG() {
	}
};
