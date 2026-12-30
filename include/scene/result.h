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
// *** 前方宣言 ***
//**********************************************************************************
class CObject2DLcd;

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

	CObject2DLcd *m_pBg = nullptr;	// 背景
	int m_nScore = 0;				// 今回のスコア
	int m_nCounterFrame = 0;		// フレームカウント
};
#endif