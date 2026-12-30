#pragma once
#include "GeneradorFuerzaSR.h"

// Fuerza proporcional a la velocidad del solido relativa al aire (a mayor diferencia de velocidad, mas empuje).
class VientoSR : public GeneradorFuerzaSR {
public:
	VientoSR(Vector3 vel = Vector3(20.0f, 0.0f, 0.0f), float k1 = 50.0f, float k2 = 50.0f);

	void updateForce(SolidoRigido* solido) override;

	inline void setVelocidad(Vector3 v) { _vel = v; }
	inline Vector3 getVelocidad() const { return _vel; }
	inline void setIntensidad1(float i) { _intensidad1 = i; }
	inline void setIntensidad2(float i) { _intensidad2 = i; }

protected:
	Vector3 _vel;
	float _intensidad1;
	float _intensidad2;

};
