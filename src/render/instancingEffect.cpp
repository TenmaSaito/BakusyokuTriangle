//==================================================================================
//
// インスタンシング描画エフェクトクラスのソースファイル [instancingEffect.cpp]
// Author : TENMA SAITO
//
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "render/instancingEffect.h"
#include "scene/sceneContext.h"
#include "core/serviceLocator.h"
#include "render/texture.h"
#include "render/shader.h"
#include <algorithm>

const class {
public:
	// 任意のポインタ型への変換演算子
	template <class T>
	operator T *() const
	{
		return 0;
	}

	// 任意のメンバポインタ型への変換演算子
	template <class C, class T>
	operator T C:: *() const
	{
		return 0;
	}

private:
	void operator&() const = delete; // アドレスは取得できない
} null = {};

//==================================================================================
// --- 生成処理 ---
//==================================================================================
std::unique_ptr<CInstancingEffect> CInstancingEffect::Create(const float fRadiusDecrease,
	const int nLifeEffect,
	const int nMaxEffect)
{
	auto pCreate = std::make_unique<CInstancingEffect>();

	// 初期化に失敗したら破棄 (デストラクタでリソースも解放される)
	if (FAILED(pCreate->Init(fRadiusDecrease, nLifeEffect, nMaxEffect))) return nullptr;

	return pCreate;
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CInstancingEffect::CInstancingEffect()
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CInstancingEffect::~CInstancingEffect()
{ // リソースの解放漏れ防止
	Uninit();
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CInstancingEffect::Init(const float fRadiusDecrease,
	const int nLifeEffect,
	const int nMaxEffect)
{
	LPDIRECT3DDEVICE9 pDevice = CServiceLocator::GetDevice();		// デバイス
	HRESULT hr = S_OK;		// 処理結果
	m_pInstBuff = null;

	// デバイスから、インスタンシングが使えるかを確認
	D3DCAPS9 caps;
	pDevice->GetDeviceCaps(&caps);
	if (caps.VertexShaderVersion < D3DVS_VERSION(3, 0))
	{ // インスタンシング描画不可
		return E_FAIL;
	}

	// 引数を保存
	m_nMaxEffect = (nMaxEffect > MAX_INSTANCING) ? MAX_INSTANCING : nMaxEffect;		// エフェクト
	m_nMaxEffect = (m_nMaxEffect <= 0) ? 1 : m_nMaxEffect;		// 0防止
	m_nLifeEffect = (std::max)(nLifeEffect, 1);		// 0防止
	m_fRadiusDecrease = fRadiusDecrease;

	// 寿命分配列を確保
	m_vSpawnHistory.assign(m_nLifeEffect, 0);

	// 配列サイズを事前に確保
	m_vNewData.reserve(static_cast<size_t>(MAX_ONCESET));

	// 共有頂点バッファを生成
	hr = pDevice->CreateVertexBuffer(sizeof(VERTEX_GEOMETRY) * NUM_GEOMETRY_VERTEX,
		D3DUSAGE_WRITEONLY,
		NULL,
		D3DPOOL_MANAGED,
		&m_pVtxBuff,
		nullptr);
	if (FAILED(hr))
	{ // 生成失敗
		return hr;
	}

	VERTEX_GEOMETRY *pVtxGeometry = nullptr;		// 共有頂点情報へのポインタ

	// 共有頂点をロック
	hr = m_pVtxBuff->Lock(0, 0, reinterpret_cast<void **>(&pVtxGeometry), 0);
	if (SUCCEEDED(hr))
	{ // 共有頂点の設定
		// 共有頂点（3つ）: 内接円の半径1 → 頂点は中心から距離2
		pVtxGeometry[0].pos = Vector3(0.0f, 2.0f, 0.0f);
		pVtxGeometry[1].pos = Vector3(1.732f, -1.0f, 0.0f);
		pVtxGeometry[2].pos = Vector3(-1.732f, -1.0f, 0.0f);

		// UV: 今のクアッド[-1,1]と同じ対応になるように変換（u = x*0.5+0.5, v = -y*0.5+0.5）
		pVtxGeometry[0].tex = Vector2(0.5f, -0.5f);
		pVtxGeometry[1].tex = Vector2(1.366f, 1.0f);
		pVtxGeometry[2].tex = Vector2(-0.366f, 1.0f);

		// 共有頂点をアンロック
		m_pVtxBuff->Unlock();
	}
	else
	{ // ロック失敗
		return hr;
	}

	// インスタンス用バッファ生成
	hr = pDevice->CreateVertexBuffer(sizeof(VERTEX_INSTANCE) * m_nMaxEffect,
		D3DUSAGE_WRITEONLY,
		NULL,
		D3DPOOL_MANAGED,
		&m_pInstBuff,
		nullptr);
	if (FAILED(hr))
	{ // 生成失敗
		return hr;
	}

	VERTEX_INSTANCE *pInst = nullptr;		// インスタンスバッファへのポインタ

	// インスタンスバッファをロック
	hr = m_pInstBuff->Lock(0, 0, reinterpret_cast<void**>(&pInst), 0);
	if (SUCCEEDED(hr))
	{ // インスタンスバッファをクリア
		memset(pInst, 0, sizeof(VERTEX_INSTANCE) * m_nMaxEffect);

		// インスタンスバッファをアンロック
		m_pInstBuff->Unlock();
	}
	else
	{ // ロック失敗時、終了
		return hr;
	}

	// インデックスバッファ生成
	hr = pDevice->CreateIndexBuffer(sizeof(WORD) * NUM_GEOMETRY_VERTEX,
		0,
		D3DFMT_INDEX16,
		D3DPOOL_MANAGED,
		&m_pIdxBuff,
		nullptr);
	if (FAILED(hr))
	{ // 生成失敗
		return hr;
	}

	WORD *pIdx = nullptr;	// インデックスバッファへのポインタ

	// インデックスバッファをロック
	hr = m_pIdxBuff->Lock(0, 0, reinterpret_cast<void **>(&pIdx), 0);
	if (SUCCEEDED(hr))
	{ // インデックスバッファ設定
		pIdx[0] = 0;
		pIdx[1] = 1;
		pIdx[2] = 2;

		// インデックスバッファをアンロック
		m_pIdxBuff->Unlock();
	}
	else
	{ // ロック失敗
		return hr;
	}

	D3DVERTEXELEMENT9 declElems[] =		// 頂点データレイアウト
	{
		// 変わらない頂点情報 : StreamSource 0
		{ 0, offsetof(VERTEX_GEOMETRY, pos), D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0 },	// 頂点座標
		{ 0, offsetof(VERTEX_GEOMETRY, tex), D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0 },	// テクスチャ座標

		// 変動する情報 : StreamSource 1
		{ 1, offsetof(VERTEX_INSTANCE, pos),
		D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 1},	// ワールド座標

		{ 1, offsetof(VERTEX_INSTANCE, move),
		D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 1},	// 移動量

		{ 1, offsetof(VERTEX_INSTANCE, fRadius),
		D3DDECLTYPE_FLOAT1, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 2 },	// 半径

		{ 1, offsetof(VERTEX_INSTANCE, fSpawnTime),
		D3DDECLTYPE_FLOAT1, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 4 },	// 発生した時刻

		{ 1, offsetof(VERTEX_INSTANCE, col),
		D3DDECLTYPE_D3DCOLOR, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_COLOR, 0 },	// 色

		{ 1, offsetof(VERTEX_INSTANCE, fLife),
		D3DDECLTYPE_FLOAT1, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 5 },	// 体力

		{ 1, offsetof(VERTEX_INSTANCE, fRadiusDecrease),
		D3DDECLTYPE_FLOAT1, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 6 },	// 半径の減少係数
		D3DDECL_END()
	};

	// 頂点データレイアウトを生成
	hr = pDevice->CreateVertexDeclaration(&declElems[0],
		&m_pVtxDeclBuff);
	if (FAILED(hr))
	{ // 生成失敗
		return hr;
	}

	CShader *pShader = CServiceLocator::GetShader();		// シェーダーへのポインタ

	// シェーダーを登録
	m_nIdxShader = pShader->Register("shader/instancing.hlsl");
	return hr;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CInstancingEffect::Uninit(void)
{ // リソース破棄
	SafeRelease(m_pVtxBuff);
	SafeRelease(m_pInstBuff);
	SafeRelease(m_pIdxBuff);
	SafeRelease(m_pVtxDeclBuff);
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CInstancingEffect::Update(void)
{ 
	// インスタンスを書き出し
	FlushInstance();

	int nSlot = m_nCounterFrame % m_nLifeEffect;		// 過去生成数の参照するインデックス
	m_nNumActive -= m_vSpawnHistory[nSlot];		// 寿命が尽きたエフェクトの数を減らす
	m_nNumActive += m_nNumWritten;				// このフレームで書き込んだ数分追加
	m_vSpawnHistory[nSlot] = m_nNumWritten;		// このフレームで書き込んだ数を保存
	m_nNumWritten = 0;		// このフレームで書き込んだ数をリセット
	m_nCounterFrame++;		// フレームカウント増加
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CInstancingEffect::Draw(const ManagerContext::RenderContext &context)
{ // null参照防止
	if (m_pInstBuff == nullptr) return;

	LPDIRECT3DDEVICE9 pDevice = context.pDevice;		// デバイス
	LPD3DXEFFECT pInstancingShader = nullptr;	// インスタンシング用シェーダー
	CTexture *pTexture = context.pTexture;		// テクスチャへのポインタ
	CShader *pShader = context.pShader;			// シェーダーへのポインタ

	const UINT num = (UINT)(std::min)(m_nNumActive, m_nMaxEffect);
	if (num == 0) return;		// INDEXEDDATA | 0 は不正

	UINT max = static_cast<UINT>(m_nMaxEffect);			// 描画の最大数
	UINT next = static_cast<UINT>(m_nNextEffectIdx);	// 次にアクセスするインスタンスのインデックス
	UINT start = (next + max - num) % max;

	// 区間 [start, start+num) を、折り返し前後の2つに分ける
	struct Range { UINT start, count; };
	Range ranges[2];
	int nNumRange = 0;
	if (start + num <= max)
	{ // 折り返さない
		ranges[nNumRange++] = { start, num };
	}
	else
	{ // 折り返す
		ranges[nNumRange++] = { start, max - start };
		ranges[nNumRange++] = { 0, num - (max - start) };
	}

	// 頂点データレイアウトを設定
	pDevice->SetVertexDeclaration(m_pVtxDeclBuff);

	// インデックスを設定
	pDevice->SetIndices(m_pIdxBuff);

	// シェーダーを取得
	pInstancingShader = pShader->GetAddress(m_nIdxShader);

	Matrix mtxView;		// ビューマトリックス
	Matrix mtxProj;		// プロジェクションマトリックス
	Matrix mtxViewProj;	// ビュープロジェクションマトリックス
	Vector3 camUp;		// カメラの上ベクトル
	Vector3 camRight;	// カメラの右ベクトル

	// ビューマトリックスを取得し、各方向ベクトルを取得
	pDevice->GetTransform(D3DTS_VIEW, &mtxView);
	camRight = Vector3(mtxView._11, mtxView._21, mtxView._31);
	camUp = Vector3(mtxView._12, mtxView._22, mtxView._32);

	// プロジェクションマトリックスを取得し、ビュープロジェクションマトリックスを作成
	pDevice->GetTransform(D3DTS_PROJECTION, &mtxProj);
	mtxViewProj = mtxView * mtxProj;

	// シェーダーにパラメータを設定
	pInstancingShader->SetTexture("g_texture", pTexture->GetAddress(m_nIdxTexture));		// テクスチャ
	pInstancingShader->SetFloatArray("g_vCamUp", camUp, 3);
	pInstancingShader->SetFloatArray("g_vCamRight", camRight, 3);
	pInstancingShader->SetMatrix("g_mViewProj", &mtxViewProj);
	if (m_pMtxParent != nullptr)
	{ // 親がいれば、マトリックスを設定
		pInstancingShader->SetMatrix("g_mParent", m_pMtxParent);
		pInstancingShader->SetBool("g_bParent", true);
	}
	else
	{ // 親が居なければ、フラグを下ろす
		pInstancingShader->SetBool("g_bParent", false);
	}
	pInstancingShader->SetFloat("g_fCurrentFrame", (float)m_nCounterFrame);

	// シェーダー開始
	UINT numPass;
	pInstancingShader->SetTechnique("Instancing");
	pInstancingShader->Begin(&numPass, 0);
	pInstancingShader->BeginPass(0);

	// ライティング無効
	pDevice->SetRenderState(D3DRS_LIGHTING, FALSE);

	// Zテストを無効にする
	pDevice->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
	pDevice->SetRenderState(D3DRS_ZFUNC, D3DCMP_LESS);

	if (m_bAddBlend == true)
	{ // 加算合成開始
		pDevice->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
		pDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
		pDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
	}

	// ジオメトリストリーム(共有バッファ)を指定
	pDevice->SetStreamSource(0, m_pVtxBuff, 0, sizeof(VERTEX_GEOMETRY));

	// インスタンスストリーム(インスタンス毎のバッファ)の読み取り頻度を設定
	pDevice->SetStreamSourceFreq(1, D3DSTREAMSOURCE_INSTANCEDATA | 1);

	for (int nCntDraw = 0; nCntDraw < nNumRange; nCntDraw++)
	{ // 折り返し時に正しく描画する為Rangeの値からStreamを設定し描画
		// インスタンスデータストリームを指定
		pDevice->SetStreamSource(1, m_pInstBuff,
			sizeof(VERTEX_INSTANCE) * ranges[nCntDraw].start,	// 開始インスタンスをずらす
			sizeof(VERTEX_INSTANCE));

		// ジオメトリデータストリームの読み取り頻度を設定
		pDevice->SetStreamSourceFreq(0, D3DSTREAMSOURCE_INDEXEDDATA | ranges[nCntDraw].count);

		// インスタンシング描画
		pDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST,
			0,
			0,
			NUM_GEOMETRY_VERTEX,
			0,
			1);
	}

	// 加算合成終了
	pDevice->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
	pDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	pDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);

	// Zテストの設定を元に戻す
	pDevice->SetRenderState(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
	pDevice->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);

	// ライティングを有効に設定
	pDevice->SetRenderState(D3DRS_LIGHTING, TRUE);

	// シェーダー終了
	pInstancingShader->EndPass();
	pInstancingShader->End();

	// 頂点ストリームをクリーンアップ
	pDevice->SetStreamSourceFreq(0, 1);
	pDevice->SetStreamSourceFreq(1, 1);
}

//==================================================================================
// --- エフェクト生成処理 ---
//==================================================================================
void CInstancingEffect::Set(const Vector3 &pos,
	const Vector3 &move,
	const Color &col,
	const float fRadius,
	const int nLife,
	const float fRadiusDecrease)
{ // 出現させても表示されることが無い、もしくは既に最大数ならなら出現させない
	if (col.a <= 0.0f || fRadius <= 0.0f || m_vNewData.size() >= MAX_ONCESET || m_nNumActive >= m_nMaxEffect) return;

	// 体力は全体の寿命を超えないようにする (0以下なら全体の寿命)
	int nLifeInst = (nLife <= 0) ? m_nLifeEffect : (std::min)(nLife, m_nLifeEffect);

	// 減少係数が負なら全体の値を使用
	float fDecrease = (fRadiusDecrease < 0.0f) ? m_fRadiusDecrease : fRadiusDecrease;

	// エフェクト生成
	m_vNewData.emplace_back(pos, move, col, fRadius, static_cast<float>(nLifeInst), fDecrease);
}

//==================================================================================
// --- 登録されたインスタンスの書き出し処理 ---
//==================================================================================
void CInstancingEffect::FlushInstance(void)
{ // null参照防止
	if (m_pInstBuff == nullptr) return;

	UINT numNewData = m_vNewData.size();		// 追加するデータの数
	UINT numFirst = (std::min<UINT>)(numNewData, m_nMaxEffect - m_nNextEffectIdx);		// 最初に設定する数
	UINT dstIdxFirst = m_nNextEffectIdx;	// 最初にロックするオフセット
	UINT srcIdxFirst = 0;					// 最初に参照する配列インデックス

	// インスタンスデータを追加
	WriteRange(dstIdxFirst, srcIdxFirst, numFirst);
	if (numFirst != numNewData)
	{ // 一巡していれば、初めに戻して余ったバッファを追加
		UINT numSecond = numNewData - numFirst;		// 次に設定する数
		UINT dstIdxSecond = 0;				// 次にロックするオフセット
		UINT srcIdxSecond = numFirst;		// 次に参照する配列インデックス

		// インスタンスデータを追加
		WriteRange(dstIdxSecond, srcIdxSecond, numSecond);
	}

	m_nNumWritten += numNewData;		// 書き込んだ数を追加
	m_nNextEffectIdx = (m_nNextEffectIdx + numNewData) % m_nMaxEffect;

	// 配列をクリア
	m_vNewData.clear();
}

//==================================================================================
// --- インスタンスバッファへの書き込み処理 ---
//==================================================================================
void CInstancingEffect::WriteRange(const UINT dstIdx,
	const UINT srcIdx,
	const UINT num)
{
	VERTEX_INSTANCE *pInst = nullptr;		// インスタンスバッファへのポインタ
	HRESULT hr = S_OK;		// 処理結果

	// null参照防止
	if (m_pInstBuff == nullptr) return;

	// 書き込む数が0の場合スキップ
	if (num == 0) return;

	// インスタンスバッファをロック
	hr = m_pInstBuff->Lock(sizeof(VERTEX_INSTANCE) * dstIdx,
		sizeof(VERTEX_INSTANCE) * num,
		reinterpret_cast<void**>(&pInst),
		0);
	if (FAILED(hr))
	{ // ロック失敗時、終了
		return;
	}

	for (UINT uCntInst = 0; uCntInst < num; uCntInst++, pInst++)
	{ 
		UINT uIdxData = srcIdx + uCntInst;			// 配列インデックス

		// インスタンスバッファを追加
		pInst->pos = m_vNewData[uIdxData].pos;
		pInst->move = m_vNewData[uIdxData].move;
		pInst->fRadius = m_vNewData[uIdxData].fRadius;
		pInst->fSpawnTime = static_cast<float>(m_nCounterFrame);
		pInst->col = m_vNewData[uIdxData].col;
		pInst->fLife = m_vNewData[uIdxData].fLife;
		pInst->fRadiusDecrease = m_vNewData[uIdxData].fRadiusDecrease;
	}

	// インスタンスバッファをアンロック
	m_pInstBuff->Unlock();

	// 描画時のカクつきを防ぐために、VRAMへ転送するようリクエスト
	m_pInstBuff->PreLoad();
}