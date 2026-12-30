//==================================================================================
// 
// プレイヤーカメラクラスのヘッダーファイル [playerCamera.h]
// Author : TENMA SAITO
// 
//==================================================================================
#ifndef _PLAYER_CAMERA_H_		// インクルードガード
#define _PLAYER_CAMERA_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/base/observer.h"
#include "render/camera/camera.h"

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
class CPlayer;

//**********************************************************************************
// *** プレイヤーカメラクラス ***
//**********************************************************************************
class CPlayerCamera : public CCamera, public IObserver
{
public:
	CPlayerCamera();
	~CPlayerCamera();

	static std::unique_ptr<CPlayerCamera> Create(CPlayer *pPlayer);

	void Init(CPlayer *pPlayer);
	void Update(void) override;
	void SetCamera(void) override;
	void Notified(const CObject *pSender, std::string_view message, const std::any &args) override;

private:
	CPlayer *m_pPlayer = nullptr;		// プレイヤーへのポインタ
	float m_fTheta = 0.0f;		// 上方向ベクトルの角度1
	float m_fPhi = 0.0f;		// 上方向ベクトルの角度2
};
#endif