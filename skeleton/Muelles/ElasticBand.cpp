#include "ElasticBand.h"
#include<cmath>

ElasticBand::ElasticBand(Vector3D firstPos, Vector3D secondPos, double _k) {
    k = _k;

    p1 = new Particle(firstPos, Vector3D(0, 0, 0), Vector3D(0, 0, 0), 1.0f, 2.0f, -1.0f, 0.5f, Vector4(0.0, 1.0, 1.0, 1.0));
    p2 = new Particle(secondPos, Vector3D(0, 0, 0), Vector3D(0, 0, 0), 1.0f, 2.0f, -1.0f, 0.5f, Vector4(0.0, 1.0, 1.0, 1.0));
    f1 = new ElasticBandFG(_k, 10, p2);
    f2 = new ElasticBandFG(_k, 10, p1);
    f1->setForce(p1);
    f2->setForce(p2);
}

ElasticBand::~ElasticBand() {
    if (p1) delete p1;
    if (f1) delete f1;
    if (f2) delete f2;
    if (p2) delete p2;
}

void ElasticBand::update(float dt) {
    if (f1 && p1) f1->setForce(p1);
    if (f2 && p2) f2->setForce(p2);

    if (p1)  p1->integrateSemi(dt);
    if (p2) p2->integrateSemi(dt);
}

void ElasticBand::keyPress(unsigned char key) {
    if (key == 'z') {
        k -= 0.2;
        if (f1)  f1->setK(k);
        if (f2) f2->setK(k);
    }
    else if (key == 'x') {
        k += 0.2;
        if (f1) f1->setK(k);
        if (f2) f2->setK(k);
    }
    else if (key == 'm') {
    }

    if (f1)  f1->keyPressed(key);
    if (f2)  f2->keyPressed(key);
}

