#ifndef H_MZ_LIGHT
#define H_MZ_LIGHT

//***************INCLUDE***************//

#include "mz_lib.h"
#include "mz_light.h"

//***************FUNCTIONS***************//

Void mzSetLightSwitch(Int light, Int flag);
Void mzSetLightColor(Int light, Float lr, Float lg, Float lb);
Void mzSetAmbient(Float ar, Float ag, Float ab);
Void mzSetLightIntensity(Int light, Float inten, Float ambient);
Void mzSetLightVector(Int light, Float vx, Float vy, Float vz);
Void mzSetLightPoint(Int light, Float px, Float py, Float pz);
Void mzSetLightSpot(Int light, const NJS_POINT3* p, const NJS_VECTOR* v);
Void mzSetLightRange(Int light, Float nrange, Float frange);
Void mzSetLightAngle(Int light, Angle iang, Angle oang);
Void mzSetLightMatrix(Int light);


#endif // !H_MZ_LIGHT