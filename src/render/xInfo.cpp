//==================================================================================
// 
// Xファイル情報クラスのソースファイル [xInfo.cpp]
// Author : TENMA SAITO
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "render/xInfo.h"
#include "core/serviceLocator.h"
#include "render/renderer.h"
#include "render/texture.h"
#include "math/vec3math.h"

//**********************************************************************************
// *** XFILE関連情報クラス ***
//**********************************************************************************
//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CXInfo::Init(std::string_view path)
{
	CRenderer *pRenderer = CServiceLocator::GetRenderer();			// レンダラーへのポインタ
	CTexture *pTexture = CServiceLocator::GetTexture();			// テクスチャへのポインタ
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();		// デバイスへのポインタ
	D3DXMATERIAL *pMat = nullptr;	// マテリアルへのポインタ
	HRESULT hr = S_OK;				// モデル読み込み結果
	int nNumVtx = 0;				// 頂点数
	DWORD dwSizeFVF = 0;			// 頂点フォーマットのサイズ
	BYTE *pVtxBuff = nullptr;		// 頂点バッファへのポインタ

	// Xファイルの読み込み
	hr = D3DXLoadMeshFromX(path.data(),			// 読み込むXファイル名
		D3DXMESH_SYSTEMMEM,
		pDevice,		// デバイスポインタ
		NULL,
		&m_pBuffMat,	// マテリアルへのポインタ
		NULL,
		&m_dwNumMat,	// マテリアルの数
		&m_pMesh);		// メッシュへのポインタ
	if (FAILED(hr))
	{ // 読み込み失敗
		return E_FAIL;
	}

	// マテリアル数分だけ、インデックス用バッファとマテリアル用バッファを確保
	m_vIdx.reserve(m_dwNumMat);
	m_vMat.reserve(m_dwNumMat);

	// マテリアルデータへのポインタを取得
	pMat = static_cast<D3DXMATERIAL*>(m_pBuffMat->GetBufferPointer());

	for (int nCntMat = 0; nCntMat < static_cast<int>(m_dwNumMat); nCntMat++)
	{ // マテリアル数分だけテクスチャチェック
		// テクスチャの読み込み
		m_vIdx.emplace_back(pTexture->Register(pMat[nCntMat].pTextureFilename));

		// マテリアルを保存
		m_vMat.push_back(pMat[nCntMat].MatD3D);
	}

	// 頂点数を取得
	nNumVtx = m_pMesh->GetNumVertices();

	// 頂点フォーマットのサイズを取得
	dwSizeFVF = D3DXGetFVFVertexSize(m_pMesh->GetFVF());

	// 頂点バッファをロック
	m_pMesh->LockVertexBuffer(D3DLOCK_READONLY, (void **)&pVtxBuff);

	// 頂点の最大、最小値を取得
	for (int nCntVtx = 0; nCntVtx < nNumVtx; nCntVtx++)
	{
		Vector3 vtx = *(Vector3 *)pVtxBuff;	// 頂点座標の代入

		// 最小値を取得
		m_vtxMin.x = (m_vtxMin.x > vtx.x) ? vtx.x : m_vtxMin.x;
		m_vtxMin.y = (m_vtxMin.y > vtx.y) ? vtx.y : m_vtxMin.y;
		m_vtxMin.z = (m_vtxMin.z > vtx.z) ? vtx.z : m_vtxMin.z;

		// 最大値を取得
		m_vtxMax.x = (m_vtxMax.x < vtx.x) ? vtx.x : m_vtxMax.x;
		m_vtxMax.y = (m_vtxMax.y < vtx.y) ? vtx.y : m_vtxMax.y;
		m_vtxMax.z = (m_vtxMax.z < vtx.z) ? vtx.z : m_vtxMax.z;

		pVtxBuff += dwSizeFVF;		// 頂点フォーマットのサイズ分ポインタを進める
	}

	// 頂点バッファをアンロック
	m_pMesh->UnlockVertexBuffer();

	// ファイル名保存
	m_sFilePath = path;

	// 読み込み結果を返す
	return S_OK;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CXInfo::Uninit(void)
{
	// メッシュを解放
	SafeRelease(m_pMesh);

	// マテリアルを解放
	SafeRelease(m_pBuffMat);

	// インデックスをクリア
	m_vIdx.clear();
}

//==================================================================================
// --- レイとの衝突判定処理 ---
//==================================================================================
bool CXInfo::IsHitByRay(const Vector3 &start,
	const Vector3 &vec, 
	const float fLength,
	const Matrix *pMtxInv)
{
	Vector3 posLocal;			// ローカル座標系へ変換した始点
	Vector3 posLocalRay;		// ローカル座標系へ変換したレイベクトル
	BOOL bResult = FALSE;		// 衝突判定結果
	FLOAT fLengthToStart;		// 衝突座標との距離

	// 逆変換マトリックスで座標をローカル座標へ変換
	D3DXVec3TransformCoord(&posLocal, &start, pMtxInv);
	D3DXVec3TransformNormal(&posLocalRay, &vec, pMtxInv);
	posLocalRay = Vec3::Normalize(posLocalRay);

	// 変換したレイベクトルとオブジェクトの衝突判定
	if (FAILED(D3DXIntersect(m_pMesh,
		&posLocal,
		&posLocalRay,
		&bResult,
		nullptr,
		nullptr,
		nullptr,
		&fLengthToStart,
		nullptr,
		nullptr)))
	{ // 判定失敗
		return false;
	}
	else
	{ // boolへ変換
		return (bResult != FALSE && fLengthToStart < fLength);
	}
}