//==================================================================================
// 
// LCD用吹き出しクラスのヘッダーファイル [lcdSpeechBubble.h]
// Author : TENMA SAITO
// Date   : 2026/12/22
// 
//==================================================================================
#ifndef _LCD_SPEECH_BUBBLE_H_		// インクルードガード
#define _LCD_SPEECH_BUBBLE_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/2d/object2DLcd.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CPlayer;

//**********************************************************************************
// *** LCD用吹き出しクラス ***
//**********************************************************************************
class CLcdSpeechBubble : public CObject2DLcd
{
public:
	CLcdSpeechBubble(const int nPriority = CObject2DLcd::GetDefaultPriority());
	~CLcdSpeechBubble();

	static CLcdSpeechBubble *Create(const CPlayer *pPlayer,
		const Vector3 &offset,
		const Vector2 &size);

	HRESULT Init(const CPlayer *pPlayer,
		const Vector3 &offset,
		const Vector2 &size);
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;

private:
	const CPlayer *m_pPlayer = nullptr;		// プレイヤー
	Vector3 m_offset = VECTOR3_NULL;		// オフセット
	Vector2 m_stageSize = VECTOR2_NULL;		// ステージのサイズ
};
#endif
