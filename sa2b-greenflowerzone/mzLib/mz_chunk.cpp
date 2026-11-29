#include "mz_chunk.h"

#include "njdef.h"
#include "mz_error.nja"

CnkDrawFunc CnkDrawList[CNKDRAW_NUM];

Void SetCnkFunctions(const RFAPI_CHUNK* pChunk)
{
	CnkDrawList[CNK_NORMAL] = pChunk->CnkNormalDrawModel;
	CnkDrawList[CNK_EASY] = pChunk->CnkEasyDrawModel;
	CnkDrawList[CNK_SIMPLE] = pChunk->CnkSimpleDrawModel;
	CnkDrawList[CNK_EASYMULTI] = pChunk->CnkEasyMultiDrawModel;
	CnkDrawList[CNK_SIMPLEMULTI] = pChunk->CnkSimpleMultiDrawModel;
	CnkDrawList[CNK_DIRECT] = pChunk->CnkDirectDrawModel;
	CnkDrawList[CNK_CHEAP] = pChunk->CnkModDrawModel;
}

//***************CHUNK DRAW***************//

Sint32 mzDrawModel(NJS_CNK_MODEL* model, Sint8 funcType)
{
	CHECKAPIERROR(rfCnk, CNK_FAILURE);

	if (!model)
	{
		rfCnk->CnkDirectDrawModel(model_error_error);
		return CNK_FAILURE;
	}

	CnkDrawList[funcType](model);

	return CNK_SUCCESS;
}

Sint32 mzDrawObject(NJS_CNK_OBJECT* object, Sint8 funcType)
{
	CHECKAPIERROR(rfCnk, CNK_FAILURE);

	if (!object)
	{
		rfCnk->CnkTransformObject(object_error_error, rfCnk->CnkDirectDrawModel);
		return CNK_FAILURE;
	}

	rfCnk->CnkTransformObject(object, CnkDrawList[funcType]);

	return CNK_SUCCESS;
}

Sint32 mzDrawMotion(NJS_CNK_OBJECT* object, NJS_MOTION* motion, Float frame, Sint8 funcType)
{
	CHECKAPIERROR(rfCnk, CNK_FAILURE);

	if (!object)
	{
		rfCnk->CnkTransformMotion(object_error_error, NULL, NULL, rfCnk->CnkDirectDrawModel);
		return CNK_FAILURE;
	}

	rfCnk->CnkTransformMotion(object, motion, frame, CnkDrawList[funcType]);

	return CNK_SUCCESS;
};

Sint32 mzDrawMotionLink(NJS_CNK_OBJECT* object, NJS_MOTION_LINK* motion_link, Float rate, Sint8 funcType)
{
	CHECKAPIERROR(rfCnk, CNK_FAILURE);

	if (!object)
	{
		rfCnk->CnkTransformMotionLink(object_error_error, NULL, NULL, rfCnk->CnkDirectDrawModel);
		return CNK_FAILURE;
	}

	rfCnk->CnkTransformMotionLink(object, motion_link, rate, CnkDrawList[funcType]);

	return CNK_SUCCESS;
};

Sint32 mzDrawShapeMotion(NJS_CNK_OBJECT* object, NJS_MOTION* motion, NJS_MOTION* shape, Float frame, Float sframe, Sint8 funcType)
{
	CHECKAPIERROR(rfCnk, CNK_FAILURE);

	if (!object)
	{
		rfCnk->CnkTransformShapeMotion(object_error_error, NULL, NULL, NULL, NULL, rfCnk->CnkDirectDrawModel);
		return CNK_FAILURE;
	}

	rfCnk->CnkTransformShapeMotion(object, motion, shape, frame, sframe, CnkDrawList[funcType]);

	return CNK_SUCCESS;
};

Sint32 mzDrawShapeMotionLink(NJS_CNK_OBJECT* object, NJS_MOTION_LINK* motion_link, NJS_MOTION_LINK* shape_link, Float rate, Sint8 funcType)
{
	CHECKAPIERROR(rfCnk, CNK_FAILURE);

	if (!object)
	{
		rfCnk->CnkTransformShapeMotionLink(object_error_error, NULL, NULL, NULL, rfCnk->CnkDirectDrawModel);
		return CNK_FAILURE;
	}

	rfCnk->CnkTransformShapeMotionLink(object, motion_link, shape_link, rate, CnkDrawList[funcType]);

	return CNK_SUCCESS;
};


//***************CHUNK CALLBACK***************//

Void mzSetModelCallback(Void(*callback)(NJS_CNK_MODEL* model))
{
	CHECKAPI(rfCnk);

	rfCnk->CnkSetModelCallback(callback);
};

Void mzSetObjectCallback(Void(*callback)(NJS_CNK_OBJECT* object))
{
	CHECKAPI(rfCnk);

	rfCnk->CnkSetObjectCallback(callback);
};

Void mzSetMotionCallback(Void(*callback)(NJS_CNK_OBJECT* object))
{
	CHECKAPI(rfCnk);

	rfCnk->CnkSetMotionCallback(callback);
};

Void mzSetTextureCallback(Sint16(*callback)(Sint16 n))
{
	CHECKAPI(rfCnk);

	rfCnk->CnkSetTextureCallback(callback);
};

Void mzSetMaterialCallback(Uint32(*callback)(NJS_BGRA dst[RJ_NB_CMC], const NJS_BGRA src[RJ_NB_CMC], Uint32 flag))
{
	CHECKAPI(rfCnk);

	rfCnk->CnkSetMaterialCallback(callback);
};


//***************CHUNK MODIFY***************//

Void mzSetUVScroll(Float u, Float v)
{
	CHECKAPI(rfCnk);

	rfCnk->CnkSetUvScroll(u, v);
}

Void mzSetEnvUVScroll(Float u, Float v)
{
	CHECKAPI(rfCnk);

	rfCnk->CnkSetEnvUvScroll(u, v);
}


//***************CHUNK CONTROL***************//

Void mzSetControl(Uint32 off, Uint32 on)
{
	CHECKAPI(rfCnk);

	rfCnk->CnkSetControl(off, on);
}

Uint32 mzGetControl()
{
	CHECKAPIERROR(rfCnk, 1);

	return rfCnk->CnkGetControl();
}

//***************EXPERIMENTAL***************//

/*
EXPERIMENTAL CUSTOM RENDERING FEATURE
Draw a Chunk object with UV animation.
- object:		Chunk object
- uvAnim:		UV animation data
- frame:		UV animation frame
- funcType:		Chunk draw type
*/
Sint32 mzDrawUVAnimation(NJS_CNK_OBJECT* object, MZ_UVANI* uvAnim, Uint32 frame, Sint8 funcType)
{
	mzSetUVScroll(uvAnim->uvaData[frame].u, uvAnim->uvaData[frame].v);

	mzDrawObject(object, funcType);

	mzSetUVScroll(0.0f, 0.0f);

	return 0;
}

/*
Void mzShear(NJS_MATRIX* m, Float shx, Float shy, Float shz)
{
	if (!m) m = _nj_curr_matrix_;

	m->m[0][0] *= 1.0f;
	m->m[0][1] *= 0.0f;
	m->m[0][2] *= 0.0f;
	m->m[0][3] *= 0.0f;

	m->m[1][0] *= 0.0f;
	m->m[1][1] *= 1.0f;
	m->m[1][2] *= 0.0f;
	m->m[1][3] *= 0.0f;

	m->m[2][0] *= 0.0f;
	m->m[2][1] *= 0.0f;
	m->m[2][2] *= 1.0f;
	m->m[2][3] *= 0.0f;
}
*/