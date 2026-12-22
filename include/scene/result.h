//==================================================================================
// 
// リザルトシーンのヘッダーファイル [result.h]
// Author : TENMA SAITO
// 
//==================================================================================
#ifndef _RESULT_H_		// インクルードガード
#define _RESULT_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "scene/scene.h"

//**********************************************************************************
// *** リザルトシーンクラス ***
//**********************************************************************************
class CResult : public CSceneBase<CResult, CScene::MODE::RESULT>
{
public:
	CResult();
	~CResult();

	HRESULT Init(const ManagerContext::SceneContext &sceneContext) override;
	void Uninit(void) override;
	void Update(const ManagerContext::SceneContext &sceneContext) override;
	void Draw(const ManagerContext::SceneContext &sceneContext) override;

private:
	void Start(const ManagerContext::SceneContext &sceneContext);
};
#endif