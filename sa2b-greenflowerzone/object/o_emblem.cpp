#include "ninja.h"
#include "SA2StructsNew.h"
#include "SA2FunctionsNew.h"
#include "SA2EnumsNew.h"
#include "SA2VariablesNew.h"
#include "gfz_savedata.h"
#include "mz_lib.h"

#include "njdef.h"
#include "emblem.tls"

enum
{
	EMBMMD_INIT,
	EMBMMD_IDLE,
	EMBMMD_END,
};

static NJS_CNK_OBJECT* object_emblem;

static CCL_INFO emblem_info =
{
	CID_PLAYER, CI_FORM_SPHERE, 
	CI_PUSH_TH_PLAYER|CI_PUSH_TH_ENEMY|CI_PUSH_TH_ITEM, 0,
	CI_ATTR_IGNORE_ENEMY|CI_ATTR_IGNORE_ITEM|CI_ATTR_IGNORE_CHAO,
	{ 0.f, 0.f, 0.f }, 
	4.5f, 0.f, 0.f, 0.f, 
	0, 0, 0
};

NJS_TEXLIST* gTexlists_gfz_emblem[] =
{
	texlist_emblem,
	NULL
};

static Void Disp(task* tp)
{
	taskwk* twp = GET_TASKWK(tp);

	njPushMatrixEx();
	{
		OnControl3D(NJD_CONTROL_3D_TRANS_MODIFIER | NJD_CONTROL_3D_SHADOW);

		njSetTexture(texlist_emblem);

		njTranslateV(NULL, &twp->pos);

		njRotateY(NULL, NJM_DEG_ANG(twp->wtimer * 2));

		if (modSaveData.act1Emblem[twp->ang.x])
		{
			SaveControl3D();
			SaveConstantAttr();

			OnControl3D(NJD_CONTROL_3D_CNK_CONSTANT_ATTR|NJD_CONTROL_3D_CONSTANT_MATERIAL);
			OffControl3D(NJD_CONTROL_3D_CONSTANT_ATTR);

			OnConstantAttr(NULL, NJD_FST_UA);

			SetConstantMaterial(0.5f, 0.0f, 0.0f, 0.0f);
		}

		object_emblem->getchunkmodel()->plist[7] = object_emblem->getchunkmodel()->plist[7] & 0xC000 | (twp->ang.x);

		mzDrawObject(object_emblem, CNK_SIMPLE);

		if (modSaveData.act1Emblem[twp->ang.x])
		{
			SetConstantMaterial(0.0f, 0.0f, 0.0f, 0.0f);
			LoadConstantAttr();
			LoadControl3D();
		}
		
		OffControl3D(NJD_CONTROL_3D_TRANS_MODIFIER | NJD_CONTROL_3D_SHADOW);
	}
	njPopMatrixEx();
}

static Void Exec(task* tp)
{
	taskwk* twp = GET_TASKWK(tp);

	if ((twp->cwp->flag & CWK_FLAG_HIT) && !modSaveData.act1Emblem[twp->ang.x])
	{
		task* hit = CCL_IsHitPlayer(tp);

		if (hit)
		{
			SE_Call(5, NULL, 0, 0);

			modSaveData.act1Emblem[twp->ang.x] = TRUE;

			if (tp->ocp)
				DeadOut(tp);
			else
				DestroyTask(tp);

			return;
		}
	}

	CCL_Entry(tp);
}

static Void Shad(task* tp)
{
	taskwk* twp = GET_TASKWK(tp);

	NJS_CNK_OBJECT* _object = mzGetShadow(RF_SHADOW_COMMON);

	OnControl3D(NJD_CONTROL_3D_TRANS_MODIFIER | NJD_CONTROL_3D_SHADOW);
	
	njPushMatrixEx();
	{
		njTranslate(NULL, twp->pos.x, twp->pos.y - 4.5f, twp->pos.z);

		njScale(NULL, 4.0f, 1.0f, 4.0f);

		mzDrawObject(_object, CNK_CHEAP);
	}
	njPopMatrixEx();
	
	OffControl3D(NJD_CONTROL_3D_TRANS_MODIFIER | NJD_CONTROL_3D_SHADOW);
}

static Void Dest(task* tp)
{
	;
}

Void Emblem(task* tp)
{
	taskwk* twp = GET_TASKWK(tp);

	switch (twp->mode)
	{
	case EMBMMD_INIT:
		twp->ang.x %= 5;
		twp->wtimer = 0;

		twp->mode = EMBMMD_IDLE;

		tp->disp_sort = Disp;
		tp->disp_shad = Shad;
		tp->dest = Dest;

		CCL_Init(tp, &emblem_info, 1, CID_ITEM);
		break;
	case EMBMMD_IDLE:
		if ((twp->cwp->flag & CWK_FLAG_HIT) && !modSaveData.act1Emblem[twp->ang.x])
		{
			task* hit = CCL_IsHitPlayer(tp);

			if (hit)
			{
				SE_Call(5, NULL, 0, 0);

				modSaveData.act1Emblem[twp->ang.x] = TRUE;

				twp->mode = EMBMMD_END;

				InitRingSparkleParticle(tp);
			}
		}

		CCL_Entry(tp);
		
		++twp->wtimer;
		break;
	case EMBMMD_END:
		if (tp->ocp)
			DeadOut(tp);
		else
			DestroyTask(tp);
		break;
	}
}

Void InitEmblem()
{
	object_emblem = mzLoadChunkObject("gfz/object/emblem");
}