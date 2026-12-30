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
	// 吹き出しに重ねる文字の情報構造体
	struct TextInfo
	{
		std::string_view sPath = {};	// テクスチャパス
		Vector2 size = VECTOR2_NULL;	// サイズ
	};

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
	void Success(void);
	void Failed(void);

private:
	void SetText(const TextInfo &info);

	const CPlayer *m_pPlayer = nullptr;		// プレイヤー
	CObject2DLcd *m_pText = nullptr;		// 吹き出しに重ねる文字
	Vector3 m_offset = VECTOR3_NULL;		// オフセット
	Vector2 m_stageSize = VECTOR2_NULL;		// ステージのサイズ
	int m_nFrameDirector = 0;		// 判定の演出を呼んだフレーム
	bool m_bNormal = false;			// 通常状態か
};
#endif
