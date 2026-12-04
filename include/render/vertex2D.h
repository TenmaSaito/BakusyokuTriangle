//==================================================================================
//
// 2D頂点(矩形ポリゴン)設定の補助関数ヘッダーファイル [vertex2D.h]
// Author : TENMA SAITO
//
//==================================================================================
#ifndef _VERTEX2D_H_		// インクルードガード
#define _VERTEX2D_H_

//**********************************************************************************
// *** 2D頂点(矩形ポリゴン)設定の補助関数名前空間 ***
// 頂点バッファをロックした後の VERTEX_2D[DEFAULT_VERTEX_NUM] に対して使う
//**********************************************************************************
namespace Vertex2D
{
	//******************************************************************************
	// *** 中心・対角線の角度と長さ・回転量から、4頂点の座標を設定 ***
	//******************************************************************************
	inline void SetPosition(VERTEX_2D *pVtx,
		const Vector3 &center,
		const float fAngle,
		const float fLength,
		const float fRot = 0.0f)
	{
		pVtx[0].pos = Vector3(center.x + sinf(PI + fAngle + fRot) * fLength, center.y + cosf(PI + fAngle + fRot) * fLength, 0.0f);
		pVtx[1].pos = Vector3(center.x + sinf(PI - fAngle + fRot) * fLength, center.y + cosf(PI - fAngle + fRot) * fLength, 0.0f);
		pVtx[2].pos = Vector3(center.x + sinf(-fAngle + fRot) * fLength, center.y + cosf(-fAngle + fRot) * fLength, 0.0f);
		pVtx[3].pos = Vector3(center.x + sinf(fAngle + fRot) * fLength, center.y + cosf(fAngle + fRot) * fLength, 0.0f);
	}

	//******************************************************************************
	// *** 4頂点の色を設定 ***
	//******************************************************************************
	inline void SetColor(VERTEX_2D *pVtx, const D3DCOLOR col)
	{
		for (int nCntVtx = 0; nCntVtx < DEFAULT_VERTEX_NUM; nCntVtx++)
		{
			pVtx[nCntVtx].col = col;
		}
	}

	//******************************************************************************
	// *** 4頂点のテクスチャ座標を、左上と右下の UV から設定 ***
	//******************************************************************************
	inline void SetUV(VERTEX_2D *pVtx, const Vector2 &uvMin, const Vector2 &uvMax)
	{
		pVtx[0].tex = Vector2(uvMin.x, uvMin.y);
		pVtx[1].tex = Vector2(uvMax.x, uvMin.y);
		pVtx[2].tex = Vector2(uvMin.x, uvMax.y);
		pVtx[3].tex = Vector2(uvMax.x, uvMax.y);
	}

	//******************************************************************************
	// *** 4頂点の座標変換用係数(rhw)を設定 ***
	//******************************************************************************
	inline void SetRhw(VERTEX_2D *pVtx)
	{
		for (int nCntVtx = 0; nCntVtx < DEFAULT_VERTEX_NUM; nCntVtx++)
		{
			pVtx[nCntVtx].rhw = 1.0f;
		}
	}
}
#endif
