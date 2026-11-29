#include "mz_njdraw.h"


//***************POLYGON***************//

Void mzDrawPolygon(NJS_POLYGON_VTX* polygon, Int count, Bool trans)
{
	CHECKAPI(rfNjDraw);

	rfNjDraw->DrawPolygon(polygon, count, trans);
}

Void mzDrawPolygon2D(NJS_POINT2COL* p, Sint32 n, Float pri, Uint32 attr)
{
	CHECKAPI(rfNjDraw);

	rfNjDraw->DrawPolygon2D(p, n, pri, attr);
}

Void mzDrawPolygon3D(NJS_POLYGON_VTX* polygon, Int count, Bool trans)
{
	CHECKAPI(rfNjDraw);

	rfNjDraw->DrawPolygon3DEx(polygon, count, trans);
}


//***************TEXTURE***************//

Void mzDrawTexture(NJS_TEXTURE_VTX* polygon, Int count, Int tex, Bool trans)
{
	CHECKAPI(rfNjDraw);

	rfNjDraw->DrawTexture(polygon, count, tex, trans);
}

Void mzDrawTextureEx(NJS_TEXTURE_VTX* polygon, Int count, Bool trans)
{
	CHECKAPI(rfNjDraw);

	rfNjDraw->DrawTextureEx(polygon, count, trans);
}

Void mzDrawTexture3D(NJS_TEXTURE_VTX* polygon, Int count, Bool trans)
{
	CHECKAPI(rfNjDraw);

	rfNjDraw->DrawTexture3DEx(polygon, count, trans);
}


//***************TEXTURE HIGHLIGHT***************//

Void mzDrawTextureH(NJS_TEXTUREH_VTX* polygon, Int count, Int tex, Bool trans)
{
	CHECKAPI(rfNjDraw);

	rfNjDraw->DrawTextureH(polygon, count, tex, trans);
}

Void mzDrawTextureHEx(NJS_TEXTUREH_VTX* polygon, Int count, Bool trans)
{
	CHECKAPI(rfNjDraw);

	rfNjDraw->DrawTextureHEx(polygon, count, trans);
}

Void mzDrawTexture3DH(NJS_TEXTUREH_VTX* polygon, Int count, Bool trans)
{
	CHECKAPI(rfNjDraw);

	rfNjDraw->DrawTexture3DHEx(polygon, count, trans);
}


//***************LINE***************//

Void mzDrawLineStrip2D(NJS_POINT2* vtx, Float ooz, Sint32 Count, Float r, Uint32 Color)
{
	CHECKAPI(rfNjDraw);

	rfNjDraw->DrawLineStrip(vtx, ooz, Count, r, Color);
}

Void mzDrawLineList2D(NJS_POINT2* vtx, Float ooz, Sint32 Count, Float r, Uint32 Color)
{
	CHECKAPI(rfNjDraw);

	rfNjDraw->DrawLineList(vtx, ooz, Count, r, Color);
}


Void mzDrawLineStrip3D(NJS_POINT3* vtx, Sint32 Count, Float r, Uint32 Color)
{
	CHECKAPI(rfNjDraw);

	rfNjDraw->DrawLineStrip3D(vtx, Count, r, Color);
}

Void mzDrawLineList3D(NJS_POINT3* vtx, Sint32 Count, Float r, Uint32 Color)
{
	CHECKAPI(rfNjDraw);

	rfNjDraw->DrawLineList3D(vtx, Count, r, Color);
}


//***************SPRITE***************//

Void mzDrawSprite2D(NJS_SPRITE* sp, Int n, Float pri, Uint32 attr)
{
	CHECKAPI(rfNjDraw);

	rfNjDraw->DrawSprite2D(sp, n, pri, attr);
}

Void mzDrawSprite3D(NJS_SPRITE* sp, Int n, Uint32 attr)
{
	CHECKAPI(rfNjDraw);

	rfNjDraw->DrawSprite3D(sp, n, attr);
}
