#include "modloader.h"
#include "ninja.h"
#include "mz_lib.h"
#include "gfz_savedata.h"

GFZ_SAVEDATA modSaveData;

Void TestWriteFile()
{
	mzPrintDebug("writing file");

	FILE* fptr;

	char filename[MAX_PATH];

	sprintf_s(filename, "./resource/gd_PC/SAVEDATA/SONIC2B__GFZ");

	fopen_s(&fptr, filename, "w");

	fwrite(&modSaveData, sizeof(GFZ_SAVEDATA), 1, fptr);

	fclose(fptr);
}

UsercallFunc(Int, inf_ReadSaveFile, (const char* path, Void* buffer, size_t size), (path, buffer, size), 0x00426860, rEAX, rECX, rEDX, stack4);

Void ReadGfzSaveFile()
{
	//mzPrintDebug(__FUNCTION__);
	char filename[MAX_PATH];

	sprintf_s(filename, "./resource/gd_PC/SAVEDATA/SONIC2B__GFZ");

	FILE* fptr;
	fopen_s(&fptr, filename, "rb");

	if (fptr)
	{
		fread(&modSaveData, sizeof(GFZ_SAVEDATA), 1, fptr);

		fclose(fptr);
	}
}

Int hk_ReadSaveFile(const char* path, Void* buffer, size_t size)
{
	Int result = inf_ReadSaveFile.Original(path, buffer, size);
	
	ReadGfzSaveFile();
	
	return result;
}

UsercallFunc(Int, inf_WriteSaveFile, (const char* path, Void* buffer, size_t size), (path, buffer, size), 0x00426760, rEAX, rECX, rEDX, stack4);

Void WriteGfzSaveFile()
{
	//mzPrintDebug(__FUNCTION__);
	char filename[MAX_PATH];

	sprintf_s(filename, "./resource/gd_PC/SAVEDATA/SONIC2B__GFZ");

	FILE* fptr;
	fopen_s(&fptr, filename, "wb");

	if (fptr)
	{
		fwrite(&modSaveData, sizeof(GFZ_SAVEDATA), 1, fptr);

		fclose(fptr);
	}
}

Int hk_WriteSaveFile(const char* path, Void* buffer, size_t size)
{
	Int result = inf_WriteSaveFile.Original(path, buffer, size);

	WriteGfzSaveFile();

	return result;
}

extern Bool gfzActive;

UsercallFunc(Int, inf_SaveStageData, (Int a1), (a1), 0x00445450, rEAX, rECX);

Int hk_SaveStageData(Int a1)
{
	if (gfzActive && gmCurrentStageNum == STAGE_GREENFLOWER1)
	{
		if (gmCurrentRank + 1 > modSaveData.missionCompleted[gmMission])
			modSaveData.missionCompleted[gmMission] = gmCurrentRank + 1;
		saveData.lastStage = 31;
		saveData.lastPlayer = gmPlayer1;

		return 1;
	}
	else
	{
		return inf_SaveStageData.Original(a1);
	}
}

Void InitSaveFile()
{
	inf_ReadSaveFile.Hook(hk_ReadSaveFile);
	inf_WriteSaveFile.Hook(hk_WriteSaveFile);
	inf_SaveStageData.Hook(hk_SaveStageData);
}