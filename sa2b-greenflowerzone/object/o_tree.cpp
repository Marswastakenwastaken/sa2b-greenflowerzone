#include "ninja.h"
#include "SA2StructsNew.h"
#include "SA2FunctionsNew.h"
#include "SA2EnumsNew.h"
#include "SA2VariablesNew.h"
#include "mz_lib.h"

#include "njdef.h"
#include "tree.tls"

static CCL_INFO tree_info =
{
	CID_PLAYER, CI_FORM_CYLINDER, CI_PUSH_PO_CMN | CI_PUSH_TH_CMN, 0, 0, { 0.f, 20.f, 0.f }, 4.f, 43.f / 2, 0.f, 0.f, 0, 0, 0
};

static NJS_CNK_OBJECT* object_tree;
static NJS_CNK_OBJECT* object_treeb;

NJS_TEXLIST* gTexlists_gfz_tree[] =
{
	texlist_tree,
	NULL
};

static Void Disp(task* tp)
{
	taskwk* twp = GET_TASKWK(tp);

	if (CheckRangeOut(tp)) return;

	njPushMatrixEx();
	{
		OnControl3D(NJD_CONTROL_3D_SHADOW | NJD_CONTROL_3D_TRANS_MODIFIER);

		njSetTexture(texlist_tree);

		njTranslateV(NULL, &twp->pos);

		njRotateY(NULL, twp->ang.y);

		NJS_CNK_OBJECT* obj;

		if (twp->scl.y)
			obj = object_treeb;
		else
			obj = object_tree;

		mzDrawObject(obj, CNK_SIMPLE);

		OffControl3D(NJD_CONTROL_3D_SHADOW | NJD_CONTROL_3D_TRANS_MODIFIER);
	}
	njPopMatrixEx();
}

static Void Exec(task* tp)
{
	CCL_Entry(tp);
}

static Void Dest(task* tp)
{
	;
}

Void Tree(task* tp)
{
	taskwk* twp = GET_TASKWK(tp);

	if (!CheckRangeOut(tp))
	{
		tp->disp = Disp;
		tp->exec = Exec;
		tp->dest = Dest;

		CCL_Init(tp, &tree_info, 1, CID_OBJECT);
	}
}

Void InitTree()
{
	object_tree = mzLoadChunkObject("gfz/object/gfz_tree");
	object_treeb = mzLoadChunkObject("gfz/object/gfz_treeb");
}