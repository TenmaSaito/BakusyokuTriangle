//==================================================================================
//
// バネクラスのヘッダファイル [spring.h]
// Author : TENMA SAITO
//
//==================================================================================
#ifndef _SPRING_H_		// インクルードガード
#define _SPRING_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/3d/objectX.h"
#include "object/base/observer.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CPlayer;
class CStage;

//**********************************************************************************
// *** バネクラス ***
//**********************************************************************************
class CSpring : public CObjectX, public IObserver
{
public:
	CSpring(const int nPriority = SPRING_PRIORITY);
	~CSpring();

	static CSpring *Create(const Vector3 &pos,
		const Vector3 &vec,
		const float fPower);

	HRESULT Init(const Vector3 &pos,
		const Vector3 &vec,
		const float fPower);
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;
	void Notified(const CObject *pSender, std::string_view message, const std::any &args) override;

	void Despawn(void);
	static constexpr int GetDefaultPriority(void) { return SPRING_PRIORITY; }	// 既定の優先順位を取得

private:
	void UpdateSpawn(void);
	void UpdateDespawn(void);

	class CDebugEntry;		// デバッグ処理クラス (定義はソースファイル)

	static constexpr int SPRING_PRIORITY = DEFAULT_OBJ_PRIORITY;		// バネの優先順位
	CPlayer *m_pPlayer = nullptr;		// プレイヤー
	CStage *m_pStage = nullptr;			// ステージ
	Vector3 m_posSpawn = VECTOR3_NULL;		// 出現時位置
	Vector3 m_posSpawned = VECTOR3_NULL;	// 出現後最終位置
	Vector3 m_vec = VECTOR3_NULL;		// 跳ねる向き
	float m_fPower = 0.0f;		// 跳ねる強さ
	float m_fRadius = 0.0f;		// 当たり判定の半径
	int m_nCounterSpawn = 0;	// 出現演出用カウント
	bool m_bDespawn = false;	// デスポーンフラグ
	bool m_bContact = false;	// 前フレームでプレイヤーと接触していたか
	std::unique_ptr<CDebugEntry> m_pDebugEntry;	// デバッグ処理
};
#endif