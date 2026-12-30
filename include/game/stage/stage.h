//==================================================================================
// 
// ステージクラスのヘッダーファイル [stage.h]
// Author : TENMA SAITO
// 
//==================================================================================
#ifndef _STAGE_H_
#define _STAGE_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/stage/field.h"
#include "object/base/observer.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CPlayer;

//**********************************************************************************
// *** ステージクラス ***
//**********************************************************************************
class CStage : public CField, public IObserver
{
public:
	CStage(const int nPriority = STAGE_PRIORITY);
	~CStage();

	static CStage *Create(const Vector3 &pos,
		const Vector3 &rot,
		const Vector2 &size);

	HRESULT Init(const Vector3 &pos,
		const Vector3 &rot,
		const Vector2 &size);
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;
	static constexpr int GetDefaultPriority(void) { return STAGE_PRIORITY; }	// 既定の優先順位を取得
	void Notified(const CObject *pSender, std::string_view message, const std::any &args) override;
	void Reset(void);
	void SetInvalidFrame(const int nFrame) { m_nFrameInvalid = nFrame; }
	bool IsLeanInput(void) const { return m_bLeanInput; }


	static CStage *Find(void);	// シーン上のインスタンスを検索

private:
	static constexpr int STAGE_PRIORITY = FIELD_PRIORITY;		// ステージの優先順位

	bool LeanInput(Vector3 *pRot);

	CPlayer *m_pPlayer = nullptr;		// プレイヤーへのポインタ
	int m_nFrameInvalid = 0;			// 入力が無効になるフレーム数
	bool m_bLeanInput = false;			// プレイヤーがステージを傾けているか
};
#endif