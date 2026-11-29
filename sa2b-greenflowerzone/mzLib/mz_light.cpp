#include "mz_light.h"


Void mzSetLightSwitch(Int light, Int flag)
{
	CHECKAPI(rfLight);

	rfLight->SetLightSwitch(light, flag);
}

Void mzSetLightColor(Int light, Float lr, Float lg, Float lb)
{
	CHECKAPI(rfLight);

	rfLight->SetLightColor(light, lr, lg, lb);
}

Void mzSetAmbient(Float ar, Float ag, Float ab)
{
	CHECKAPI(rfLight);

	rfLight->SetAmbient(ar, ag, ab);
}

Void mzSetLightIntensity(Int light, Float inten, Float ambient)
{
	CHECKAPI(rfLight);

	rfLight->SetLightIntensity(light, inten, ambient);
}

Void mzSetLightVector(Int light, Float vx, Float vy, Float vz)
{
	CHECKAPI(rfLight);

	rfLight->SetLightVector(light, vx, vy, vz);
}

Void mzSetLightPoint(Int light, Float px, Float py, Float pz)
{
	CHECKAPI(rfLight);

	rfLight->SetLightPoint(light, px, py, pz);
}

Void mzSetLightSpot(Int light, const NJS_POINT3* p, const NJS_VECTOR* v)
{
	CHECKAPI(rfLight);

	rfLight->SetLightSpot(light, p, v);
}

Void mzSetLightRange(Int light, Float nrange, Float frange)
{
	CHECKAPI(rfLight);

	rfLight->SetLightRange(light, nrange, frange);
}

Void mzSetLightAngle(Int light, Angle iang, Angle oang)
{
	CHECKAPI(rfLight);

	rfLight->SetLightAngle(light, iang, oang);
}

Void mzSetLightMatrix(Int light)
{
	CHECKAPI(rfLight);

	rfLight->SetLightMatrix(light);
}