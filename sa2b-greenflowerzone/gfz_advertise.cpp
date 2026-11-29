#include "ninja.h"
#include "SA2StructsNew.h"
#include "SA2FunctionsNew.h"
#include "SA2EnumsNew.h"
#include "SA2VariablesNew.h"
#include "gfz_savedata.h"
#include "mz_lib.h"

extern Bool gfzActive;

#pragma region storyMain

FunctionHook<Void, task*>	inf_storyMainExec(0x0067BDF0);
FunctionHook<Void, task*>	inf_storyMainDisp(0x0067C0F0);

FunctionHook<Void>	inf_storyMain_prolog(0x0067CAB0);
FunctionHook<Void>	inf_storyMain_epilog(0x0067CB30);

FunctionHook<Int>	inf_inputStoryMain(0x00670A90);

UsercallFuncVoid(inf_storyMainDrawSelect, (Int story, Int last), (story, last), 0x0067BB50, rECX, stack4);


NJS_TEXLIST* texlist_storymain_gfz;
NJS_TEXANIM StoryMainPvrsGFZ[] =
{
	{95, 75, 0, 0, 10, 9, 245, 184, 0, 0}
};

Void hk_storyMain_prolog()
{
	if (!MENUDATA_STORYMAIN.menu.texturesLoaded)
	{
		texlist_storymain_gfz = texLoadTexturePvmFileMalloc("storyMain_gfz");
	}

	inf_storyMain_prolog.Original();
}

Void hk_storyMain_epilog()
{
	if (MENUDATA_STORYMAIN.menu.texturesLoaded)
	{
		njReleaseTexture(texlist_storymain_gfz);
	}

	inf_storyMain_epilog.Original();
}

Void storyGFZ_DrawSprite(Int n, Float scl, NJS_POINT3* pos, Uint32 attr)
{
	NJS_SPRITE _sprite;

	_sprite.tlist = texlist_storymain_gfz;
	_sprite.tanim = StoryMainPvrsGFZ;

	_sprite.sx = scl;
	_sprite.sy = scl;

	_sprite.p.x = pos->x;
	_sprite.p.y = pos->y;

	_sprite.ang = 0;

	njDrawSprite2DAlphaSorting(&_sprite, n, pos->z, attr);
}

Bool gfzSel = FALSE;
Bool showGFZ = FALSE;
Bool GFZaction = FALSE;
Float gfzFade = 0.0f;

Void hk_storyMainExec(task* tp)
{
	inf_storyMainExec.Original(tp);

	if (showGFZ)
		GFZaction = TweenFloat(&gfzFade, 1.0f, 0.03f);
	else
		GFZaction = TweenFloat(&gfzFade, 0.0f, 0.03f);

	MENUDATA_STORYMAIN.menu.action |= GFZaction;
}

Void hk_storyMainDisp(task* tp)
{
	inf_storyMainDisp.Original(tp);

	if (gfzFade != 0.0f)
	{
		SetConstantAlpha(gfzFade);

		NJS_POINT3 _pos = { 531.0f, 370.0f, 1.0f };

		storyGFZ_DrawSprite(0, 1.0f, &_pos, NJD_SPRITE_ALPHA|NJD_SPRITE_COLOR);

		_pos.z += 1.0f;

		if (gfzSel) storyMain_DrawSprite(STRY_CSOL_SQUARE, 1.0f, &_pos, NJD_SPRITE_ALPHA|NJD_SPRITE_COLOR);

		ResetMaterial();
	}
}

FunctionHook<Void>	inf_storyMain_Hide(storyMain_Hide);

Void hk_storyMain_Hide()
{
	inf_storyMain_Hide.Original();

	showGFZ = FALSE;
}

Int hk_inputStoryMain()
{
	switch (AdvaData.submode)
	{
	case SASTORY_INITMAIN:
		showGFZ = TRUE;
		break;
	case SASTORY_INITSCENESWITCH:
		showGFZ = FALSE;
		break;
	case SASTORY_MAIN:
		if (SWDATAE[0] & PDD_DGT_KD && !gfzSel)
		{
			gfzSel = TRUE;
			SE_Call(SN_CURSOR, NULL, 0, 0);
			return 0;
		}
		if (SWDATAE[0] & PDD_DGT_KU && gfzSel)
		{
			gfzSel = FALSE;
			SE_Call(SN_CURSOR, NULL, 0, 0);
			return 0;
		}

		if (gfzSel)
		{
			if (SWDATAE[0] & (PDD_DGT_ST|PDD_DGT_TA))
			{
				SE_Call(SN_DECIDE, NULL, 0, 0);
				
				SetSeqCtrl(20, 0);
				storyMain_Hide();
				
				gfzSel = FALSE;
				
				pMenuScreenEffect->menu.active = FALSE;

				AdvaData.submode = SASTORY_EXITTOGAME;
				return 0;
			}
		}
		break;
	}

	return inf_inputStoryMain.Original();
}

Void hk_storyMainDrawSelect(Int story, Int last)
{
	if (gfzSel) return;
	
	inf_storyMainDrawSelect.Original(story, last);
}


Void InitStoryMain()
{
	inf_storyMain_prolog.Hook(hk_storyMain_prolog);
	inf_storyMain_epilog.Hook(hk_storyMain_epilog);

	inf_storyMainDisp.Hook(hk_storyMainDisp);
	inf_storyMainExec.Hook(hk_storyMainExec);

	inf_storyMain_Hide.Hook(hk_storyMain_Hide);
	inf_inputStoryMain.Hook(hk_inputStoryMain);

	inf_storyMainDrawSelect.Hook(hk_storyMainDrawSelect);
}

#pragma endregion

#pragma region stageMap

NJS_TEXLIST* texlist_stageMap_gfz;

NJS_TEXANIM StageMapPvrsGFZ[] =
{
	{101, 101, 0, 0, 0, 0, 256, 256, 0, 0},
	{59, 59, 0, 0, 0, 0, 256, 256, 1, 0},
	{59, 59, 0, 0, 0, 0, 256, 256, 2, 0},
	{59, 59, 0, 0, 0, 0, 256, 256, 3, 0},
};

FunctionHook<Void> inf_stageMap_prolog(0x00677AE0);
FunctionHook<Void> inf_stageMap_epilog(0x00677B60);

FunctionHook<Void, task*> inf_stageMapDisp(0x006777C0);
FunctionHook<Void, task*> inf_stageMapExec(0x00677350);
FunctionHook<Int> inf_MenuStageMap(0x00672760);

Void hk_stageMap_prolog()
{
	if (!MENUDATA_STAGEMAP.menu.texturesLoaded)
	{
		texlist_stageMap_gfz = texLoadTexturePvmFileMalloc("stageMap_gfz");
	}

	inf_stageMap_prolog.Original();
}

Void hk_stageMap_epilog()
{
	if (MENUDATA_STAGEMAP.menu.texturesLoaded)
	{
		njReleaseTexture(texlist_stageMap_gfz);
		texlist_stageMap_gfz = NULL;
	}

	inf_stageMap_epilog.Original();
}

Void stageGFZ_DrawSprite(Int n, Float scl, NJS_POINT3* pos, Uint32 attr)
{
	NJS_SPRITE _sprite;

	_sprite.tlist = texlist_stageMap_gfz;
	_sprite.tanim = StageMapPvrsGFZ;

	_sprite.sx = scl;
	_sprite.sy = scl;

	_sprite.p.x = pos->x;
	_sprite.p.y = pos->y;

	_sprite.ang = 0;

	njDrawSprite2DAlphaSorting(&_sprite, n, pos->z, attr);
}

struct gfzStageMap
{
	Bool gfzSelect;
	Bool charVisible;
	Bool missionVisible;
	Int charSelect;
	Int missionSelect;
} gfzStageMap;

UsercallFunc(Int, inf_stageMapMove, (Int direction), (direction), 0x677BF0, rEAX, rEAX);

static Void sub_666CA0(NJS_VECTOR* pos, Float scl)
{
	void* fptr = (void*)0x00666CA0;

	__asm
	{
		push scl
		mov eax, [pos]

		call fptr

		add esp, 4
	}
}

static Void MenuDrawText(Int stringIdx, NJS_VECTOR* pos, Float scl)
{
	void* fptr = (void*)0x00666F90;

	__asm
	{
		push scl
		push pos
		mov eax, stringIdx

		call fptr

		add esp, 8
	}
}

VoidFunc(DrawStageMapTextBG, 0x00675D50);

Void hk_stageMapDisp(task* tp)
{
	Bool ui2visibleOld = MENUDATA_STAGEMAP.ui2Visible;
	if (gfzStageMap.gfzSelect)
	{
		MENUDATA_STAGEMAP.ui2Visible = FALSE;
	}

	inf_stageMapDisp.Original(tp);

	MENUDATA_STAGEMAP.ui2Visible = ui2visibleOld;

	if (stageMap.bgFade != 0.0f)
	{
		SetConstantMaterial(1.0f, stageMap.bgFade, stageMap.bgFade, stageMap.bgFade);

		NJS_POINT3 _pos2;

		_pos2.x = (333.0f + stageMap.bgPosition) + stageMapColumnOffset;
		_pos2.y = 362.0f;
		_pos2.z = -900.0f;

		stageGFZ_DrawSprite(0, 1.0f, &_pos2, NJD_SPRITE_ALPHA | NJD_SPRITE_COLOR);

		ResetMaterial();
	}

	if (MENUDATA_STAGEMAP.uiVisible)
	{
		SetConstantAlpha(stageMap.bgFade);

		NJS_POINT3 _pos;

		_pos.x = (stageMap.bgPosition + 60.f * 6 + 30) + stageMapColumnOffset;
		_pos.y = (60.f * 6 + 30);
		_pos.z = -100.0f;

		if (gfzStageMap.gfzSelect && (!gfzStageMap.charVisible && !gfzStageMap.missionVisible))
		{
			SetConstantAlpha(1.0f);

			Float scl = njCos((5 * gmTimer) * 182.04f) * 0.1f + 1.1f;

			stageMap_DrawSprite(TEX_STG_CHR_QUESTION, scl, &_pos, NJD_SPRITE_ALPHA | NJD_SPRITE_COLOR);
			_pos.z += 1.0f;
			stageMap_DrawSprite(TEX_STG_CSOL, scl, &_pos, NJD_SPRITE_ALPHA | NJD_SPRITE_COLOR);
		}
		else
		{
			SetConstantAlpha(0.8f);

			stageMap_DrawSprite(TEX_STG_CHR_QUESTION, 0.7f, &_pos, NJD_SPRITE_ALPHA | NJD_SPRITE_COLOR);
		}

		if (gfzStageMap.charVisible)
		{
			SetConstantAlpha(0.5f);

			_pos.x = 388.f;
			_pos.y = 302.f;
			_pos.z = -95.0f;

			NJS_POINT3 _scl =
			{
				1.0f,
				0.75f,
				1.0f
			};

			stageMap_DrawSpriteScl(TEX_STG_BTN_S, &_scl, &_pos, NJD_SPRITE_ALPHA | NJD_SPRITE_COLOR);

			SetConstantAlpha(1.0f);

			_pos.x = 305.f;
			_pos.y = 302.f;
			_pos.z = -90.0f;
			stageMap_DrawSprite(TEX_STG_CHR_SONIC, 1.0f, &_pos, NJD_SPRITE_ALPHA | NJD_SPRITE_COLOR);
			if (gfzStageMap.charSelect == 0)
			{
				_pos.z += 1.0f;
				stageMap_DrawSprite(TEX_STG_CSOL, 1.0f, &_pos, NJD_SPRITE_ALPHA | NJD_SPRITE_COLOR);
			}

			_pos.x += 84.f;
			stageMap_DrawSprite(TEX_STG_CHR_TAILS, 1.0f, &_pos, NJD_SPRITE_ALPHA | NJD_SPRITE_COLOR);
			if (gfzStageMap.charSelect == 1)
			{
				_pos.z += 1.0f;
				stageMap_DrawSprite(TEX_STG_CSOL, 1.0f, &_pos, NJD_SPRITE_ALPHA | NJD_SPRITE_COLOR);
			}

			_pos.x += 84.f;
			stageMap_DrawSprite(TEX_STG_CHR_KNUCKLES, 1.0f, &_pos, NJD_SPRITE_ALPHA | NJD_SPRITE_COLOR);
			if (gfzStageMap.charSelect == 2)
			{
				_pos.z += 1.0f;
				stageMap_DrawSprite(TEX_STG_CSOL, 1.0f, &_pos, NJD_SPRITE_ALPHA | NJD_SPRITE_COLOR);
			}

			ResetMaterial();
		}

		if (gfzStageMap.missionVisible)
		{
			SetConstantAlpha(0.5f);

			_pos.x = 388.f;
			_pos.y = 203.f;
			_pos.z = -95.0f;

			NJS_POINT3 _scl =
			{
				1.0f,
				0.75f,
				1.0f
			};
			
			stageMap_DrawSpriteScl(TEX_STG_BTN_S, &_scl, &_pos, NJD_SPRITE_ALPHA | NJD_SPRITE_COLOR);

			SetConstantAlpha(1.0f);

			_pos.x = 305.f;
			_pos.y = 203.f;
			_pos.z = -90.0f;
			stageGFZ_DrawSprite(1, 1.0f, &_pos, NJD_SPRITE_ALPHA | NJD_SPRITE_COLOR);

			NJS_POINT3 _pos2;
			_pos2 = _pos;
			_pos2.x += 59 / 2;
			_pos2.y += 59 / 2;
			_pos2.z += 5.0f;
			stageMap_DrawSprite(stageMap_RankPvrs[modSaveData.missionCompleted[0]], 0.5f, &_pos2, NJD_SPRITE_ALPHA | NJD_SPRITE_COLOR);
			if (gfzStageMap.missionSelect == 0)
			{
				_pos.z += 1.0f;
				stageMap_DrawSprite(TEX_STG_CSOL, 1.0f, &_pos, NJD_SPRITE_ALPHA | NJD_SPRITE_COLOR);
			}

			_pos.x += 84.f;
			stageGFZ_DrawSprite(2, 1.0f, &_pos, NJD_SPRITE_ALPHA | NJD_SPRITE_COLOR);

			_pos2 = _pos;
			_pos2.x += 59 / 2;
			_pos2.y += 59 / 2;
			_pos2.z += 5.0f;
			stageMap_DrawSprite(stageMap_RankPvrs[modSaveData.missionCompleted[1]], 0.5f, &_pos2, NJD_SPRITE_ALPHA | NJD_SPRITE_COLOR);
			if (gfzStageMap.missionSelect == 1)
			{
				_pos.z += 1.0f;
				stageMap_DrawSprite(TEX_STG_CSOL, 1.0f, &_pos, NJD_SPRITE_ALPHA | NJD_SPRITE_COLOR);
			}

			_pos.x += 84.f;
			stageGFZ_DrawSprite(3, 1.0f, &_pos, NJD_SPRITE_ALPHA | NJD_SPRITE_COLOR);

			_pos2 = _pos;
			_pos2.x += 59 / 2;
			_pos2.y += 59 / 2;
			_pos2.z += 5.0f;
			stageMap_DrawSprite(stageMap_RankPvrs[modSaveData.missionCompleted[2]], 0.5f, &_pos2, NJD_SPRITE_ALPHA | NJD_SPRITE_COLOR);
			if (gfzStageMap.missionSelect == 2)
			{
				_pos.z += 1.0f;
				stageMap_DrawSprite(TEX_STG_CSOL, 1.0f, &_pos, NJD_SPRITE_ALPHA | NJD_SPRITE_COLOR);
			}

			ResetMaterial();
		}

		NJS_POINT3 _pos3;

		_pos3.x = 0.0f;
		_pos3.y = 28.0f;
		_pos3.z = -50.0f;
		if (gfzStageMap.gfzSelect)
		{
			DrawStageMapTextBG();
			if (gfzStageMap.charVisible && !gfzStageMap.missionVisible)
				MenuDrawText(78, &_pos3, 1.0f);
			else if (gfzStageMap.missionVisible)
				MenuDrawText(77, &_pos3, 1.0f);
			else
				MenuDrawText(76, &_pos3, 1.0f);
		}

		ResetMaterial();
	}
}


Int hk_stageMapMove(Int direction)
{

	if (!gfzStageMap.gfzSelect)
	{
		if (direction == 2 && stageMapSelectedLevel == 17)
		{
			pMenuStageMap->bgPage = 0;
			stageMapSelectedLevel = 18;
			gfzStageMap.gfzSelect = TRUE;
			return 1;
		}
		else if (direction == 1 && stageMapSelectedLevel == 18)
		{
			pMenuStageMap->bgPage = 0;
			stageMapSelectedLevel = 18;
			gfzStageMap.gfzSelect = TRUE;
			return 1;
		}
		else if (direction == 3 && stageMapSelectedLevel == 20)
		{
			pMenuStageMap->bgPage = 0;
			stageMapSelectedLevel = 18;
			gfzStageMap.gfzSelect = TRUE;
			return 1;
		}
	}
	else
	{
		if (direction == 0 && stageMapSelectedLevel == 18)
		{
			stageMapSelectedLevel = 18;
			gfzStageMap.gfzSelect = FALSE;
			return 1;
		}
		else if (direction == 3 && stageMapSelectedLevel == 18)
		{
			if (stageMap.isStageUnlocked[17])
				stageMapSelectedLevel = 17;
			else
				stageMapSelectedLevel = 16;

			gfzStageMap.gfzSelect = FALSE;
			return 1;
		}
		else if (direction == 2 && stageMapSelectedLevel == 18)
		{
			stageMapSelectedLevel = 20;
			gfzStageMap.gfzSelect = FALSE;
			return 1;
		}
	}

	return inf_stageMapMove.Original(direction);
}

Int hk_MenuStageMap()
{
	if (gfzStageMap.gfzSelect)
	{
		if (AdvaData.submode == STAGEMAP_INPUT)
		{
			if (!MENUDATA_STAGEMAP.bgAction)
			{
				if (SWDATAE[0] & (PDD_DGT_ST | PDD_DGT_TA))
				{
					SE_Call(SN_DECIDE, NULL, 0, 0);

					gfzStageMap.charVisible = TRUE;

					AdvaData.submode = 6;

					return 0;
				}
			}
		}
		else if (AdvaData.submode == 6)
		{
			if (!MENUDATA_STAGEMAP.bgAction)
			{
				AdvaPlaySerif(ADVA_CHARACTER);
				AdvaData.submode = 7;
			}
			return 0;
		}
		else if (AdvaData.submode == 7)
		{
			if (!MENUDATA_STAGEMAP.bgAction)
			{
				if (SWDATAE[0] & (PDD_DGT_TB))
				{
					SE_Call(SN_WNDCLOSE, NULL, 0, 0);
					gfzStageMap.charVisible = FALSE;

					AdvaData.submode = STAGEMAP_INPUT;

					return 0;
				}

				if (SWDATAE[0] & (PDD_DGT_KR))
				{
					if (gfzStageMap.charSelect < 2)
					{
						++gfzStageMap.charSelect;
						SE_Call(SN_CURSOR, NULL, 0, 0);
					}

					return 0;
				}
				if (SWDATAE[0] & (PDD_DGT_KL))
				{
					if (gfzStageMap.charSelect > 0)
					{
						--gfzStageMap.charSelect;
						SE_Call(SN_CURSOR, NULL, 0, 0);
					}

					return 0;
				}

				if (SWDATAE[0] & (PDD_DGT_TA))
				{
					SE_Call(SN_DECIDE, NULL, 0, 0);
					gfzStageMap.missionVisible = TRUE;

					AdvaData.submode = 8;

					return 0;
				}
			}
			return 0;
		}
		else if (AdvaData.submode == 8)
		{
			if (!MENUDATA_STAGEMAP.bgAction)
			{
				if (SWDATAE[0] & (PDD_DGT_TB))
				{
					SE_Call(SN_WNDCLOSE, NULL, 0, 0);
					gfzStageMap.missionVisible = FALSE;

					AdvaData.submode = 6;

					return 0;
				}

				if (SWDATAE[0] & (PDD_DGT_KR))
				{
					if (gfzStageMap.missionSelect < 2)
					{
						++gfzStageMap.missionSelect;
						SE_Call(SN_CURSOR, NULL, 0, 0);
					}

					return 0;
				}
				if (SWDATAE[0] & (PDD_DGT_KL))
				{
					if (gfzStageMap.missionSelect > 0)
					{
						--gfzStageMap.missionSelect;
						SE_Call(SN_CURSOR, NULL, 0, 0);
					}

					return 0;
				}

				if (SWDATAE[0] & (PDD_DGT_TA))
				{
					SE_Call(SN_DECIDE, NULL, 0, 0);
					gfzStageMap.charVisible = FALSE;
					gfzStageMap.missionVisible = FALSE;

					IngameFlag = 3;

					MENUDATA_STAGEMAP.selectedStage = 0;
					BackupMenuData();
					showMenuControls = FALSE;
					pMenuStageMap->menu.active = FALSE;
					pMenuStageMap->menu.visible = FALSE;

					AdvaData.submode = STAGEMAP_GOTOGAME;

					return 0;
				}
			}
			return 0;
		}
		else if (AdvaData.submode == STAGEMAP_GOTOGAME)
		{
			if (!MENUDATA_STAGEMAP.menu.action)
			{
				SetCurrentLevel(80);

				gmPlayer1 = gfzStageMap.charSelect * 2;
				gmMission = gfzStageMap.missionSelect;

				gmSplitScreen = FALSE;
				gm2PMode = 0;
				gmTrialStatus = 0;

				gmNextGlobalMode = MD_ACTION_INIT;

				SeqData.seqActive = 0;
				SeqData.mevActive = FALSE;

				return 1;
			}
		}
	}

	return inf_MenuStageMap.Original();
}


FunctionHook<Void, Void*> inf_DrawLevelPanel(0x00676690);

Void hk_DrawLevelPanel(Void* stgInfo)
{
	if (!gfzStageMap.gfzSelect)
		inf_DrawLevelPanel.Original(stgInfo);
}


FunctionHook<Void> inf_DrawStageInfo(0x00676A60);

Void hk_DrawStageInfo()
{
	if (!gfzStageMap.gfzSelect)
		inf_DrawStageInfo.Original();
}

Void InitStageMap()
{
	for (int i = 1; i < ARRAYSIZE(StageMapPvrsGFZ); ++i)
	{
		StageMapPvrsGFZ[i].cx = StageMapPvrsGFZ[i].sx / 2;
		StageMapPvrsGFZ[i].cy = StageMapPvrsGFZ[i].sy / 2;
	}

	inf_stageMapMove.Hook(hk_stageMapMove);
	inf_MenuStageMap.Hook(hk_MenuStageMap);

	inf_stageMap_prolog.Hook(hk_stageMap_prolog);
	inf_stageMap_epilog.Hook(hk_stageMap_epilog);

	inf_stageMapDisp.Hook(hk_stageMapDisp);

	inf_DrawLevelPanel.Hook(hk_DrawLevelPanel);
	inf_DrawStageInfo.Hook(hk_DrawStageInfo);
}

#pragma endregion

#pragma region seqctrl

SEQ_SECTION seqSecGFZ[] =
{
	{
		SEQ_TYPE_EVENT,
		PLNO_SONIC,
		STAGE_BASICTEST,
		{56, E_NONE, E_NONE, E_NONE}
	},
	{
		SEQ_TYPE_STAGE,
		PLNO_SONIC,
		80,
		{E_NONE, E_NONE, E_NONE, E_NONE}
	},
	{
		SEQ_TYPE_TITLE
	},
};

FunctionHook<Void>	inf_SeqCtrl(0x004586A0);

Void hk_SeqCtrl()
{
	inf_SeqCtrl.Original();

	if (SeqData.seqActive == 20)
	{
		gfzActive = TRUE;
		InitSeqSection(&seqSecGFZ[SeqData.sec]);
		SeqData.seqno = SeqData.sec;
	}
}

UsercallFunc(Bool, inf_GetPlayerStageStartPosition, (Sint32 pnum, NJS_POINT3* pPos, Angle3* pAng), (pnum, pPos, pAng), 0x0043D8E0, rEAX, rECX, rEDI, stack4);

GM_START_POSANG startPosGFZ[] =
{
	{
		80,
		{
			0, 
			0, 
			0
		},
		{
			{0.0f, 0.0f, 0.0f},
			{0.0f, 0.0f, 0.0f},
			{0.0f, 0.0f, 0.0f}
		},
	},
};

Bool hk_GetPlayerStartPos(Sint32 pnum, NJS_POINT3* pPos, Angle3* pAng)
{
	Bool result = inf_GetPlayerStageStartPosition.Original(pnum, pPos, pAng);

	if (gmCurrentStageNum == STAGE_GREENFLOWER1 && gfzActive)
	{
		if (pAng)
			pAng->y = startPosGFZ->angy[0];
		if (pPos)
			*pPos = startPosGFZ->pos[0];
	}

	return result;
}

#pragma endregion

FunctionHook<Void, Sint32> inf_EventPlayVoice(0x00602FF0);

Void hk_EventPlayVoice(Sint32 id)
{
	if (gfzActive && evCurrent == 56)
	{
		if (id == 10)
			Serif_PlayPri(2, 2997);
		else if (id == 20)
			Serif_PlayPri(2, 2998);
		else if (id == 30)
			Serif_PlayPri(2, 2999);
	}

	inf_EventPlayVoice.Original(id);
}

FunctionHook<Void, Sint32> inf_MiniEventPlayVoice(0x00457D20);

Void hk_MiniEventPlayVoice(Sint32 id)
{
	if (gfzActive && meCurrent == 55)
	{
		if (id == 10)
		{
			Serif_PlayPri(2, 3000);
		}
	}

	inf_MiniEventPlayVoice.Original(id);
}

FunctionHook<Void>	inf_evLoadTextData(0x005FA730);

Void hk_evLoadTextData()
{
	if (evCurrent == 56)
	{
		LoadandDecompressPRS("EVENT/evmesGFZ.prs", evMsgBuffer);
	}

	inf_evLoadTextData.Original();
}


UsercallFuncVoid(inf_meLoadTextData, (Sint32 evID), (evID), 0x004574C0, rEBX);

Void hk_meLoadTextData(Sint32 evID)
{
	if (evID == 55 || evID == 56)
	{
		LoadandDecompressPRS("evmesGFZ.prs", evMsgBuffer);
	}

	inf_meLoadTextData.Original(evID);
}

FunctionHook<Void, task*>	inf_GoalRing(GoalRing);

Void hk_GoalRing(task* tp)
{
	taskwk* twp = GET_TASKWK(tp);

	for (Uint8 i = 0; i < 33; ++i)
	{
		if ((gmCurrentStageNum == stageMapLevels[i].level) &&
			(stageMapLevels[i].character == PLNO_KNUCKLES ||
				stageMapLevels[i].character == PLNO_ROUGE))
		{
			if (gmMission == 1)
			{
				twp->ang.x = 2;	
				twp->mode = 1;
				if (!playertwp[0] || playertwp[0]->wtimer < 120u)
				{
					return;
				}
			}
			else if (twp->ang.x % 3 != 1)
			{
				return;
			}
		}
	}

	inf_GoalRing.Original(tp);
}

FunctionHook<Void>	inf_CreateEmeraldManager(0x0073AA70);

Void hk_CreateEmeraldManager()
{
	if (gfzActive && gmCurrentStageNum == STAGE_GREENFLOWER1)
		return;

	inf_CreateEmeraldManager.Original();
}

Void InitKnuckles()
{
	WriteJump((void*)0x006C63DE, (void*)0x006C6431); //fix goal ring for the hunters
	
	inf_CreateEmeraldManager.Hook(hk_CreateEmeraldManager);

	inf_GoalRing.Hook(hk_GoalRing);
}

NJS_TEXANIM gfzFileSelectPvrs[] =
{
	{111, 14, 0, 0, 3, 3, 180, 49, 0, 0}
};

UsercallFunc(Int, inf_LoadEndPosition, (Int player), (player), 0x0043DD50, rEAX, rEAX);

GM_END_POSANG gfzEndData[] =
{
	{STAGE_BASICTEST, NJM_DEG_ANG(76.8365f - 180.0f), NJM_DEG_ANG(76.8365f), 0, {{1577.31f, 269.244f, 1223.86f}, {0.0f, 0.0f, 0.0f}}},
	{STAGE_BASICTEST, NJM_DEG_ANG(85.288f), NJM_DEG_ANG(265.288f), 0, {{923.417f, 150.322f, -368.427f}, {0.0f, 0.0f, 0.0f}}},
	{STAGE_BASICTEST, NJM_DEG_ANG(190.562f), NJM_DEG_ANG(190.562f), 0, {{2278.95f, 269.244f, 602.628f}, {0.0f, 0.0f, 0.0f}}},
};

Int hk_LoadEndPosition(Int player)
{
	if (gfzActive && gmCurrentStageNum == STAGE_GREENFLOWER1)
	{
		taskwk* twp = playertp[player]->twp;

		GM_END_POSANG* endData;
		if (gmMission == 1)
		{
			endData = &gfzEndData[1];
		}
		else if (gmMission == 2)
		{
			endData = &gfzEndData[2];
		}
		else
		{
			endData = &gfzEndData[0];
		}

		twp->ang.x = 0;
		twp->ang.z = 0;
		twp->ang.y = endData->ang[0];
		playermwp[player]->ang_aim.y = twp->ang.y;
		twp->pos = endData->pos[0];

		playerpwp[player]->shadow.y_bottom = twp->pos.y - 10.0f;
		playerpwp[player]->look.mode = 0;

		SetPlayerPosition(player, &twp->pos, 0);
		twp->cwp->info->push |= 0x70u;
		playerpwp[player]->attr = NULL;

		return 1;
	}

	return inf_LoadEndPosition.Original(player);
}

STG_RANK_TIME gfzA1M2Ranks[] =
{
	STAGE_GREENFLOWER1, {2, 20}, {1, 50}, {1, 30}, {1, 0}
};

STG_RANK_TIME gfzA1M3Ranks[] =
{
	STAGE_GREENFLOWER1, {2, 20}, {1, 50}, {1, 30}, {1, 0}
};

UsercallFuncVoid(inf_DecideRankScore, (winnerwk* winner), (winner), 0x0044F670, rEAX);
UsercallFuncVoid(inf_DecideRankTime, (winnerwk* winner), (winner), 0x004505D0, rEDI);


Void hk_DecideRankTime(winnerwk* winner)
{
	inf_DecideRankTime.Original(winner);

	if (gfzActive && gmCurrentStageNum == STAGE_GREENFLOWER1)
	{
		Int v5 = 60 * gmTime.minutes + gmTime.seconds;
		winner->rank = 0;
		STG_RANK_TIME* rankTime;
		if (gmMission == 1)
		{
			rankTime = gfzA1M2Ranks;
		}
		else
		{
			rankTime = gfzA1M3Ranks;
		}

		GM_MINSEC* p_d = &rankTime->d;
		for (Int i = 4; i > 0; --i)
		{
			Int v6 = 60 * p_d->Minutes + p_d->Seconds;
			++p_d;
			if (v5 > v6)
				break;
			++winner->rank;
		}

		gmCurrentRank = winner->rank;
	}
}


Void InitAdvertise(Bool isKnucklesNewTricks)
{
	InitStoryMain();

	InitStageMap();

	if (!isKnucklesNewTricks)
		InitKnuckles();

	inf_DecideRankTime.Hook(hk_DecideRankTime);

	inf_LoadEndPosition.Hook(hk_LoadEndPosition);

	inf_SeqCtrl.Hook(hk_SeqCtrl);

	inf_GetPlayerStageStartPosition.Hook(hk_GetPlayerStartPos);

	inf_EventPlayVoice.Hook(hk_EventPlayVoice);
	inf_MiniEventPlayVoice.Hook(hk_MiniEventPlayVoice);

	inf_meLoadTextData.Hook(hk_meLoadTextData);
	inf_evLoadTextData.Hook(hk_evLoadTextData);
}