#include "VientoSR.h"
#include "../Vector3D.h"

VientoSR::VientoSR(Vector3 vel, float k1, float k2)
{
	_vel = vel;
	_intensidad1 = k1;
	_intensidad2 = k2;
}

void VientoSR::updateForce(SolidoRigido* solido)
{
	PxRigidDynamic* d = solido->comprobarDinamico();
	if (!d) return;

	Vector3D diff = Vector3D(_vel.x - d->getLinearVelocity().x, 0.0f, _vel.z - d->getLinearVelocity().z);
	Vector3D fuerza = diff * _intensidad1 + diff * _intensidad2 * diff.magnitude();

	d->addForce(fuerza);
}
