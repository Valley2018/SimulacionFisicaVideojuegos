#include "TorbellinoSR.h"
#include "../Vector3D.h"

TorbellinoSR::TorbellinoSR(Vector3 centro, float intensidad)
{
	_centro = centro;
	_intensidad = intensidad;

}

void TorbellinoSR::updateForce(SolidoRigido* solido)
{
    PxRigidDynamic* d = solido->comprobarDinamico();
    if (!d) return;

    Vector3D diff(d->getGlobalPose().p.x - _centro.x, 0.0f, d->getGlobalPose().p.z - _centro.z);
    float distance = diff.magnitude();

    Vector3D fuerza;

    if (distance > 50.0f || distance < 0.001f)
    {
        fuerza = Vector3D(0, 0, 0);
    }
    else
    {
        Vector3D tangent(-diff.z, 0.0f, diff.x);

        tangent = tangent.normalize();
        fuerza = tangent * _intensidad;
    }

    d->addForce(fuerza);

}
