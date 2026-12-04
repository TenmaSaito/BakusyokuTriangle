//==================================================================================
//
// 3D頂点(矩形ポリゴン)設定の補助関数ヘッダーファイル [vertex3D.h]
// Author : TENMA SAITO
//
//==================================================================================
#ifndef _VERTEX3D_H_		// インクルードガード
#define _VERTEX3D_H_

//**********************************************************************************
// *** 3D頂点(矩形ポリゴン)設定の補助関数名前空間 ***
// 頂点バッファをロックした後の VERTEX_3D[DEFAULT_VERTEX_NUM] に対して使う
// 頂点の並びは 左上→右上→左下→右下 (TRIANGLESTRIP)
//**********************************************************************************
namespace Vertex3D
{
	//******************************************************************************
	// *** XY平面上に、原点中心でサイズ指定の矩形を設定 ***
	//******************************************************************************
	inline void SetRectXY(VERTEX_3D *pVtx, const Vector2 &size)
	{
		pVtx[0].pos = Vector3(-size.x * 0.5f, size.y * 0.5f, 0.0f);
		pVtx[1].pos = Vector3(size.x * 0.5f, size.y * 0.5f, 0.0f);
		pVtx[2].pos = Vector3(-size.x * 0.5f, -size.y * 0.5f, 0.0f);
		pVtx[3].pos = Vector3(size.x * 0.5f, -size.y * 0.5f, 0.0f);
	}

	//******************************************************************************
	// *** XZ平面上に、原点中心でサイズ指定の矩形を設定 ***
	//******************************************************************************
	inline void SetRectXZ(VERTEX_3D *pVtx, const Vector2 &size)
	{
		pVtx[0].pos = Vector3(-size.x * 0.5f, 0.0f, size.y * 0.5f);
		pVtx[1].pos = Vector3(size.x * 0.5f, 0.0f, size.y * 0.5f);
		pVtx[2].pos = Vector3(-size.x * 0.5f, 0.0f, -size.y * 0.5f);
		pVtx[3].pos = Vector3(size.x * 0.5f, 0.0f, -size.y * 0.5f);
	}

	//******************************************************************************
	// *** XY平面上に、対角線の角度と長さ・Z回転量から矩形を設定 ***
	//******************************************************************************
	inline void SetRotatedRectXY(VERTEX_3D *pVtx,
		const float fAngle,
		const float fLength,
		const float fRot)
	{
		pVtx[0].pos = Vector3(sinf(-fAngle + fRot) * fLength, cosf(-fAngle + fRot) * fLength, 0.0f);
		pVtx[1].pos = Vector3(sinf(fAngle + fRot) * fLength, cosf(fAngle + fRot) * fLength, 0.0f);
		pVtx[2].pos = Vector3(sinf(PI + fAngle + fRot) * fLength, cosf(PI + fAngle + fRot) * fLength, 0.0f);
		pVtx[3].pos = Vector3(sinf(PI - fAngle + fRot) * fLength, cosf(PI - fAngle + fRot) * fLength, 0.0f);
	}

	//******************************************************************************
	// *** 4頂点の法線を設定 ***
	//******************************************************************************
	inline void SetNormal(VERTEX_3D *pVtx, const Vector3 &nor)
	{
		for (int nCntVtx = 0; nCntVtx < DEFAULT_VERTEX_NUM; nCntVtx++)
		{
			pVtx[nCntVtx].nor = nor;
		}
	}

	//******************************************************************************
	// *** 4頂点の色を設定 ***
	//******************************************************************************
	inline void SetColor(VERTEX_3D *pVtx, const D3DCOLOR col)
	{
		for (int nCntVtx = 0; nCntVtx < DEFAULT_VERTEX_NUM; nCntVtx++)
		{
			pVtx[nCntVtx].col = col;
		}
	}

	//******************************************************************************
	// *** 4頂点のテクスチャ座標を、左上と右下の UV から設定 ***
	//******************************************************************************
	inline void SetUV(VERTEX_3D *pVtx, const Vector2 &uvMin, const Vector2 &uvMax)
	{
		pVtx[0].tex = Vector2(uvMin.x, uvMin.y);
		pVtx[1].tex = Vector2(uvMax.x, uvMin.y);
		pVtx[2].tex = Vector2(uvMin.x, uvMax.y);
		pVtx[3].tex = Vector2(uvMax.x, uvMax.y);
	}
}
#endif
