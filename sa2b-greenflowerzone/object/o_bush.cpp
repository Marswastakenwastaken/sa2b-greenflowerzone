#include "ninja.h"
#include "SA2StructsNew.h"
#include "SA2FunctionsNew.h"
#include "SA2EnumsNew.h"
#include "SA2VariablesNew.h"
#include "mz_lib.h"

#include "njdef.h"
#include "bush.tls"

static NJS_CNK_OBJECT* object_bush;
static NJS_CNK_OBJECT* object_bushb;

NJS_TEXLIST* gTexlists_gfz_bush[] =
{
	texlist_bush,
	NULL
};

static Void Disp(task* tp)
{
	taskwk* twp = GET_TASKWK(tp);

	if (CheckRangeOut(tp)) return;

	njPushMatrixEx();
	{
		OnControl3D(NJD_CONTROL_3D_SHADOW | NJD_CONTROL_3D_TRANS_MODIFIER);

		njSetTexture(texlist_bush);

		njTranslateV(NULL, &twp->pos);

		njRotateY(NULL, twp->ang.y);

		NJS_CNK_OBJECT* obj;

		if (twp->scl.y)
			obj = object_bushb;
		else
			obj = object_bush;

		mzDrawObject(obj, CNK_SIMPLE);

		OffControl3D(NJD_CONTROL_3D_SHADOW | NJD_CONTROL_3D_TRANS_MODIFIER);
	}
	njPopMatrixEx();
}

static Void Exec(task* tp)
{
	;
}

static Void Dest(task* tp)
{
	;
}

Void Bush(task* tp)
{
	taskwk* twp = GET_TASKWK(tp);

	if (!CheckRangeOut(tp))
	{
		tp->disp = Disp;
		tp->exec = Exec;
		tp->dest = Dest;
	}
}

Void InitBush()
{
	object_bush = mzLoadChunkObject("gfz/object/gfz_bush");
	object_bushb = mzLoadChunkObject("gfz/object/gfz_bushb");
}