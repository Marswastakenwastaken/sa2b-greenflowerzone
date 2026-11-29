#ifndef H_GFZ_SAVEDATA
#define H_GFZ_SAVEDATA

typedef struct 
{
	Bool act1Emblem[5];
	Bool campaignCompleted;
	Sint32 missionCompleted[5];
	Sint32 lastStage;
} GFZ_SAVEDATA;

extern GFZ_SAVEDATA modSaveData;

Void InitSaveFile();

#endif // !H_GFZ_SAVEDATA
