//==================================================================================
// 
// オブジェクト3Dクラスのソースファイル [object3D.cpp]
// Author : TENMA SAITO
// Date   : 2026/6/1
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/3d/object3D.h"
#include "core/manager.h"
#include "core/serviceLocator.h"
#include "render/renderer.h"
#include "render/vertex3D.h"
#include "render/texture.h"
#include "math/matrix.h"

//==================================================================================
// --- 生成処理 ---
//==================================================================================
CObject3D *CObject3D::Create(const Vector3 &pos,
	const Vector3 &rot, 
	const Vector2 &size,
	const bool bXYPlane)
{
	CObject3D *pObject3D = new CObject3D;		// 生成したオブジェクトへのポインタ
	if (pObject3D != nullptr)
	{ // 初期化処理
		pObject3D->Init(pos, rot, size, bXYPlane);
	}

	return pObject3D;
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CObject3D::CObject3D(const int nPriority) : CObject(nPriority)
{ // タイプを指定
	SetType(TYPE::OBJ_3D);
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CObject3D::~CObject3D()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CObject3D::Init(const Vector3 &pos, 
	const Vector3 &rot,
	const Vector2 &size,
	const bool bXYPlane)
{
	CRenderer *pRenderer = CServiceLocator::GetRenderer();			// レンダラーへのポインタ
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();			// デバイスへのポインタ
	HRESULT hr;						// 頂点バッファ生成の判定
	VERTEX_3D *pVtx = nullptr;		// 頂点情報へのポインタ

	// 頂点バッファ作成
	hr = pDevice->CreateVertexBuffer(sizeof(VERTEX_3D) * DEFAULT_VERTEX_NUM,
		D3DUSAGE_WRITEONLY,
		FVF_VERTEX_3D,
		D3DPOOL_MANAGED,
		&m_pVtxBuff,
		NULL);

	if (FAILED(hr))
	{ // 頂点バッファの生成に失敗した場合、エラーを返す
		return hr;
	}

	// 引数の保存
	m_pos = pos;
	m_rot = rot;
	m_size = size;
	m_bXYPlane = bXYPlane;

	// 頂点バッファをロック
	m_pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

	if (bXYPlane == false)
	{ // XZ平面の場合
		Vertex3D::SetRectXZ(pVtx, m_size);
		Vertex3D::SetNormal(pVtx, Vector3(0.0f, -1.0f, 0.0f));
	}
	else
	{ // XY平面の場合
		Vertex3D::SetRectXY(pVtx, m_size);
		Vertex3D::SetNormal(pVtx, Vector3(0.0f, 0.0f, -1.0f));
	}

	// 頂点カラー・テクスチャ座標設定
	Vertex3D::SetColor(pVtx, Color(COLOR_ONE));
	Vertex3D::SetUV(pVtx, VECTOR2_NULL, VECTOR2_ONE);

	// 頂点バッファをアンロック
	m_pVtxBuff->Unlock();

	// 初期化結果を返す
	return hr;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CObject3D::Uninit(void)
{ // 頂点バッファの破棄
	SafeRelease(m_pVtxBuff);

	// 自分自身を破棄
	CObject::Release();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CObject3D::Update(const ManagerContext::RenderContext &context)
{
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CObject3D::Draw(const ManagerContext::RenderContext &context)
{
	LPDIRECT3DDEVICE9 pDevice = context.pDevice;		// デバイスへのポインタ
	CTexture *pTexture = context.pTexture;		// テクスチャへのポインタ

	// ワールドマトリックスの初期化
	D3DXMatrixIdentity(&m_mtxWorld);

	// ワールドマトリックスの計算
	Mtx::CalcWorld(&m_mtxWorld, m_pMtxParent, m_pos, m_rot);

	// ワールドマトリックスの設定
	pDevice->SetTransform(D3DTS_WORLD, &m_mtxWorld);

	// 頂点バッファをストリームに設定
	pDevice->SetStreamSource(0, m_pVtxBuff, 0, sizeof(VERTEX_3D));

	// テクスチャ設定
	if(std::holds_alternative<int>(m_texture)) pDevice->SetTexture(0, pTexture->GetAddress(std::get<int>(m_texture)));
	else pDevice->SetTexture(0, std::get<LPDIRECT3DTEXTURE9>(m_texture));

	// 頂点フォーマット設定
	pDevice->SetFVF(FVF_VERTEX_3D);

	// ポリゴンの描画
	pDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP,
		0,
		2);
}

//==================================================================================
// --- 位置の変更処理 ---
//==================================================================================
void CObject3D::SetPosition(const Vector3 &position)
{ // 位置を変更
	m_pos = position;
}

//==================================================================================
// --- 角度の変更処理 ---
//==================================================================================
void CObject3D::SetRotation(const Vector3 &rotation)
{ // 角度を変更
	m_rot = rotation;
}

//==================================================================================
// --- サイズの変更処理 ---
//==================================================================================
void CObject3D::SetSize(const Vector2& size)
{ // サイズを変更し、頂点に反映
	VERTEX_3D *pVtx = nullptr;		// 頂点情報へのポインタ

	m_size = size;		// サイズを保存

	// 頂点バッファをロック
	m_pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

	// 頂点座標設定 (初期化時と同じ平面に合わせる)
	if (m_bXYPlane == false)
	{ // XZ平面の場合
		Vertex3D::SetRectXZ(pVtx, m_size);
	}
	else
	{ // XY平面の場合
		Vertex3D::SetRectXY(pVtx, m_size);
	}

	// 頂点バッファをアンロック
	m_pVtxBuff->Unlock();
}

//==================================================================================
// --- UV座標の設定処理 ---
//==================================================================================
void CObject3D::SetUV(std::span<const Vector2> uv)
{ // 情報なしもしくは数が一致しない場合、範囲がアクセスになる可能性ありの為スキップ
	if (uv.empty() == true || uv.size() != DEFAULT_VERTEX_NUM) return;

	VERTEX_3D *pVtx = nullptr;		// 頂点情報へのポインタ

	// 頂点バッファをロック
	m_pVtxBuff->Lock(0, 0, (void **)&pVtx, 0);

	// UV座標設定
	pVtx[0].tex = uv[0];
	pVtx[1].tex = uv[1];
	pVtx[2].tex = uv[2];
	pVtx[3].tex = uv[3];

	// 頂点バッファをアンロック
	m_pVtxBuff->Unlock();
}

//==================================================================================
// --- マトリックスの取得処理 ---
//==================================================================================
const Matrix *CObject3D::GetMatrix(void)
{
	if (m_bMtxInitialize == false)
	{ // マトリックスの計算がされていなければ、計算
		Mtx::Identity(&m_mtxWorld);
		Mtx::CalcWorld(&m_mtxWorld, m_pMtxParent, m_pos, m_rot);
		m_bMtxInitialize = true;	// マトリックスの計算フラグを立てる
	}

	return &m_mtxWorld;
}

//==================================================================================
// --- 色変更処理 ---
//==================================================================================
void CObject3D::SetColor(const Color &col)
{
	VERTEX_3D *pVtx = nullptr;		// 頂点情報へのポインタ

	// 頂点バッファをロック
	m_pVtxBuff->Lock(0, 0, (void **)&pVtx, 0);

	// 頂点カラー設定
	Vertex3D::SetColor(pVtx, col);

	// 頂点バッファをアンロック
	m_pVtxBuff->Unlock();
}