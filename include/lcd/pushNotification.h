//==================================================================================
// 
// LCD用プッシュ通知クラスのヘッダーファイル [pushNotification.h]
// Author : TENMA SAITO
// 
//==================================================================================
#ifndef _PUSH_NOTIFICATION_H_		// インクルードガード
#define _PUSH_NOTIFICATION_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/2d/object2DLcd.h"

//**********************************************************************************
// *** LCD用プッシュ通知クラス ***
//**********************************************************************************
class CPushNotification : public CObject2DLcd
{
public:
	// 通知の種類
	enum class NOTIFY
	{
		CONNECTING = 0,		// 接続中
		SUCCESS,		// 接続成功
		FAILED,			// 接続失敗
		MAX
	};

	CPushNotification(const int nPriority = LCD_NOTIFY_PRIORITY);
	~CPushNotification();

	static CPushNotification *Create(const NOTIFY notify, 
		const Vector3 &pos,
		const Vector2 &size,
		const float fDown);

	HRESULT Init(const NOTIFY notify, 
		const Vector3 &pos, 
		const Vector2 &size,
		const float fDown);
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;
	static constexpr int GetDefaultPriority(void) { return LCD_NOTIFY_PRIORITY; }	// 既定の優先順位を取得

private:
	NOTIFY m_notify = NOTIFY::MAX;		// 通知の種類
	Vector3 m_posSpawn = VECTOR3_NULL;	// 生成時の位置
	int m_nDownedFrame = 0;				// 通知が下がり切った時のフレーム
	float m_fDown = 0.0f;				// 下に下がる大きさ
};
#endif
