//==================================================================================
// 
// ゲームのイントロカメラクラスのヘッダーファイル [gameIntroduceCamera.h]
// Author : TENMA SAITO
// 
//==================================================================================
#ifndef _GAME_INTRODUCE_CAMERA_H_		// インクルードガード
#define _GAME_INTRODUCE_CAMERA_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "render/camera/camera.h"

//**********************************************************************************
// *** ゲームのイントロカメラクラス ***
//**********************************************************************************
class CGameIntroduceCamera : public CCamera
{
public:
	CGameIntroduceCamera();
	~CGameIntroduceCamera();

	static std::unique_ptr<CGameIntroduceCamera> Create(const Vector3 &posV, const Vector3 &posR);

	void Init(const Vector3 &posV, const Vector3 &posR) override;
	void Uninit(void) override;
	void Update(void) override;
	void SetCamera(void) override;
};
#endif