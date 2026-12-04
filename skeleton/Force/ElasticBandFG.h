#pragma once
#include "SpringForceGenerator.h"
#include "../core.hpp"

//Generador de fueza de una goma elástica. Funciona igual que el generador de fuerza de un muelle solo que no se puede
//encojer, por lo que al llegar a la resting pos se para por completo.
class ElasticBandFG : public SpringForceGenerator {
private:
    double damping;

public:
    ElasticBandFG(double k, double resting, Particle* other, double c = 11.0)
        : SpringForceGenerator(k, resting, other), damping(c) {
    }

    virtual void setForce(Particle* p) override {

        Vector3D relativePos = particle->getPos() - p->getPos();

        float length = relativePos.magnitude();

        if (length == 0.0f)
            return;

        Vector3D direction = relativePos * (1.0f / length);

        float delta_x = length - distance;

        if (delta_x <= 0.0f) return;

        Vector3D elasticForce = direction * (k * delta_x);

        Vector3D relativeVelocity = particle->getSpeed() - p->getSpeed();

        float velocityAlongBand = relativeVelocity * direction;

        Vector3D dampingForce = direction * (damping * velocityAlongBand);

        force = elasticForce + dampingForce;

        p->applyForce(force);
    }
};