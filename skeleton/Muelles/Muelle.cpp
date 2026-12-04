#include "Muelle.h"
#include<cmath>
#include<iostream>

Muelle::Muelle(Vector3D firstPos, Vector3D secondPos, double _k, springType type, float restingDistance, float b) {
    k = _k;
    t = type;
    switch (t) {
    case NORMAL: {
        p1 = new Particle(secondPos, Vector3D(0, 0, 0), Vector3D(0, 0, 0), 1.0f, 2.0f, -1.0f, 0.5f, Vector4(0.0, 1.0, 0.0, 1.0));
        f1 = new AnchoredSpringFG(_k, restingDistance, firstPos, b);
        f1->setForce(p1);
        g = new GravityGen();
        g->setForce(p1);
        break;
    }
    case DOBLE: {
        p1 = new Particle(firstPos, Vector3D(0, 0, 0), Vector3D(0, 0, 0), 1.0f, 2.0f, -1.0f, 0.5f, Vector4(1.0, 1.0, 0.0, 1.0));
        p2 = new Particle(secondPos, Vector3D(0, 0, 0), Vector3D(0, 0, 0), 1.0f, 2.0f, -1.0f, 0.5f, Vector4(1.0, 1.0, 0.0, 1.0));
        f1 = new SpringForceGenerator(_k, restingDistance, p2);
        f2 = new SpringForceGenerator(_k, restingDistance, p1);
        f1->setForce(p1);
        f2->setForce(p2);
        break;

    }
    }

}

Muelle::~Muelle() {
    if (p1) delete p1;
    if (f1) delete f1;
    if (f2) delete f2;
    if (p2) delete p2;
}

void Muelle::update(float dt) {
    if (f1 && p1) f1->setForce(p1);
    if (f2 && p2) f2->setForce(p2);

    if (t = NORMAL) p1->addForce(g->getForce());

    if (p1)  p1->integrateSemi(dt);
    if (p2) p2->integrateSemi(dt);
}

void Muelle::keyPress(unsigned char key) {
    if (key == 'z') {
        k -= 0.2;
        if (f1 && p1)
        {
            f1->setK(k);
            f1->setForce(p1);
        }
        if (f2 && p2)
        {
            f2->setK(k);
            f2->setForce(p2);
        }
    } else if (key == 'x') {
        k += 0.2;
        if (f1 && p1)
        {
            f1->setK(k);
            f1->setForce(p1);
        }
        if (f2 && p2)
        {
            f2->setK(k);
            f2->setForce(p2);
        }
    }

    if (f1)  f1->keyPressed(key);
    if(f2)  f2->keyPressed(key);
}

