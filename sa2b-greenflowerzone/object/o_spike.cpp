#include "ninja.h"
#include "SA2StructsNew.h"
#include "SA2FunctionsNew.h"
#include "SA2EnumsNew.h"
#include "SA2VariablesNew.h"
#include "mz_lib.h"

static enum SPIKEMD
{
	SPIKEMD_DOWN,
	SPIKEMD_UP,
};

static NJS_CNK_OBJECT* object_gfz_spike;

static CCL_INFO spike_info =
{
	CID_PLAYER,
	CI_FORM_CYLINDER,
	CI_PUSH_PO_PLAYER|CI_PUSH_PO_ENEMY|CI_PUSH_PO_OBJECT|CI_PUSH_TH_PLAYER|CI_PUSH_TH_ENEMY|CI_PUSH_TH_OBJECT, 
	CI_DMG_HIT|CI_DMG_PLAYER|4,
	CI_ATTR_DAMAGE, 
	{ 0.f, 2.f, 0.f },
	4.0f, 7.4f / 2, 7.4f / 2, 0.f, 
	0, 0, 0
};

static Void Disp(task* tp)
{
	taskwk* twp = GET_TASKWK(tp);

	if (!CheckRangeOut(tp))
	{
		njPushMatrixEx();
		{
			OnControl3D(NJD_CONTROL_3D_SHADOW | NJD_CONTROL_3D_TRANS_MODIFIER);

			njTranslateV(NULL, &twp->pos);

			mzDrawObject(object_gfz_spike, CNK_SIMPLE);

			OffControl3D(NJD_CONTROL_3D_SHADOW | NJD_CONTROL_3D_TRANS_MODIFIER);
		}
		njPopMatrixEx();
	}
}

static Void Exec(task* tp)
{
	taskwk* twp = GET_TASKWK(tp);

	twp->wtimer++;

	if (twp->wtimer == 120)
	{
		if (twp->mode == SPIKEMD_DOWN)
		{
			twp->mode = SPIKEMD_UP;
		}
		else if (twp->mode == SPIKEMD_UP)
		{
			twp->mode = SPIKEMD_DOWN;
		}

		if (!CheckRangeOut(tp)) SE_CallV2(4, tp, 0, -80, &twp->pos);

		twp->wtimer = 0;
	}

	if (twp->mode == SPIKEMD_UP)
	{
		TweenFloat(&twp->pos.y, twp->scl.y, 1.5f);
	}
	else if (twp->mode == SPIKEMD_DOWN)
	{
		TweenFloat(&twp->pos.y, twp->scl.x, 1.5f);
	}

	if (twp->cwp)
	{
		if (twp->mode == SPIKEMD_UP && CCL_IsHitPlayer(tp))
		{
			twp->cwp->info->damage = twp->cwp->info->damage & 0xFC | 3;
		}
	}

	CCL_Entry(tp);
}

static Void Dest(task* tp)
{
	;
}

Void Spike(task* tp)
{
	taskwk* twp = GET_TASKWK(tp);

	if (!CheckRangeOut(tp))
	{
		twp->scl.y = twp->pos.y;	// save the home position
		twp->scl.x = twp->pos.y - 8.0f;	// save the closed position

		twp->mode = 0;
		twp->wtimer = 0;

		tp->disp = Disp;
		tp->exec = Exec;
		tp->dest = Dest;

		CCL_Init(tp, &spike_info, 1, CID_OBJECT);
	}
}

Void InitSpike()
{
	object_gfz_spike = mzLoadChunkObject("gfz/object/gfz_spike");
}