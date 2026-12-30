//==================================================================================
// 
// 吹き出しクラスのヘッダーファイル [speechBubble.h]
// Author : TENMA SAITO
// 
//==================================================================================
#ifndef _SPEECH_BUBBLE_H_		// インクルードガード
#define _SPEECH_BUBBLE_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/3d/objectBillboard3D.h"

//**********************************************************************************
// *** 吹き出しクラス ***
//**********************************************************************************
class CSpeechBubble : public CObjectBillboard3D
{
public:
	CSpeechBubble(const int nPriority = DEFAULT_3DUI_PRIORITY);
	~CSpeechBubble();

	static CSpeechBubble *Create(const Vector3 &offset,
		const Vector2 &size);

	HRESULT Init(const Vector3 &offset,
		const Vector2 &size);
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;
	static constexpr int GetDefaultPriority(void) { return DEFAULT_3DUI_PRIORITY; }	// 既定の優先順位を取得
};
#endif