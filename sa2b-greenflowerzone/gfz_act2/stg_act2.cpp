#include "ninja.h"
#include "SA2StructsNew.h"
#include "SA2FunctionsNew.h"
#include "SA2EnumsNew.h"
#include "SA2VariablesNew.h"
#include "mz_lib.h"

#include "o_flower.h"
#include "o_tree.h"
#include "o_bush.h"

#include "njdef.h"
#include "BGTEX_GFZA2.tls"

static OBJ_LANDTABLE* oltGreenFlower2;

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

	{ IM_TASKWK | IM_FORCEWK, LEV_2, 0x0, 0.0f, Savepoint, "SAVEPOINT" }, // 8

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

	{ IM_TASKWK, LEV_2, 0x4, 0.0f, LightSW, "LIGHT SW" }, // 2B
	{ IM_TASKWK, LEV_2, 0x4, 0.0f, EnemyKumi, "E KUMI" }, // 2C
	{ IM_TASKWK, LEV_2, 0x4, 0.0f, EnemyAI, "E AI" }, // 2D
	{ IM_TASKWK, LEV_2, 0x4, 0.0f, EnemyKyoko, "E KYOKO" }, // 2E
	{ IM_TASKWK, LEV_2, 0x4, 0.0f, EnemyNamie, "E NAMIE" }, // 2F
	{ IM_TASKWK, LEV_2, 0x4, 0.0f, EnemyGold, "E GOLD" }, // 30
	{ IM_TASKWK, LEV_2, 0x5, 1000000.0f, EnemyPath, "E PATH" }, // 31
	{ IM_TASKWK, LEV_2, 0x4, 0.0f, EnemyEmi, "E EMI" }, // 32
	{ IM_TASKWK, LEV_2, 0x4, 0.0f, EnemySaru, "E SARU" }, // 33
	{ IM_TASKWK, LEV_2, 0x4, 0.0f, EnemyUnidu, "E UNI" }, // 34
	{ IM_TASKWK, LEV_2, 0x4, 0.0f, EnemyBeeton, "E BEETON" }, // 35
	{ IM_TASKWK, LEV_2, 0x4, 0.0f, EnemyBatabata, "E BATABATA" }, // 36

	{ IM_TASKWK, LEV_2, 0x5, 1000000.0f, BigTheCat, "BIGTHECAT" }, // 37

	{ IM_TASKWK, LEV_2, 0x0, 0.0f, Flower, "GFZ FLOWER" }, // 38
	{ IM_TASKWK, LEV_2, 0x0, 0.0f, Tree, "GFZ TREE" }, // 39
	{ IM_TASKWK, LEV_2, 0x1, 640000.0f, Toge, "TOGE" }, // 3A

	{ IM_TASKWK, LEV_2, 0x4, 0.0f, EnemyE1000, "E 1000" }, // 3B

	{ IM_TASKWK, LEV_2, 0x0, 0.0f, Bush, "GFZ BUSH" }, // 39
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

	gTexlists_gh_toge,
	NULL
};

static TEX_PVMTABLE pvmTableStg[] = {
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
	{"BGTEX_GFZA2",			texlist_BGTEX_GFZA2},
	NULL,
};

lightData lightData_gfza2[] =
{
  { { 0.3f, 0.1f, 1.0f }, 1.0f, 0.5f, 1.0f, 1.0f, 1.0f },
  { { 0.3f, 0.1f, 1.0f }, 1.0f, 0.5f, 1.0f, 1.0f, 1.0f },
  { { 0.3f, 0.1f, 1.0f }, 1.0f, 0.5f, 1.0f, 1.0f, 1.0f },
  { { 0.3f, 0.1f, 1.0f }, 1.0f, 0.5f, 1.0f, 1.0f, 1.0f },
  { { 0.3f, 0.1f, 1.0f }, 0.5f, 0.43f, 0.0f, 0.0f, 1.0f }
};

/*
static task* bgTp;

static Void BgExec(task* tp)
{
	taskwk* twp = tp->twp;

	++twp->wtimer;
}

static Void BgDisp(task* tp)
{
	if (((PoseEffectFlag != 1 || CurrentScreen) && (PoseEffectFlag != 2 || CurrentScreen != 1) && PoseEffectFlag != 3))
	{
		NJS_POINT3 pos = pCameraPos[CurrentScreen]->pos;

		pos.y += 50.0f;

		njPushMatrixEx();
		{
			njTranslateV(NULL, &pos);

			njSetTexture(texlist_BGTEX_GFZ);

			mzDrawObject(oltGreenFlower1_bg, CNK_SIMPLE);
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


		OnControl3D(NJD_CONTROL_3D_SHADOW | NJD_CONTROL_3D_TRANS_MODIFIER);

		njSetTexture(texlist_LANDTX_GFZA1);

		mzDrawObject(oltGreenFlower1_grass, CNK_SIMPLE);
		mzDrawObject(oltGreenFlower1_rail, CNK_SIMPLE);

		OffControl3D(NJD_CONTROL_3D_SHADOW | NJD_CONTROL_3D_TRANS_MODIFIER);
	}
	njPopMatrixEx();
}

static Void GfzBgDisp(task* tp)
{
	BgDisp(tp);
	WaterDisp(tp);
}

static Void BgDest(task* tp)
{
	return;
}

*/

static Void Init()
{
	oltGreenFlower2->pTexList = NULL;

	LoadCnkLandTable(oltGreenFlower2);
	CreateParticleCore();

	texLoadPvmList(pvmTableStg, tlsTableStg);
	texLoadPvmList(pvmTableBg, tlsTableBg);

	objEditTable = (OBJ_EDITTABLE*)LoadSetFile("setgfzA2_s.bin", "setgfzA2_u.bin", 0x200);

	CreateSetObject(&objItemTable, objEditTable);

	fcLoadCameraFile();

	SetLight(0, &lightData_gfza2[0]);
	SetLight(1, &lightData_gfza2[1]);
	SetLight(2, &lightData_gfza2[2]);
	SetLight(3, &lightData_gfza2[3]);

	SetPlayerLight(0, 0);
	SetPlayerLight(1, 0);

	SetDefaultLight(2);
	SetDefaultPlayerLight(0);
	
	lightLoadFile("stg10_light.bin");

	BGM_SetFile("G_FLOWER_2.ADX");
	BGM_Replay();

	/*
	task* tp = CreateElementalTask(IM_TASKWK, LEV_1, BgExec);
	if (tp)
	{
		bgTp = tp;

		tp->disp = BgDisp;
		tp->disp_dely = WaterDisp;
		//tp->disp_shad = ShadDisp;
		tp->dest = BgDest;
	}
	*/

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

	SE_LoadSEEntry("se_ac_gfz.mlt", &GreenHillSeEntry);
}

static Void Free()
{
	texFreePvmList(pvmTableStg, tlsTableStg);
	
	FreeParticleCore();
	
	pDropRings = NULL;
	pParticleFunc = NULL;
	pDisplayItemBoxItemFunc = NULL;
	pWaterRippleFunc = NULL;

	njReleaseTexture(&texlist_bsplash);

	pStgCreateEffMessage = NULL;
	pInitBlareSprite = NULL;
	pDrawBlareSprite = NULL;
	pFreeBlareSprite = NULL;
}

static Void Exec(task* tp)
{
}

fcModuleInfo gfzAct2Info = {
	{"GFZACT2"},

	0,

	Init,
	Free,
	Exec
};

Void gfzact2_prolog()
{
	fcSetModuleInfo(&gfzAct2Info);
}

Void gfzact2_epilog()
{
}

Void gfzA2Init()
{
	startPosSonic1P[3].angy[0] = 0;
	startPosSonic1P[3].angy[1] = 0;
	startPosSonic1P[3].angy[2] = 0;
	startPosSonic1P[3].pos[0].x = 0.0f;
	startPosSonic1P[3].pos[0].y = 0.0f;
	startPosSonic1P[3].pos[0].z = 0.0f;
	startPosSonic1P[3].pos[1].x = 0.0f;
	startPosSonic1P[3].pos[1].y = 0.0f;
	startPosSonic1P[3].pos[1].z = 0.0f;
	startPosSonic1P[3].pos[2].x = 0.0f;
	startPosSonic1P[3].pos[2].y = 0.0f;
	startPosSonic1P[3].pos[2].z = 0.0f;

	oltGreenFlower2 = mzLoadSA2LandtableFile("gfz/act2/oltGreenFlower2");

	//inf_LoadSubPrg.Hook(hk_LoadSubPrg);
	fcModuleList[27].fcModProlog = gfzact2_prolog;
	fcModuleList[27].fcModEpilog = gfzact2_epilog;
}