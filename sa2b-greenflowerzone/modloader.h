/*********************************************************************************************************\
*								modloader.h
*							Mars, October 2025
*	This is meant to make setting up code mods easier for me and probably anyone else if they wanna use it.
* You can define a target flag here or in the preprocessor definitions.
/*********************************************************************************************************/
#ifndef H_MARS_MODLOADER
#define H_MARS_MODLOADER

#ifdef TARGET_SA2B
#include "SA2ModLoader.h"
#elif TARGET_SADX
#include "SADXModLoader.h"
#else
#error "Target game not defined. (TARGET_SA2B or TARGET_SADX)"
#endif

//************************************ MOD UTILS ***********************************//
#include "GameObject.h"
#include "LandtableInfo.h"
#include "Trampoline.h"
#include "ModelInfo.h"
#include "AnimationFile.h"
#include "PAKFile.h"

#include "FunctionHook.h"
#include "UsercallFunctionHandler.h"

//******************************** MOD LOADER COMMON *******************************//
#include "IniFile.hpp"
#include "TextConv.hpp"
#include "Utils.hpp"


//************************************ MOD INFO ************************************//

#define STAGE_GREENFLOWER1						31
#define MOD_NAME								"Greenflower Zone"
#define MINIMUM_VERSION							16

#define EXPORT_DLL								EXTERN_C __declspec(dllexport)

/*
The init function for your mod.
args: (const char* path, const HelperFunctions& helperFunctions, unsigned int modIndex)
	@param path: The path to your mod.
	@param helperFunctions: A series of functions the mod loader provides.
	@param modIndex: The index of your mod.
*/
#define MOD_INIT								EXPORT_DLL Void Init

#define MOD_ONFRAME								EXPORT_DLL Void OnFrame
#define MOD_ONINPUT								EXPORT_DLL Void OnInput
#define MOD_ONCONTROL							EXPORT_DLL Void OnControl
#define MOD_ONEXIT								EXPORT_DLL Void OnExit

#define MOD_ONRENDERDEVICELOST					EXPORT_DLL Void OnRenderDeviceLost
#define MOD_ONRENDERDEVICERESET					EXPORT_DLL Void OnRenderDeviceReset
#define MOD_ONRENDERSCENEEND					EXPORT_DLL Void OnRenderSceneEnd
#define MOD_ONRENDERSCENESTART					EXPORT_DLL Void OnRenderSceneStart

#ifdef TARGET_SA2B
// Export your mod's info so the mod loader can detect it.
#define EXPORT_MODINFO							EXPORT_DLL ModInfo SA2ModInfo = { ModLoaderVer }
#elif TARGET_SADX
// Export your mod's info so the mod loader can detect it.
#define EXPORT_MODINFO							EXPORT_DLL ModInfo SADXModInfo = { ModLoaderVer }
#endif

#define EXPORT_POINTERLIST(pntlist)				EXPORT_DLL PointerList Pointers = { arrayptrandlengthT(pntlist, int) };


//************************************* HELPERS ************************************//

extern HelperFunctions gHelperFunctions;
extern const char* gModPath;
extern Int gModIndex;

#define INITGLOBALHELPERS						HelperFunctions gHelperFunctions
#define INITGLOBALPATH							const char* gModPath
#define INITGLOBALMODINDEX						Int gModIndex

#define GLOBALHELPERS							gHelperFunctions
#define GLOBALPATH								gModPath
#define GLOBALMODINDEX							gModIndex

#define SETGLOBALHELPERS(pHF)					GLOBALHELPERS = pHF
#define SETGLOBALPATH(pMP)						GLOBALPATH = pMP
#define SETGLOBALMODINDEX(pMI)					GLOBALMODINDEX = pMI


//*********************************** OTHER MODS ***********************************//

/*
Find a mod by its ID and set it to a variable.
	@param refName:		The name of your variable.
	@param id:			The mod's ID.
*/
#define GETMODBYID(refName, id)					auto refName = GLOBALHELPERS.Mods->find(id)

/*
Find a mod by its name and set it to a variable.
	@param refName:		The name of your variable.
	@param modName:		The mod's name.
*/
#define GETMODBYNAME(refName, modName)			auto refName = GLOBALHELPERS.Mods->find_by_name(modName)

/*
Find a mod by its folder name and set it to a variable.
	@param refName:		The name of your variable.
	@param folderName:	The mod's folder name.
*/
#define GETMODBYFOLDER(refName, folderName)		auto refName = GLOBALHELPERS.Mods->find_by_folder(folderName)

/*
Find a mod by its DLL and set it to a variable.
	@param refName:		The name of your variable.
	@param dll:			The mod's DLL name.
*/
#define GETMODBYDLL(refName, dll)				auto refName = GLOBALHELPERS.Mods->find_by_dll(GetModuleHandle(L##dll))


//************************************* CONFIG *************************************//

/*
Create a config variable/ini file.
	@param conf/ini:	The name of the config variable.
	@param pth:			Your mod's path.
*/
#define	STARTCONFIG(conf, pth)					IniFile* conf = new IniFile(std::string(pth) + "\\config.ini")
#define	STARTINI(ini, pth)						IniFile* ini = new IniFile(std::string(pth))


/*
Get an integer from the configuration data.
	@param ini:			The name of the config variable.
	@param group:		The entry's group.
	@param field:		The entry's name.
	@param def:			The entry's default value.
*/
#define	GETINT(ini, group, field, def)			ini->getInt(group, field, def)

/*
Get a boolean from the configuration data.
	@param ini:			The name of the config variable.
	@param group:		The entry's group.
	@param field:		The entry's name.
	@param def:			The entry's default value.
*/
#define	GETBOOL(ini, group, field, def)		ini->getBool(group, field, def)

/*
Get a string from the configuration data.
	@param ini:			The name of the config variable.
	@param group:		The entry's group.
	@param field:		The entry's name.
	@param def:			The entry's default value.
*/
#define	GETSTRING(ini, group, field, def)		ini->getString(group, field, def)

/*
Get a float from the configuration data.
	@param ini:			The name of the config variable.
	@param group:		The entry's group.
	@param field:		The entry's name.
	@param def:			The entry's default value.
*/
#define	GETFLOAT(ini, group, field, def)		ini->getFloat(group, field, def)


/*
Delete a config variable/ini file.
	@param conf/ini:	The name of the config variable.
*/
#define	ENDCONFIG(conf)							delete conf
#define	ENDINI(ini)								delete ini

//*********************************** RENDER FIX ***********************************//

// (const RFAPI* pApi, const char* puPath, const HelperFunctions& pHelpFuncs, size_t ixMod)
#define RF_INIT									EXPORT_DLL Sint32 RFAPI_Init
#define RF_EARLYINIT							EXPORT_DLL Sint32 RFAPI_Early
#define RF_LATEINIT								EXPORT_DLL Sint32 RFAPI_Late

#define RF_OLDINIT								EXPORT_DLL Void RF_Init
#define RF_OLDEARLYINIT							EXPORT_DLL Void RF_EarlyInit

#endif // !H_MARS_MODLOADER