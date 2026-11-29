#include "ninja.h"
#include "SA2StructsNew.h"
#include "SA2FunctionsNew.h"
#include "SA2EnumsNew.h"
#include "SA2VariablesNew.h"
#include "mz_lib.h"

#include "njdef.h"
#include "brkwall.tls"

static NJS_CNK_OBJECT* object_brk_wall_1up1;
static NJS_OBJECT* object_cl_brk_wall_1up1;

static NJS_CNK_OBJECT* object_brk_wall_1up2;
static NJS_OBJECT* object_cl_brk_wall_1up2;

static NJS_CNK_OBJECT* object_brk_wall_emb;
static NJS_OBJECT* object_cl_brk_wall_emb;

static NJS_CNK_OBJECT* object_dbr_wall1;
static NJS_CNK_OBJECT* object_dbr_wall2;

static CCL_INFO wall1_info[] =
{
	{CID_PLAYER, CI_FORM_RECTANGLE2,
	CI_PUSH_TH_PLAYER | CI_PUSH_TH_ENEMY | CI_PUSH_TH_ITEM, 0,
	CI_ATTR_IGNORE_ENEMY | CI_ATTR_IGNORE_ITEM | CI_ATTR_IGNORE_CHAO,
	{ -0.248069f, 0.f, -0.410009f }, 36.f / 2, 36.f / 2, 23.f / 2, 0.f, 0, NJM_DEG_ANG(28.3274f), 0},

	{CID_PLAYER, CI_FORM_RECTANGLE2,
	CI_PUSH_TH_PLAYER | CI_PUSH_TH_ENEMY | CI_PUSH_TH_ITEM, 0,
	CI_ATTR_IGNORE_ENEMY | CI_ATTR_IGNORE_ITEM | CI_ATTR_IGNORE_CHAO,
	{ 0.20056f, 0.f, 0.422232f }, 25.1f / 2, 25.1f / 2, 16.6f / 2, 0.f, 0, NJM_DEG_ANG(-45.f), 0},

	{CID_PLAYER, CI_FORM_RECTANGLE2,
	CI_PUSH_TH_PLAYER | CI_PUSH_TH_ENEMY | CI_PUSH_TH_ITEM, 0,
	CI_ATTR_IGNORE_ENEMY | CI_ATTR_IGNORE_ITEM | CI_ATTR_IGNORE_CHAO,
	{ -0.768598f, 0.f, 0.491241f }, 38.3f / 2, 25.f / 2, 26.5f / 2, 0.f, 0, NJM_DEG_ANG(32.5842f), 0},
};

struct GfzBrkWall
{
	NJS_CNK_OBJECT** visual;
	NJS_OBJECT** collision;
};

GfzBrkWall gfzBreakableWalls[] =
{
	{&object_brk_wall_1up1, &object_cl_brk_wall_1up1},
	{&object_brk_wall_1up2, &object_cl_brk_wall_1up2},
	{&object_brk_wall_emb, &object_cl_brk_wall_emb},
};

NJS_TEXLIST* gTexlists_gfz_wall[] =
{
	texlist_brkwall,
	NULL
};


struct rubblewk
{
	NJS_POINT3 pos;
	Angle3 ang;
	Sint32 life;
	Sint32 num;
	Sint32 speed;
	NJS_POINT3 blkSpeed;
	NJS_CNK_OBJECT* object;
};

task* rubbleTp;

Void RubbleDisp(task* tp)
{
	taskwk* twp = GET_TASKWK(tp);
	rubblewk* work = (rubblewk*)tp->mwp;

	njPushMatrixEx();
	{
		njSetTexture(texlist_brkwall);
		njTranslateV(NULL, &twp->pos);

		njRotateZ(NULL, work->ang.z);
		njRotateY(NULL, work->ang.y);
		njRotateX(NULL, work->ang.x);

		mzDrawObject(work->object, CNK_SIMPLE);
	}
	njPopMatrixEx();
}

Void RubbleExec(task* tp)
{
	taskwk* twp = GET_TASKWK(tp);

	rubblewk* work = (rubblewk*)tp->mwp;


	NJS_VECTOR spd = work->blkSpeed;

	PConvertVector_G2P(twp, &spd);

	if (--work->life >= 0)
	{
		twp->pos.x += spd.x;
		twp->pos.y += spd.y;
		twp->pos.z += spd.z;

		work->blkSpeed.y -= 0.05f;

		work->ang.x += NJM_DEG_ANG(work->speed);
		work->ang.y += NJM_DEG_ANG(work->speed);
		work->ang.z += NJM_DEG_ANG(work->speed);
	}
	else
	{
		DestroyTask(tp);
	}
}

Void RubbleDest(task* tp)
{
	syFree((rubblewk*)tp->mwp);
	tp->mwp = NULL;
}

Void CreateRubble(task* tp, Int num)
{
	for (int i = 0; i < num; ++i)
	{
		task* rubble = CreateElementalTask(IM_TASKWK, LEV_2, RubbleExec);
		if (rubble)
		{
			rubble->mwp = (motionwk*)syCalloc(sizeof(rubblewk), 1);
			rubblewk* work = (rubblewk*)rubble->mwp;

			if (rubble->mwp)
			{
				work->life = 240;

				work->speed = njRandom() * 12.5f;

				work->blkSpeed.x = njRandom() * 1.75f;
				work->blkSpeed.y = 0.5f + njRandom() * 0.5f;
				work->blkSpeed.z = njRandom() * 1.75f;

				work->num = i;

				if (i % 2 == 0)
					work->object = object_dbr_wall1;
				else
					work->object = object_dbr_wall2;

				rubble->twp->pos = tp->twp->pos;
				rubble->twp->ang.y = tp->twp->ang.y;
				rubble->twp->ang.y += NJM_DEG_ANG(njRandom() * 45.f);

				rubble->disp = RubbleDisp;
				rubble->dest = RubbleDest;
			}
		}
		else
		{
			DestroyTask(rubble);
		}
	}
}


static Void Disp(task* tp)
{
	taskwk* twp = GET_TASKWK(tp);

	njPushMatrixEx();
	{
		njSetTexture(texlist_brkwall);

		njTranslateV(NULL, &twp->pos);

		mzDrawObject(*gfzBreakableWalls[twp->ang.x].visual, CNK_SIMPLE);
	}
	njPopMatrixEx();
}

static Void Exec(task* tp)
{
	taskwk* twp = GET_TASKWK(tp);

	NJS_POINT3 oldpos = twp->pos;

	NJS_OBJECT* clObj = (NJS_OBJECT*)tp->mwp;

	if (twp->mode == 1)
	{
		if (tp->ocp)
			DeadOut(tp);
		else
			DestroyTask(tp);
	}
	else if (twp->mode == 0)
	{
		if (twp->cwp->flag & CWK_FLAG_HIT)
		{
			task* hit = CCL_IsHitPlayer(tp);

			taskwk* hittwp = hit->twp;
			playerwk* hitpwp = (playerwk*)hit->awp;

			if (hit)
			{
				if (hittwp->flag & 0x400)
				{
					SE_Call(1, NULL, 0, 0);
					twp->mode = 1;
					CreateRubble(tp, (Int)njFloor(twp->scl.z));
					twp->flag &= ~0x100;
				}
			}
		}

		if (clObj->basicmodel)
		{
			NJS_POINT3 pos;

			pos.x = playertwp[0]->pos.x - twp->pos.x;
			pos.y = playertwp[0]->pos.y - twp->pos.y;
			pos.z = playertwp[0]->pos.z - twp->pos.z;

			njPushUnitMatrix();

			njTranslateEx(&twp->pos);

			njCalcPoint(NULL, &pos, &pos);

			njPopMatrixEx();

			clObj->pos[0] = twp->pos.x;
			clObj->pos[1] = twp->pos.y;
			clObj->pos[2] = twp->pos.z;

			if (CheckCollisionP(&twp->pos, -20.0f))
			{
				if (playertwp[0]->flag & 0x400)
				{
					twp->flag &= ~0x100;
				}
				else
				{
					twp->flag |= 0x100;
				}
			}
			else
			{
				twp->flag &= ~0x100;
			}
		}
		CCL_Entry(tp);
	}
}

static Void Dest(task* tp)
{
	NJS_OBJECT* clObj = (NJS_OBJECT*)GET_MOTIONWK(tp);

	if (clObj->basicmodel)
	{
		WithdrawCollisionEntry(tp, clObj);
	}

	syFree((NJS_OBJECT*)tp->mwp);
	tp->mwp = NULL;
}

Void GfzWall(task* tp)
{
	taskwk* twp = GET_TASKWK(tp);

	if (!CheckRangeOut(tp))
	{
		tp->mwp = (motionwk*)syCalloc(sizeof(NJS_OBJECT), 1);

		if (tp->mwp)
		{
			tp->disp = Disp;
			tp->exec = Exec;
			tp->dest = Dest;

			twp->mode = 0;

			memcpy(tp->mwp, *gfzBreakableWalls[twp->ang.x].collision, sizeof(NJS_OBJECT));
			NJS_OBJECT* clObj = (NJS_OBJECT*)tp->mwp;

			clObj->evalflags &= ~(NJD_EVAL_UNIT_POS | NJD_EVAL_UNIT_ANG);

			clObj->pos[0] = twp->pos.x;
			clObj->pos[1] = twp->pos.y;
			clObj->pos[2] = twp->pos.z;

			Uint32 attr = LAND_ATTR_COL | LAND_ATTR_MOBILE;

			if (clObj->basicmodel->r <= 200.0f)
			{
				if (clObj->basicmodel->r <= 100.0f)
				{
					attr |= LAND_ATTR_MCOL;
					if (clObj->basicmodel->r <= 30.0f)
					{
						attr |= LAND_ATTR_SCOL;
					}
				}
				else
				{
					attr = LAND_ATTR_LCOL;
				}
			}

			RegisterCollisionEntry(attr, tp, clObj);
			CCL_Init(tp, &wall1_info[twp->ang.x], 1, CID_OBJECT);
		}
	}
}

Void InitGfzWall()
{
	object_brk_wall_1up1 = mzLoadChunkObject("gfz/act1/object/brk_wall_1up1");
	object_cl_brk_wall_1up1 = mzLoadBasicObject("gfz/act1/object/cl_brk_wall_1up1");

	object_brk_wall_1up2 = mzLoadChunkObject("gfz/act1/object/brk_wall_1up2");
	object_cl_brk_wall_1up2 = mzLoadBasicObject("gfz/act1/object/cl_brk_wall_1up2");

	object_brk_wall_emb = mzLoadChunkObject("gfz/act1/object/brk_wall_emb");
	object_cl_brk_wall_emb = mzLoadBasicObject("gfz/act1/object/cl_brk_wall_emb");


	object_dbr_wall1 = mzLoadChunkObject("gfz/act1/object/dbr_wall1");
	object_dbr_wall2 = mzLoadChunkObject("gfz/act1/object/dbr_wall2");
}