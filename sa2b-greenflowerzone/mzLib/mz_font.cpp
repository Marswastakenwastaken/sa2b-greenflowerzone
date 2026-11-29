#include "mz_font.h"

#include "rfapi_font.h"

RFS_FONT* mzLoadFont(const char* filepath, Sint32 type)
{
	CHECKAPIERROR(rfFont, NULL);

	return rfFont->LoadFontFile(filepath, (RFE_FONT_FTYPE)type);
}

Void mzSetFont(Sint32 language, Sint32 type, RFS_FONT* font)
{
	CHECKAPI(rfFont);

	rfFont->SetFont((RFE_FONT_LANG)language, (RFE_FONT_TYPE)type, font);
}

RFS_FONT* mzGetFont(Sint32 language, Sint32 type)
{
	CHECKAPIERROR(rfFont, NULL);

	return rfFont->GetFont((RFE_FONT_LANG)language, (RFE_FONT_TYPE)type);
}

Void mzSetALFont(Sint32 type, RFS_FONT* font)
{
	CHECKAPI(rfFont);

	rfFont->SetChaoFont((RFE_FONT_TYPE)type, font);
}

RFS_FONT* mzGetALFont(Sint32 type)
{
	CHECKAPIERROR(rfFont, NULL);

	return rfFont->GetChaoFont((RFE_FONT_TYPE)type);
}

Void mzSetWidthList(RFS_FONT* font, Uint8* widthList)
{
	CHECKAPI(rfFont);

	return rfFont->SetWidthList(font, widthList);
}