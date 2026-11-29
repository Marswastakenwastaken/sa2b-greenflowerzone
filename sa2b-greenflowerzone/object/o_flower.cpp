#include "ninja.h"
#include "SA2StructsNew.h"
#include "SA2FunctionsNew.h"
#include "SA2EnumsNew.h"
#include "SA2VariablesNew.h"
#include "mz_lib.h"

#include "njdef.h"
#include "flower.tls"
#include "tulip.tls"
#include "orange.tls"

static NJS_CNK_OBJECT* object_flower;
static NJS_CNK_OBJECT* object_tulip;
static NJS_CNK_OBJECT* object_orange;
static NJS_MOTION* motion_flower;
static NJS_MOTION* motion_tulip;
static NJS_MOTION* motion_orange;

struct gfzFlower
{
	NJS_CNK_OBJECT** object;
	NJS_MOTION** motion;
	NJS_TEXLIST* texlist;
	Float scale;
	Float frame;
};

static gfzFlower gfzFlowerTypes[] =
{
	{&object_flower, &motion_flower, texlist_flower, 2.4f, 0.0f},
	{&object_tulip, &motion_tulip, texlist_tulip, 1.1f, 0.0f},
	{&object_orange, &motion_orange, texlist_orange, 1.5f, 0.0f},
};

NJS_TEXLIST* gTexlists_gfz_flower[] =
{
	texlist_flower,
	texlist_tulip,
	texlist_orange,
	NULL
};

static Void Disp(task* tp)
{
//	mzPrintDebug(__FUNCTION__);
	taskwk* twp = GET_TASKWK(tp);

	Int flowerType = twp->ang.x;

	if (CheckRangeOut(tp)) return;

	njPushMatrixEx();
	{
		OnControl3D(NJD_CONTROL_3D_SHADOW|NJD_CONTROL_3D_TRANS_MODIFIER);

		njSetTexture(gfzFlowerTypes[flowerType].texlist);

		njTranslateV(NULL, &twp->pos);

		njRotateY(NULL, twp->ang.y);

		njScale(NULL, gfzFlowerTypes[flowerType].scale, gfzFlowerTypes[flowerType].scale, gfzFlowerTypes[flowerType].scale);

		mzDrawMotion(*gfzFlowerTypes[flowerType].object, *gfzFlowerTypes[flowerType].motion, twp->scl.z, CNK_SIMPLE);
		
		OffControl3D(NJD_CONTROL_3D_SHADOW | NJD_CONTROL_3D_TRANS_MODIFIER);
	}
	njPopMatrixEx();
}

static Void Exec(task* tp)
{
//	mzPrintDebug(__FUNCTION__);
	taskwk* twp = GET_TASKWK(tp);

	Int flowerType = twp->ang.x;

	Float maxFrame = (*gfzFlowerTypes[flowerType].motion)->nbFrame;

	if (twp->scl.z <= maxFrame - 1)
	{
		twp->scl.z += twp->scl.y;
	}
	else
	{
		twp->scl.z = 0.0f;
	}
}

static Void Dest(task* tp)
{
//	mzPrintDebug(__FUNCTION__);
}

/* Greenflower Zone flower

Parameters:
XYZ Position
Y Rotation
X Scale - Flower Size
Y Scale - Flower Animation Speed

*/
Void Flower(task* tp)
{
//	mzPrintDebug(__FUNCTION__);
	taskwk* twp = GET_TASKWK(tp);

	twp->ang.x %= 3;

	twp->scl.y = abs(twp->scl.y); // negative rates will probably crash the game

	twp->scl.z = 0.0f; // use Z Scale as frame data
	tp->exec = Exec;
	if (!CheckRangeOut(tp))
	{
		tp->disp = Disp;
	}
	tp->dest = Dest;
}

Void InitFlower()
{
	object_flower = mzLoadChunkObject("gfz/object/gfz_flower");
	motion_flower = mzLoadMotionFile("gfz/object/flower_dance");

	object_orange = mzLoadChunkObject("gfz/object/gfz_orangeflower");
	motion_orange = mzLoadMotionFile("gfz/object/orange_dance");

	object_tulip = mzLoadChunkObject("gfz/object/gfz_tulip");
	motion_tulip = mzLoadMotionFile("gfz/object/tulip_dance");
}