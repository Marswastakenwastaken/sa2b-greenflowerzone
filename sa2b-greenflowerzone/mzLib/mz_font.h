#ifndef H_MZ_FONT
#define H_MZ_FONT

//***************INCLUDE***************//

#include "mz_lib.h"
#include "mz_font.h"

//***************FUNCTIONS***************//

RFS_FONT* mzLoadFont(const char* filepath, Sint32 type);

Void mzSetWidthList(RFS_FONT* font, Uint8* widthList);

Void mzSetFont(Sint32 language, Sint32 type, RFS_FONT* font);
RFS_FONT* mzGetFont(Sint32 language, Sint32 type);

Void mzSetALFont(Sint32 type, RFS_FONT* font);
RFS_FONT* mzGetALFont(Sint32 type);

#endif // !H_MZ_FONT
