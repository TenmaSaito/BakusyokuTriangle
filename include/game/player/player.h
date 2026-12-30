//==================================================================================
// 
// プレイヤークラスのヘッダーファイル [player.h]
// Author : TENMA SAITO
// 
//==================================================================================
#ifndef _PLAYER_H_
#define _PLAYER_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/3d/objectX.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CStage;
class CShadowSt;
class CLcdSpeechBubble;

//**********************************************************************************
// *** プレイヤークラス ***
//**********************************************************************************
class CPlayer : public CObjectX
{
public:
	CPlayer(int nPriority = PLAYER_PRIORITY);
	~CPlayer();

	static CPlayer *Create(std::string_view pFilename,
		const Vector3 &pos,
		const float fRadius);

	HRESULT Init(std::string_view pFilename,
		const Vector3 &pos,
		const float fRadius);
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;
	void AddForce(const float fRotDest, const float fValueRot);
	void AddForceUp(const float fValue);
	void AddForceUnreverse(const float fRotDest, const float fValueRot, const int nFrameUnclamp);
	float GetRadius(void) const { return m_fRadius * m_fScaling; }
	const Vector3 *GetMove(void) const { return &m_move; }
	void Eat(void);
	void SpeakSuccess(void);	// 吹き出しを成功表示にする
	void SpeakFailed(void);		// 吹き出しを失敗表示にする
	void Freeze(const int nFrame);
	void Despawn(void);
	bool IsDespawn(void) const { return m_bDespawn; }

	static constexpr int GetDefaultPriority(void) { return PLAYER_PRIORITY; }	// 既定の優先順位を取得
	static CPlayer *Find(void);	// シーン上のインスタンスを検索

private:
	void UpdateSpawn(void);
	void UpdateDespawn(void);

	class CDebugEntry;		// デバッグ処理クラス (定義はソースファイル)

	static constexpr int PLAYER_PRIORITY = DEFAULT_OBJX_PRIORITY;		// プレイヤーの優先順位

	CStage *m_pStage = nullptr;			// ステージへのポインタ
	CShadowSt *m_pShadowSt = nullptr;	// ステンシルシャドウへのポインタ
	CLcdSpeechBubble *m_pSpeechBubble = nullptr;		// 吹き出し
	Vector3 m_posSpawn = VECTOR3_NULL;		// 出現時位置
	Vector3 m_posSpawned = VECTOR3_NULL;	// 出現後最終位置
	Vector3 m_move = VECTOR3_NULL;		// 移動量
	Vector3 m_rotDest = VECTOR3_NULL;	// 目標角度
	Vector3 m_scl = VECTOR3_ONE;		// スケーリング倍率
	Matrix m_mtxRot;					// 回転マトリックス (保存用)
	Quaternion m_quat;					// クォータニオン
	Vector3 m_vecAxis = VECTOR3_NULL;	// 回転軸
	float m_fValueRot = 0.0f;			// 回転角
	float m_fAngle = 0.0f;				// 転がる角度
	float m_fRotSpeed = 0.0f;			// 回転速度
	float m_fRadius = 0.0f;				// 半径
	float m_fScaling = 0.0f;			// 拡大倍率
	float m_fScalingSin = 0.0f;			// 拡大時の演出用変数
	int m_nFrameUnclamp = 0;		// 回転速度が矯正されないフレーム数
	int m_nFrameFreeze = 0;			// 更新を行わないフレーム数
	int m_nCounterSpawn = 0;		// 出現演出用カウント
	bool m_bDespawn = false;		// デスポーンフラグ
	std::unique_ptr<CDebugEntry> m_pDebugEntry;	// デバッグ処理
};
#endif