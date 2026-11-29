#include "mz_lib.h"

const RFAPI_CHUNK* rfCnk;
const RFAPI_NINJA* rfNj;
const RFAPI_NJDRAW* rfNjDraw;
const RFAPI_LIGHT* rfLight;
const RFAPI_FONT* rfFont;
const RFAPI_SHADER* rfShader;
const RFAPI_SHADOW* rfShadow;


//***************SYSTEM***************//

Void mzRFInit(const RFAPI* pApi)
{
	rfCnk = pApi->api_chunk;
	rfNj = pApi->api_ninja;
	rfNjDraw = pApi->api_njdraw;
	rfLight = pApi->api_light;
	rfFont = pApi->api_font;
	rfShader = pApi->api_shader;
	rfShadow = pApi->api_shadow;

	SetCnkFunctions(rfCnk);
}

//***************NINJA***************//

Sint32 mzSetTexture(NJS_TEXLIST* pTexlist)
{
	CHECKAPIERROR(rfNj, -1);

	return rfNj->SetTexture(pTexlist);
}

Sint32 mzSetTextureNum(Uint32 n)
{
	CHECKAPIERROR(rfNj, -1);

	return rfNj->SetTextureNum(n);
}

Sint32 mzSetTextureNumG(Uint32 globalIdx)
{
	CHECKAPIERROR(rfNj, -1);

	return rfNj->SetTextureNumG(globalIdx);
}

NJS_TEXLIST* mzGetCurrentTexlist()
{
	CHECKAPIERROR(rfNj, NULL);

	return rfNj->GetCurrentTexlist();
}


//***************LOADING***************//

NJS_OBJECT* mzLoadBasicObject(const char* fname)
{
	mzPrintDebug("[mzLib] Loading SATools format Ninja Basic model file: %s", (std::string(fname) + ".sa1mdl").c_str());
	ModelInfo* mdlinfo = new ModelInfo(std::string(gModPath) + "\\asset\\" + std::string(fname) + ".sa1mdl");

	if (!mdlinfo->getmodel())
	{
		mzPrintDebug("[mzLib] Unable to load SATools format Ninja Basic model file.");
		return NULL;
	}

	return mdlinfo->getmodel();
}

NJS_CNK_OBJECT* mzLoadChunkObject(const char* fname)
{
	mzPrintDebug("[mzLib] Loading SATools format Ninja Chunk model file: %s", (std::string(fname) + ".sa2mdl").c_str());
	ModelInfo* mdlinfo = new ModelInfo(std::string(gModPath) + "\\asset\\" + std::string(fname) + ".sa2mdl");

	if (!mdlinfo->getmodel())
	{
		mzPrintDebug("[mzLib] Unable to load SATools format Ninja Chunk model file.");
		return NULL;
	}

	return mdlinfo->getmodel();
}

GJS_OBJECT* mzLoadGinjaObject(const char* fname)
{
	mzPrintDebug("[mzLib] Loading SATools format Gamecube Ninja model file: %s", (std::string(fname) + ".sa2bmdl").c_str());
	ModelInfo* mdlinfo = new ModelInfo(std::string(gModPath) + "\\asset\\" + std::string(fname) + ".sa2bmdl");

	if (!mdlinfo->getmodel())
	{
		mzPrintDebug("[mzLib] Unable to load SATools format Gamecube Ninja model file.");
		return NULL;
	}
	
	return (GJS_OBJECT*)mdlinfo->getmodel();
}

NJS_MOTION* mzLoadMotionFile(const char* fname)
{
	mzPrintDebug("[mzLib] Loading SATools format Ninja motion file: %s", (std::string(fname) + ".saanim").c_str());
	AnimationFile* mtninfo = new AnimationFile(std::string(gModPath) + "\\asset\\" + std::string(fname) + ".saanim");

	if (!mtninfo->getmotion())
	{
		mzPrintDebug("[mzLib] Unable to load SATools format Ninja motion file.");
		return NULL;
	}

	return mtninfo->getmotion();
}

SAT_LANDTABLE* mzLoadSADXLandtableFile(const char* fname)
{
	mzPrintDebug("[mzLib] Loading SATools format Sonic Adventure (Basic) landtable file: %s", (std::string(fname) + ".sa1lvl").c_str());
	LandTableInfo* ltbinfo = new LandTableInfo(std::string(gModPath) + "\\asset\\" + std::string(fname) + ".sa1lvl");

	if (!ltbinfo->getlandtable())
	{
		mzPrintDebug("[mzLib] Unable to load SATools format Sonic Adventure (Basic) landtable file.");
		return NULL;
	}
	
	return (SAT_LANDTABLE*)ltbinfo->getlandtable();
}

SAT_LANDTABLE* mzLoadSA2LandtableFile(const char* fname)
{
	mzPrintDebug("[mzLib] Loading SATools format Sonic Adventure 2 (Chunk + Basic) landtable file: %s", (std::string(fname) + ".sa2lvl").c_str());
	LandTableInfo* ltbinfo = new LandTableInfo(std::string(gModPath) + "\\asset\\" + std::string(fname) + ".sa2lvl");

	if (!ltbinfo->getlandtable())
	{
		mzPrintDebug("[mzLib] Unable to load SATools format Sonic Adventure 2 (Chunk + Basic) landtable file.");
		return NULL;
	}
	
	return (SAT_LANDTABLE*)ltbinfo->getlandtable();
}

SAT_LANDTABLE* mzLoadSA2BLandtableFile(const char* fname)
{
	mzPrintDebug("[mzLib] Loading SATools format Sonic Adventure 2 Battle (Ginja + Basic) landtable file: %s", (std::string(fname) + ".sa2blvl").c_str());
	LandTableInfo* ltbinfo = new LandTableInfo(std::string(gModPath) + "\\asset\\" + std::string(fname) + ".sa2blvl");

	if (!ltbinfo->getlandtable())
	{
		mzPrintDebug("[mzLib] Unable to load SATools format Sonic Adventure 2 Battle (Ginja + Basic) landtable model file.");
		return NULL;
	}
	
	return (SAT_LANDTABLE*)ltbinfo->getlandtable();
}