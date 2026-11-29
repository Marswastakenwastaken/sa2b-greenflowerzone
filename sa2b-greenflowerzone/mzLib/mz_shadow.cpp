#include "mz_shadow.h"

NJS_CNK_OBJECT* mzGetShadow(Int type)
{
	CHECKAPIERROR(rfShadow, NULL);

	return rfShadow->GetShadow((RF_SHADOW)type);
}

Sint32 mzSetShadow(Int type, NJS_CNK_OBJECT* object)
{
	CHECKAPIERROR(rfShadow, NULL);

	return rfShadow->SetShadow((RF_SHADOW)type, object);
}