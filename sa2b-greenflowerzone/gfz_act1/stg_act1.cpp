#include "ninja.h"
#include "SA2StructsNew.h"
#include "SA2FunctionsNew.h"
#include "SA2EnumsNew.h"
#include "SA2VariablesNew.h"
#include "mz_lib.h"

#include "o_flower.h"
#include "o_tree.h"
#include "o_bush.h"
#include "o_spike.h"
#include "o_emblem.h"
#include "o_wall.h"

#include "njdef.h"
#include "LANDTX_GFZA1.tls"
#include "OBJTEX_GFZA1.tls"
#include "BGTEX_GFZA1.tls"
#include "BGTEX_GFZ.tls"

#include "gfza1_cfall.tls"
#include "gfza1_gfall.tls"
#include "gfza1_fwater.tls"

extern Bool gfzActive;

static OBJ_LANDTABLE* oltGreenFlower1;

static NJS_CNK_OBJECT* oltGreenFlower1_cfall;
static NJS_CNK_OBJECT* oltGreenFlower1_gfall;
static NJS_CNK_OBJECT* oltGreenFlower1_fwater;

static NJS_CNK_OBJECT* oltGreenFlower1_grass;
static NJS_CNK_OBJECT* oltGreenFlower1_rail;

static NJS_CNK_OBJECT* oltGreenFlower1_shadow;

static NJS_CNK_OBJECT* oltGreenFlower1_bg;
static NJS_CNK_OBJECT* oltGreenFlower1_scroll;

static OBJ_EDITTABLE* objEditTable;

static OBJ_ITEMENTRY objItemEntry[] =
{
	{ IM_TASKWK, LEV_2, 0x10, 0.0f, Ring, "RING   " }, // 0
	{ IM_TASKWK, LEV_2, 0x20, 0.0f, RingLinear, "RING_LINEAR" }, // 1
	{ IM_TASKWK, LEV_2, 0x20, 0.0f, RingCircle, "RING_CIRCLE" }, // 2

	{ IM_TASKWK, LEV_2, 0x0, 0.0f, SpringA, "SPRA   " }, // 3
	{ IM_TASKWK, LEV_2, 0x0, 0.0f, SpringB, "SPRB   " }, // 4
	{ IM_TASKWK, LEV_2, 0x0, 0.0f, ThreeSpring, "3SPRING" }, // 5
	{ IM_TASKWK | IM_FORCEWK, LEV_2, 0x0, 0.0f, BigJump, "BIGJUMP   " }, // 6
	{ IM_TASKWK, LEV_2, 0x0, 0.0f, Kasoku, "KASOKU " }, // 7

	{ IM_TASKWK | IM_FORCEWK | IM_ANYWK, LEV_2, 0x0, 0.0f, Savepoint, "SAVEPOINT" }, // 8

	{ IM_TASKWK, LEV_2, 0x0, 0.0f, Switch, "SWITCH   " }, // 9

	{ IM_TASKWK, LEV_2, 0x30, 0.0f, ItemBox, "ITEMBOX   " }, // A
	{ IM_TASKWK, LEV_2, 0x30, 0.0f, ItemBoxAir, "ITEMBOXAIR   " }, // B
	{ IM_TASKWK, LEV_2, 0x30, 0.0f, ItemBoxBalloon, "ITEMBOXBALLOON" }, // C

	{ IM_TASKWK, LEV_2, 0x0, 0.0f, LevUpDai, "LEVUPDAI" }, // D

	{ IM_TASKWK, LEV_2, 0x0, 0.0f, GoalRing, "GOALRING" }, // E

	{ IM_TASKWK, LEV_2, 0x4, 0.0f, Emerald, "EMERALD" }, // F

	{ IM_TASKWK, LEV_2, 0x0, 0.0f, Udreel, "UDREEL" }, // 10
	{ IM_TASKWK, LEV_2, 0x0, 0.0f, Ori, "ORI" }, // 11
	{ IM_TASKWK, LEV_2, 0x0, 0.0f, Dynamite, "DYNAMITE" }, // 12

	{ IM_TASKWK, LEV_2, 0x0, 0.0f, ContWood, "CONTWOOD" }, // 13
	{ IM_TASKWK, LEV_2, 0x0, 0.0f, ContIron, "CONTIRON" }, // 14

	{ IM_TASKWK | IM_FORCEWK, LEV_2, 0x0, 0.0f, Rocket, "ROCKET   " }, // 15
	{ IM_TASKWK | IM_FORCEWK, LEV_2, 0x0, 0.0f, RocketMissile, "ROCKETMISSSILE" }, // 16

	{ IM_TASKWK, LEV_2, 0x0, 0.0f, SchBox, "SCHBOX" }, // 17

	{ IM_MOTIONWK | IM_TASKWK, LEV_2, 0x0, 0.0f, Messenger, "MSGER" }, // 18
	{ IM_MOTIONWK | IM_TASKWK, LEV_2, 0x0, 0.0f, SSS, "SSS" }, // 19

	{ IM_TASKWK, LEV_2, 0x0, 0.0f, SolidBox, "SOLIDBOX" },  // 1A

	{ IM_TASKWK, LEV_2, 0x0, 0.0f, SoapSW, "SOAPSW" }, // 1B
	{ IM_TASKWK, LEV_2, 0x0, 0.0f, ChaoPipe, "CHAOPIPE" }, // 1C
	{ IM_TASKWK, LEV_2, 0x0, 0.0f, Minimal, "MINIMAL" }, // 1D
	{ IM_TASKWK, LEV_2, 0x0, 0.0f, ContChao, "CONTCHAO" }, // 1E
	{ IM_TASKWK, LEV_2, 0x0, 0.0f, StopLSD, "STOPLSD" }, // 1F

	{ IM_TASKWK | IM_FORCEWK, LEV_2, 0x1, 1000000.0f, Knudai, "KNUDAI" }, // 20
	{ IM_TASKWK | IM_FORCEWK, LEV_2, 0x0, 0.0f, KnudaiAshiba, "KDASIBA" }, // 21
	{ IM_TASKWK, LEV_2, 0x4, 0.0f, KnudaiWarphole, "KDWARPHOLE" }, // 22
	{ IM_TASKWK | IM_FORCEWK, LEV_2, 0x0, 0.0f, KnudaiAshiba, "KDDOOR" }, // 23
	{ IM_TASKWK, LEV_2, 0x30, 0.0f, KnudaiAshiba, "KDITEMBOX" }, // 24
	{ IM_TASKWK, LEV_2, 0x20, 0.0f, KnudaiRingL, "KDDRNGL" }, // 25
	{ IM_TASKWK, LEV_2, 0x20, 0.0f, KnudaiRingC, "KDDRNGC" }, // 26
	{ IM_TASKWK, LEV_2, 0x0, 0.0f, KnudaiSpringA, "KDSPRING" }, // 27
	{ IM_TASKWK, LEV_2, 0x0, 0.0f, KnudaiSpringB, "KDSPRINGB" }, // 28

	{ IM_TASKWK | IM_FORCEWK, LEV_2, 0x0, 0.0f, Bunchin, "BUNCHIN" }, // 29
	{ IM_TASKWK, LEV_2, 0x0, 0.0f, IronBall2, "IRONBALL2" }, // 2A

	{ IM_TASKWK, LEV_2, ITEM_ATTR_ONCE, 0.0f, LightSW, "LIGHT SW" }, // 2B
	{ IM_TASKWK, LEV_2, ITEM_ATTR_ONCE, 0.0f, EnemyKumi, "E KUMI" }, // 2C
	{ IM_TASKWK, LEV_2, ITEM_ATTR_ONCE, 0.0f, EnemyAI, "E AI" }, // 2D
	{ IM_TASKWK, LEV_2, ITEM_ATTR_ONCE, 0.0f, EnemyKyoko, "E KYOKO" }, // 2E
	{ IM_TASKWK, LEV_2, ITEM_ATTR_ONCE, 0.0f, EnemyNamie, "E NAMIE" }, // 2F
	{ IM_TASKWK, LEV_2, ITEM_ATTR_ONCE, 0.0f, EnemyGold, "E GOLD" }, // 30
	{ IM_TASKWK, LEV_2, ITEM_ATTR_ONCE|ITEM_ATTR_DIST, 1000000.0f, EnemyPath, "E PATH" }, // 31
	{ IM_TASKWK, LEV_2, ITEM_ATTR_ONCE, 0.0f, EnemyEmi, "E EMI" }, // 32
	{ IM_TASKWK, LEV_2, ITEM_ATTR_ONCE, 0.0f, EnemySaru, "E SARU" }, // 33
	{ IM_TASKWK, LEV_2, ITEM_ATTR_ONCE, 0.0f, EnemyUnidu, "E UNI" }, // 34
	{ IM_TASKWK, LEV_2, ITEM_ATTR_ONCE, 0.0f, EnemyBeeton, "E BEETON" }, // 35
	{ IM_TASKWK, LEV_2, ITEM_ATTR_ONCE, 0.0f, EnemyBatabata, "E BATABATA" }, // 36

	{ IM_TASKWK, LEV_2, ITEM_ATTR_ONCE|ITEM_ATTR_DIST, 1000000.0f, BigTheCat, "BIGTHECAT" }, // 37

	{ IM_TASKWK, LEV_2, ITEM_ATTR_DIST, 750000.0f, Flower, "GFZ FLOWER" }, // 38
	{ IM_TASKWK, LEV_2, ITEM_ATTR_DIST, 750000.0f, Tree, "GFZ TREE" }, // 39
	{ IM_TASKWK, LEV_2, ITEM_ATTR_DIST, 100000.0f, Spike, "GFZ SPIKE" }, // 3A

	{ IM_TASKWK, LEV_2, ITEM_ATTR_ONCE, 0.0f, EnemyE1000, "E 1000" }, // 3B

	{ IM_TASKWK, LEV_2, ITEM_ATTR_DIST, 750000.0f, Bush, "GFZ BUSH" }, // 3C

	{ IM_TASKWK, LEV_2, NULL, 0.0f, Emblem, "GFZ EMBM" }, // 3D
	{ IM_TASKWK, LEV_2, NULL, 0.0f, GfzWall, "BRKWALL" }, // 3E
};

static OBJ_ITEMTABLE objItemTable = 
{
	ARRAYSIZE(objItemEntry), 0, objItemEntry
};

static NJS_TEXLIST* gTexlists_comobj_gfzA1[] =
{
	&texlist_bane,
	&texlist_ring,
	&texlist_switch,
	&texlist_kasoku,
	&texlist_kasoku_panel,
	&texlist_savepoint,
	&texlist_ironball2,
	&texlist_bigjump_panel,
	&texlist_bigjump,
	&texlist_tsuchiyama,
	&texlist_maru_kage,
	&texlist_shield,
	&texlist_itemboxballoon,
	&texlist_bomb,
	&texlist_lens,
	NULL
};

static NJS_TEXLIST* gTexlists_hamon[] =
{
	&texlist_hamon,
	NULL
};

static TEX_TLSTABLE tlsTableStg[] =
{
	gTexlists_comobj_gfzA1,

	gTexlists_goalobj,
	gTexlists_shard,
	gTexlists_itembox,
	gTexlists_itemboxair,

	gTexlists_bunchin,
	gTexlists_ironball2,
	gTexlists_3spring,
	gTexlists_dynamite,
	gTexlists_udreel,
	gTexlists_levupdai,

	gTexlists_contwood,
	gTexlists_contiron,
	gTexlists_solidbox,

	gTexlists_contchao,
	gTexlists_chaokey,

	gTexlists_skull,
	gTexlists_chaopipe,

	gTexlists_rocket,
	gTexlists_rocketmissile,

	gTexlists_knudai,
	gTexlists_knudai_ashiba,
	gTexlists_knudai_warphole,
	gTexlists_knudai_door,

	gTexlists_messenger,

	gTexlists_ring,
	gTexlists_goalobj,

	gTexlists_hamon,

	gTexlists_gfz_flower,
	gTexlists_gfz_tree,
	gTexlists_gfz_bush,
	gTexlists_gfz_emblem,
	gTexlists_gfz_wall,

	gTexlists_gh_toge,
	NULL
};

static TEX_PVMTABLE pvmTableStg[] = {
	{"OBJTEX_GFZA1",		texlist_OBJTEX_GFZA1},
	{"efftex_common",		&texlist_efftex_common},
	{"objtex_common",		&texlist_objtex_common},
	{"LANDTX_GFZA1",		NULL},
	{"OBJTEX_STG31",		&texlist_objtex_stg31},
	NULL
};

static NJS_TEXLIST* gTexlists_gfzAct1Bg[] =
{
	NULL,
	NULL,
	NULL,
	NULL
};

static TEX_TLSTABLE tlsTableBg[] =
{
	gTexlists_gfzAct1Bg,
	NULL
};

static TEX_PVMTABLE pvmTableBg[] =
{
	{"BGTEX_GFZA1",			texlist_BGTEX_GFZA1},
	{"BGTEX_GFZ",			texlist_BGTEX_GFZ},
	NULL,
};

lightData lightData_gfza1[] =
{
  { { 0.3f, 0.1f, 1.0f }, 1.0f, 0.5f, 1.0f, 1.0f, 1.0f },
  { { 0.3f, 0.1f, 1.0f }, 1.0f, 0.5f, 1.0f, 1.0f, 1.0f },
  { { 0.3f, 0.1f, 1.0f }, 1.0f, 0.5f, 1.0f, 1.0f, 1.0f },
  { { 0.3f, 0.1f, 1.0f }, 1.0f, 0.5f, 1.0f, 1.0f, 1.0f },
  { { 0.3f, 0.1f, 1.0f }, 0.5f, 0.43f, 0.0f, 0.0f, 1.0f }
};

static task* bgTp;


SE_TBL GreenflowerSeTbl[] =
{
	{BNK_STG_SE, 0, 0, 0, 0, 0},
	{BNK_STG_SE, 1, 0, 0, 0, 0},
	{BNK_STG_SE, 2, 0, 0, 0, 0},
	{BNK_STG_SE, 3, 0, 0, 0, 0},
	{BNK_STG_SE, 4, 0, 0, 0, 0},
	{BNK_STG_SE, 5, 0, 0, 0, 0},
	{BNK_STG_ENV, 0, 0, 2, 0, 0},
	{BNK_STG_ENV, 1, 0, 2, 0, 0},
	{BNK_STG_ENV, 2, 0, 2, 0, 0},
	{BNK_STG_ENV, 3, 0, 2, 0, 0},
	{BNK_STG_ENV, 4, 0, 2, 0, 0},
	{BNK_STG_ENV, 5, 0, 2, 0, 0},
	{BNK_STG_ENV, 6, 0, 2, 0, 0},
	{BNK_STG_ENV, 7, 0, 2, 0, 0},
};

SE_ENTRY GreenflowerSeEntry =
{
	ARRAYSIZE(GreenflowerSeTbl), GreenflowerSeTbl
};

Void BgPlaySound(task* tp, Int sound, Float x, Float y, Float z)
{
	NJS_POINT3 _pos;
	_pos.x = x;
	_pos.y = y;
	_pos.z = z;

	SE_CallV2Loop(sound, tp, -80, &_pos);
}

static Void BgExec(task* tp)
{
	taskwk* twp = tp->twp;

	++twp->wtimer;

	BgPlaySound(tp, 11, 484.337f, -6.15375f, 121.388f);
	BgPlaySound(tp, 11, 909.921f, 144.063f, -284.695f);
	BgPlaySound(tp, 11, 1249.2f, 50.1776f, -976.302);
	BgPlaySound(tp, 10, 708.68f, 50.1775f, -79.1281f);
	BgPlaySound(tp, 10, 1336.58f, 59.9384, -685.957);
	BgPlaySound(tp, 10, 1969.86f, 68.9546f, 139.883f);
	BgPlaySound(tp, 10, 2108.94f, 68.9546f, 42.9826f);
	BgPlaySound(tp, 10, 2187.19f, 125.286f, 894.948f);
	BgPlaySound(tp, 9, 594.151f, -12.4128f, 44.3939f);
	BgPlaySound(tp, 8, 809.204f, 50.1775f, -229.209f);
}

static Sint16 BgTextureCallback(Sint16 tid)
{
	if (tid == 9)
	{
		mzSetUVScroll(0.f, ((0.6f * FrameCountIngame) / 256.f));
	}
	else
	{
		mzSetUVScroll(0.f, ((0.15f * FrameCountIngame) / 256.f));
	}

	return tid;
}

static Void BgDisp(task* tp)
{
	taskwk* twp = GET_TASKWK(tp);

	if (((PoseEffectFlag != 1 || CurrentScreen) && (PoseEffectFlag != 2 || CurrentScreen != 1) && PoseEffectFlag != 3))
	{
		NJS_POINT3 pos = pCameraPos[CurrentScreen]->pos;

		pos.y = -50.0f;

		njPushMatrixEx();
		{
			njTranslateV(NULL, &pos);

			njSetTexture(texlist_BGTEX_GFZ);

			mzDrawObject(oltGreenFlower1_bg, CNK_SIMPLE);

			mzSetTextureCallback(BgTextureCallback);

			mzDrawObject(oltGreenFlower1_scroll, CNK_SIMPLE);

			mzSetTextureCallback(NULL);

			mzSetUVScroll(0.f, 0.f);
		}
		njPopMatrixEx();

		njPushMatrixEx();
		{
			OnControl3D(NJD_CONTROL_3D_SHADOW | NJD_CONTROL_3D_TRANS_MODIFIER);

			njSetTexture(texlist_LANDTX_GFZA1);

			mzDrawObject(oltGreenFlower1_grass, CNK_SIMPLE);
			mzDrawObject(oltGreenFlower1_rail, CNK_SIMPLE);

			OffControl3D(NJD_CONTROL_3D_SHADOW | NJD_CONTROL_3D_TRANS_MODIFIER);
		}
		njPopMatrixEx();
	}
}

static Void WaterDisp(task* tp)
{
	taskwk* twp = tp->twp;

	njPushMatrixEx();
	{
		OffControl3D(NJD_CONTROL_3D_SHADOW | NJD_CONTROL_3D_TRANS_MODIFIER);

		NJS_TEXLIST texlist_fwater = *texlist_GFZA1_FWATER;

		Int texTimer = twp->wtimer / 8 % 16;

		texlist_fwater.textures += texTimer;
		texlist_fwater.nbTexture = 1;

		njSetTexture(&texlist_fwater);

		mzDrawObject(oltGreenFlower1_fwater, CNK_SIMPLE);


		NJS_TEXLIST texlist_cfall = *texlist_GFZA1_CFALL;

		texTimer = twp->wtimer / 4 % 4;

		texlist_cfall.textures += texTimer;
		texlist_cfall.nbTexture = 1;

		njSetTexture(&texlist_cfall);

		mzDrawObject(oltGreenFlower1_cfall, CNK_SIMPLE);


		NJS_TEXLIST texlist_gfall = *texlist_GFZA1_GFALL;

		texTimer = twp->wtimer / 4 % 4;

		texlist_gfall.textures += texTimer;
		texlist_gfall.nbTexture = 1;

		njSetTexture(&texlist_gfall);

		mzDrawObject(oltGreenFlower1_gfall, CNK_SIMPLE);
	}
	njPopMatrixEx();
}

static Void ShadDisp(task* tp)
{
	njPushMatrixEx();
	{
		mzDrawObject(oltGreenFlower1_shadow, CNK_CHEAP);
	}
	njPopMatrixEx();
}

static Void BgDest(task* tp)
{
	return;
}


static Void Init()
{
	oltGreenFlower1->pTexList = texlist_LANDTX_GFZA1;

	pvmTableStg[3].texlist = texlist_LANDTX_GFZA1;

	tlsTableBg[0][0] = texlist_GFZA1_CFALL;
	tlsTableBg[0][1] = texlist_GFZA1_FWATER;
	tlsTableBg[0][2] = texlist_GFZA1_GFALL;

	LoadCnkLandTable(oltGreenFlower1);
	CreateParticleCore();

	texLoadPvmList(pvmTableStg, tlsTableStg);
	texLoadPvmList(pvmTableBg, tlsTableBg);

	objEditTable = (OBJ_EDITTABLE*)LoadSetFile("setgfzA1_s.bin", "setgfzA1_u.bin", 0x200);

	CreateSetObject(&objItemTable, objEditTable);

	Int backup = gmCurrentStageNum;
	gmCurrentStageNum = 80;
	fcLoadCameraFile();
	gmCurrentStageNum = backup;

	SetLight(0, &lightData_gfza1[0]);
	SetLight(1, &lightData_gfza1[1]);
	SetLight(2, &lightData_gfza1[2]);
	SetLight(3, &lightData_gfza1[3]);

	SetPlayerLight(0, 0);
	SetPlayerLight(1, 0);

	SetDefaultLight(2);
	SetDefaultPlayerLight(0);
	
	lightLoadFile("stgGFZA1_light.bin");

	task* tp = CreateElementalTask(IM_TASKWK, LEV_1, BgExec);
	if (tp)
	{
		bgTp = tp;

		tp->disp = BgDisp;
		tp->disp_sort = WaterDisp;
		tp->disp_shad = ShadDisp;
		tp->dest = BgDest;
	}

	if (gmPlayer1 == PLNO_KNUCKLES)
		LoadHeader_stg07();

	BGM_Volume(0);
	StgPlaySong("G_FLOWER_1.ADX");

	pDropRings = DropRings;
	pParticleFunc = SomethingParticleRelated;
	pDisplayItemBoxItemFunc = DisplayItemBoxItem;
	pWaterRippleFunc = (Void*)0x006EDAF0;
	pWater = (Void*)0x006EDEE0;
	LoadWaterSplashTextures();

	pStgCreateEffMessage = (Void*)0x006B6C20;
	pInitBlareSprite = (Void*)0x006BBAE0;
	pDrawBlareSprite = (Void*)0x006BC450;
	pFreeBlareSprite = (Void*)0x006BC4A0;

	SE_LoadSEEntry("se_ac_gfz.mlt", &GreenflowerSeEntry);

	if (gmPlayer1 == PLNO_MILES)
		LoadMLT("se_ch_tl_gfz.mlt");
	else if (gmPlayer1 == PLNO_KNUCKLES)
		LoadMLT("se_ch_kn_gfz.mlt");
}

static Void Free()
{
	SE_StopAll();
	texFreePvmList(pvmTableStg, tlsTableStg);
	
	FreeParticleCore();
	
	pDropRings = NULL;
	pParticleFunc = NULL;
	pDisplayItemBoxItemFunc = NULL;
	pWaterRippleFunc = NULL;

	njReleaseTexture(&texlist_bsplash);

	DestroyTask(bgTp);

	pStgCreateEffMessage = NULL;
	pInitBlareSprite = NULL;
	pDrawBlareSprite = NULL;
	pFreeBlareSprite = NULL;

	syFree(objEditTable);

	DestroyTask(LandManagerTp);

	if (gfzActive) gfzActive = FALSE;
}

static Void Exec(task* tp)
{
}

fcModuleInfo gfzAct1Info = {
	{"GFZACT1"},

	0,

	Init,
	Free,
	Exec
};

Void gfzact1_prolog()
{
	fcSetModuleInfo(&gfzAct1Info);
}

Void gfzact1_epilog()
{
}


Bool gfzA1Active = TRUE;

FunctionHook<Void>	inf_LoadSubPrg(0x00454520);
FunctionHook<Bool>	inf_CreateStagename(0x004728B0);

Bool CreateStagename_gfz()
{
	AsynNowLoading = FALSE;
	byte_93BEB2 = 1;

	texlist_stagename = texLoadTexturePvmFileMalloc("stg_titleGFZA1");

	if (!texlist_stagename)
	{
		AsynNowLoading = TRUE;
		return FALSE;
	}

	task* tp = CreateElementalTask(IM_TASKWK, LEV_0, StageNameDisplayExecutor);
	
	if (!tp)
	{
		njReleaseTexture(texlist_stagename);
		syFree(texlist_stagename);
		texlist_stagename = NULL;
		AsynNowLoading = TRUE;
		return FALSE;
	}

	tp->dest = StageNameDisplayDestructor;

	SE_Call(SN_VSSP, NULL, 0, 0);

	texLoadTexturePvmFile("MISSIONTEX_SO", &texlist_missiontex);
	texLoadTexturePvmFile("MISSIONTEX_SO2", &texlist_missiontex2);

	if (!gm2PMode)
	{
		CreateChildTask(IM_TASKWK, StageNameDisplayChild1, tp);
		CreateChildTask(IM_TASKWK, StageNameDisplayChild2, tp);
		CreateChildTask(IM_TASKWK, StageNameDisplayChild3, tp);
		CreateChildTask(IM_TASKWK, StageNameDisplayChild4, tp);
		CreateChildTask(IM_TASKWK, StageNameDisplayChild5, tp);
	}
	CreateChildTask(IM_TASKWK, StageNameDisplayChild6, tp);

	StagenameInitMissionText();

	return TRUE;
}

Bool hk_CreateStagename()
{
	Int stgBackup = gmCurrentStageNum;
	if (gfzActive && stgBackup == 13)
	{
		gmCurrentStageNum = 31;
	}
	Bool result = inf_CreateStagename.Original();
	if (gfzActive && stgBackup == 13)
	{
		gmCurrentStageNum = stgBackup;
	}

	if (gfzActive && gmCurrentStageNum == STAGE_GREENFLOWER1)
	{
		njReleaseTexture(texlist_stagename);
		syFree(texlist_stagename);
		texlist_stagename = NULL;
		switch (gmPlayer1)
		{
		case PLNO_SONIC:
		default:
			texlist_stagename = texLoadTexturePvmFileMalloc("stg_titleGFZA1");
			break;
		case PLNO_MILES:
			texlist_stagename = texLoadTexturePvmFileMalloc("stg_titleGFZA1_tl");
			break;
		case PLNO_KNUCKLES:
			texlist_stagename = texLoadTexturePvmFileMalloc("stg_titleGFZA1_kn");
			break;
		}
	}

	return result;
}

Void hk_LoadSubPrg()
{
	if ((gmCurrentStageNum == STAGE_GREENFLOWER1 && gfzActive))
	{
		fcSetModuleInfo(&gfzAct1Info);
	}
	else
	{
		inf_LoadSubPrg.Original();
	}
}

Void gfzA1Init()
{
	oltGreenFlower1 = mzLoadSA2LandtableFile("gfz/act1/oltGreenFlower1");

	oltGreenFlower1_cfall = mzLoadChunkObject("gfz/act1/gfzAct1_cfall");
	oltGreenFlower1_fwater = mzLoadChunkObject("gfz/act1/gfzAct1_fwater");
	oltGreenFlower1_gfall = mzLoadChunkObject("gfz/act1/gfzAct1_gfall");

	oltGreenFlower1_grass = mzLoadChunkObject("gfz/act1/gfzAct1_grass");
	oltGreenFlower1_rail = mzLoadChunkObject("gfz/act1/gfzAct1_rail");

	oltGreenFlower1_shadow = mzLoadChunkObject("gfz/act1/gfzAct1_shadow");

	oltGreenFlower1_bg = mzLoadChunkObject("gfz/act1/gfzAct1_bg");
	oltGreenFlower1_scroll = mzLoadChunkObject("gfz/act1/gfzAct1_scroll");

	inf_CreateStagename.Hook(hk_CreateStagename);
	inf_LoadSubPrg.Hook(hk_LoadSubPrg);
}