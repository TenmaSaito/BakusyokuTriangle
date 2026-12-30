//==================================================================================
//
// インスタンシング描画エフェクトクラスのヘッダファイル [instancingEffect.h]
// Author : TENMA SAITO
//
//==================================================================================
#ifndef _INSTANCING_EFFECT_H_		// インクルードガード
#define _INSTANCING_EFFECT_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"
#include "core/resourceable.h"

namespace ManagerContext
{
	struct RenderContext;
}

//**********************************************************************************
// *** インスタンシング描画エフェクトクラス ***
//**********************************************************************************
class CInstancingEffect
{
public:
	CInstancingEffect();
	~CInstancingEffect();

	static std::unique_ptr<CInstancingEffect> Create(const float fRadiusDecrease,
		const int nLifeEffect,
		const int nMaxEffect);

	HRESULT Init(const float fRadiusDecrease,
		const int nLifeEffect,
		const int nMaxEffect);
	void Uninit(void);
	void Update(void);
	void Draw(const ManagerContext::RenderContext &context);
	void Set(const Vector3 &pos,
		const Vector3 &move,
		const Color &col,
		const float fRadius,
		const int nLife = 0,
		const float fRadiusDecrease = -1.0f);
	void FlushInstance(void);
	void BindShader(const int nIdxShader) { m_nIdxShader = nIdxShader; }
	void BindTexture(const int nIdxTexture) { m_nIdxTexture = nIdxTexture; }
	void SetEnableAddBlend(const bool bAddBlend) { m_bAddBlend = bAddBlend; }
	int GetNumEffect(void) const { return min(m_nNumActive, m_nMaxEffect); }
	int GetTexture(void) const { return m_nIdxTexture; }
	int GetLifeEffect(void) const { return m_nLifeEffect; }
	bool IsAddBlend(void) const { return m_bAddBlend; }

private:
	// 共有するポリゴン情報
	struct VERTEX_GEOMETRY
	{
		Vector3 pos;	// 頂点座標
		Vector2 tex;	// テクスチャ座標
	};

	// インスタンス毎に異なる情報
	struct VERTEX_INSTANCE
	{
		Vector3 pos;	// ワールド座標
		Vector3 move;	// 移動量
		float fRadius;	// 半径
		float fSpawnTime;	// 発生した時間
		D3DCOLOR col;		// 色
		float fLife;		// 体力 (フレーム)
		float fRadiusDecrease;	// 半径の減少係数
	};

	// CPUで持つデータ構造
	struct InstanceData
	{
		Vector3 pos = VECTOR3_NULL;		// 位置
		Vector3 move = VECTOR3_NULL;	// 移動量
		Color col = COLOR_NULL;			// 色
		float fRadius = 0.0f;		// 半径
		float fLife = 0.0f;			// 体力 (フレーム)
		float fRadiusDecrease = 0.0f;	// 半径の減少係数
	};

	void WriteRange(const UINT dstIdx,
		const UINT srcIdx,
		const UINT num);

	static constexpr int MAX_INSTANCING = 10000000;			// インスタンシング描画の上限数
	static constexpr int MAX_ONCESET = 1000;				// 一度にSet出来る最大数(これを超える場合、FlushInstanceが必要)
	static constexpr int NUM_GEOMETRY_VERTEX = 3;			// 1パーティクルの頂点数 (三角形1枚)
	LPDIRECT3DVERTEXBUFFER9 m_pVtxBuff = nullptr;			// 頂点バッファ
	LPDIRECT3DVERTEXBUFFER9 m_pInstBuff = nullptr;			// インスタンスバッファ
	LPDIRECT3DVERTEXDECLARATION9 m_pVtxDeclBuff = nullptr;	// 頂点宣言
	LPDIRECT3DINDEXBUFFER9 m_pIdxBuff = nullptr;			// インデックスバッファ
	const Matrix *m_pMtxParent = nullptr;		// 親マトリックスへのポインタ
	std::vector<InstanceData> m_vNewData;		// 新規で生成されたデータ配列
	std::vector<int> m_vSpawnHistory;	// 過去に生成した数
	float m_fRadiusDecrease = 0.0f;		// 半径の減少係数
	int m_nLifeEffect = 0;		// エフェクトの体力
	int m_nCounterFrame = 0;	// フレームカウント
	int m_nMaxEffect = 0;		// 出現するエフェクトの最大数
	int m_nNumActive = 0;		// 現在生存しているインスタンスの数
	int m_nNextEffectIdx = 0;	// 次に書き込むバッファのインデックス
	int m_nNumWritten = 0;		// このフレームで書き込んだエフェクトの数
	int m_nIdxShader = IResourceable::INVALID_RESOURCE_ID;		// シェーダーインデックス
	int m_nIdxTexture = IResourceable::INVALID_RESOURCE_ID;		// テクスチャインデックス
	bool m_bAddBlend = true;	// 加算合成をするか
};
#endif