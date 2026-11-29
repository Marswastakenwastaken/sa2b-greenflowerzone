#include "modloader.h"
#include "gfz_act1/stg_act1.h"
#include "gfz_act2/stg_act2.h"
#include "object/o_internal.h"
#include "mz_lib.h"
#include "gfz_savedata.h"

INITGLOBALHELPERS;
INITGLOBALPATH;


Bool stgEvent;
Bool evSHC;

Void InitAdvertise(Bool isKnucklesNewTricks);

Bool gfzActive = FALSE;

FunctionHook<Void>	inf_SeqInitMiniEvent(0x004588F0);

FunctionHook<Bool>	inf_CheckForMiniEvent(0x00458970);

Bool hk_CheckForMiniEvent()
{
	if (stgEvent && (SeqData.mevActive && gfzActive) && (gmCurrentStageNum == STAGE_GREENFLOWER1 && playerpwp[0]->characterno == PLNO_SONIC))
	{
		if (SeqData.seqActive) return TRUE;
		else return FALSE;
	}
	else
	{
		return inf_CheckForMiniEvent.Original();
	}
}

Void hk_SeqInitMiniEvent()
{
	if (stgEvent && (SeqData.mevActive && gfzActive) && (gmCurrentStageNum == STAGE_GREENFLOWER1 && playerpwp[0]->characterno == PLNO_SONIC))
	{
		if (SeqData.seqActive)
		{
			miniEventLoadFiles(55);
			miniEventSetUp();
			SeqData.mevActive = FALSE;
			return;
		}
	}

	inf_SeqInitMiniEvent.Original();
}

UsercallFunc(Sint8, inf_SE_Call, (Sint32 tone, const void* id, Sint32 pri, Sint32 volofs), (tone, id, pri, volofs), 0x00437260, rAL, rESI, stack4,stack4,stack4);

Sint8 hk_SE_Call(Sint32 tone, const void* id, Sint32 pri, Sint32 volofs)
{
	Int entry = inf_SE_Call.Original(tone, id, pri, volofs);

	if (tone == SN_EME && gmCurrentStageNum == STAGE_GREENFLOWER1 && gfzActive)
	{
		_SEENTRY* seEntry = &sework->sebuf[entry];

		seEntry->timer = 240;
	}

	return entry;
}

FunctionHook<Void>	inf_InitGame(0x00439610);

Void hk_InitGame()
{
	if (gmCurrentStageNum == 80)
	{
		gmCurrentStageNum = STAGE_GREENFLOWER1;
		gfzActive = TRUE;
	}

	inf_InitGame.Original();
}

MOD_INIT(const char* path, const HelperFunctions& helperFunctions, unsigned int modIndex)
{
	SETGLOBALHELPERS(helperFunctions);
	SETGLOBALPATH(path);

	GETMODBYDLL(csp, "CharacterSelectPlus.dll");
	GETMODBYDLL(knux, "Knuckles-new-tricks.dll");

	mzPrintDebug("Begin mod initialization.");
	mzPrintDebug("Mod created by HedgeWedge. Programmed by Mars.");
	mzPrintDebug("Build Date: " __TIMESTAMP__);
	
	if (csp)
	{
		Int usrChoice = MessageBox(NULL, L"Character Select Plus is loaded.\n\n"
			L"This mod will cause issues with Greenflower Zone.\n\n"
			L"Do you want to continue?",
			L"Greenflower Zone: Character Select Plus Active",
			MB_YESNO|MB_DEFBUTTON2|MB_ICONWARNING);

		if (usrChoice == IDNO) exit(EXIT_FAILURE);
	}

	inf_SE_Call.Hook(hk_SE_Call);

	InitFlower();
	InitTree();
	InitBush();
	InitSpike();
	InitEmblem();
	InitGfzWall();

	InitAdvertise(!!knux);

	InitSaveFile();

	gfzA1Init();
	//gfzA2Init();

	STARTCONFIG(config, path);
	{
		stgEvent = GETBOOL(config, "opt", "stgEvent", TRUE);
		evSHC = GETBOOL(config, "opt", "evSHC", TRUE);
	}
	ENDCONFIG(config);

	inf_SeqInitMiniEvent.Hook(hk_SeqInitMiniEvent);
	inf_CheckForMiniEvent.Hook(hk_CheckForMiniEvent);

	inf_InitGame.Hook(hk_InitGame);

	mzPrintDebug("End mod initialization.");
}

RF_INIT(const RFAPI* pApi, const char* puPath, const HelperFunctions& pHelpFuncs, size_t ixMod)
{
	mzRFInit(pApi);
	
	return 0;
}

EXPORT_MODINFO;