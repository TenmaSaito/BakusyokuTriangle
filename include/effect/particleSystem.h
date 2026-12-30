//==================================================================================
//
// パーティクル管理クラスのヘッダファイル [particleSystem.h]
// Author : TENMA SAITO
//
//==================================================================================
#ifndef _PARTICLE_SYSTEM_H_		// インクルードガード
#define _PARTICLE_SYSTEM_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/base/object.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CInstancingEffect;

//**********************************************************************************
// *** パーティクル管理クラス ***
// テクスチャと合成方法ごとにインスタンシングエフェクトを所有し、更新・描画する
//**********************************************************************************
class CParticleSystem : public CObject
{
public:
	static constexpr int DEFAULT_LIFE = 300;		// インスタンシングエフェクトの既定の最大体力 (フレーム)
	static constexpr int DEFAULT_MAX = 100000;		// インスタンシングエフェクトの既定の最大数

	CParticleSystem(const int nPriority = PARTICLE_SYSTEM_PRIORITY);
	~CParticleSystem();

	static CParticleSystem *GetInstance(void);

	HRESULT Init(void) override;
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;
	static constexpr int GetDefaultPriority(void) { return PARTICLE_SYSTEM_PRIORITY; }	// 既定の優先順位を取得
	CInstancingEffect *GetRenderer(const int nIdxTexture,
		const bool bAddBlend,
		const int nLifeEffect = DEFAULT_LIFE,
		const int nMaxEffect = DEFAULT_MAX);
	CInstancingEffect *Find(const int nIdxTexture, const bool bAddBlend) const;
	int GetNumEffect(void) const;

private:
	static constexpr int PARTICLE_SYSTEM_PRIORITY = DEFAULT_ADD_PRIORITY;		// パーティクル管理の優先順位

	std::vector<std::unique_ptr<CInstancingEffect>> m_vpRenderer;		// 所有するインスタンシングエフェクト
};
#endif