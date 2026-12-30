//==================================================================================
//
// シーンの設定クラスのヘッダーファイル [sceneSetting.h]
// Author : TENMA SAITO
//
//==================================================================================
#ifndef _SCENE_SETTING_H_		// インクルードガード
#define _SCENE_SETTING_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "scene/scene.h"
#include <concepts>

//**********************************************************************************
// *** 各シーンの設定クラス ***
//**********************************************************************************
class CSceneSetting
{
public:
	virtual ~CSceneSetting() = default;
	virtual CScene::MODE GetMode(void) const = 0;

	// 設定を指定の型へキャスト (モードが一致しない場合はnull)
	template<class T> requires std::derived_from<T, CSceneSetting>
	static T *SettingCast(CSceneSetting *p);
};

//**********************************************************************************
// *** 各シーンの設定クラス (シーン指定CRTP) ***
// INFO : 対象シーンの定義後に継承すること (モードはシーンから取得する)
//**********************************************************************************
template<class Scene>
class CSceneSettingBase : public CSceneSetting
{
public:
	using SceneType = Scene;		// 設定の対象シーン

	CScene::MODE GetMode(void) const override final { return Scene::GetOwnMode(); }
};

//==================================================================================
// --- シーンの設定のキャスト処理 ---
//==================================================================================
template<class T> requires std::derived_from<T, CSceneSetting>
T *CSceneSetting::SettingCast(CSceneSetting *p)
{
	return (p != nullptr && p->GetMode() == T::SceneType::GetOwnMode()) ? static_cast<T *>(p) : nullptr;
}
#endif
