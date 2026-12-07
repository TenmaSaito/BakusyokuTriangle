//==================================================================================
// 
// シーンクラスのヘッダーファイル [scene.h]
// Author : TENMA SAITO
// Date   : 2026/6/24
// 
//==================================================================================
#ifndef _SCENE_H_		// インクルードガード
#define _SCENE_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"
#include "util/enumUtil.h"
#include "render/cameraHolder.h"
#include <concepts>

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
namespace ManagerContext
{
	struct RenderContext;
	struct SceneContext;
}

//**********************************************************************************
// *** シーンクラス ***
//**********************************************************************************
class CScene
{
public:
	// モードの種類
	enum class MODE
	{
		NONE = 0,		// 無し
		TITLE,			// タイトルシーン
		GAME,			// ゲームシーン
		RANKING,		// ランキングシーン
		MAX
	};

	// 有効値かどうかの判定
	static constexpr bool IsValid(const MODE value) noexcept
	{
		return EnumUtil::InRange(value, MODE::TITLE, MODE::MAX);
	}

	CScene(const MODE mode);
	virtual ~CScene();

	static CScene *Create(const ManagerContext::SceneContext &sceneContext, 
		const MODE mode,
		std::unique_ptr<CScene> &rpOut);

	virtual HRESULT Init(const ManagerContext::SceneContext &sceneContext) = 0;
	virtual void Uninit(void) = 0;
	virtual void Update(const ManagerContext::SceneContext &sceneContext) = 0;
	virtual void Draw(const ManagerContext::SceneContext &sceneContext) = 0;
	MODE GetMode(void) const { return m_mode; }
	CCameraHolder &GetCameras(void) { return m_cameras; }
	const CCameraHolder &GetCameras(void) const { return m_cameras; }

private:
	MODE m_mode = MODE::NONE;		// 現在のモード
	CCameraHolder m_cameras;		// このシーンが所有するカメラ
};

//**********************************************************************************
// *** シーンのモード取得用CRTPクラス ***
//**********************************************************************************
template<class Derived, CScene::MODE myMode>
class CSceneBase : public CScene
{
public:
	CSceneBase() : CScene(myMode) {}
	static constexpr MODE GetOwnMode(void) { return myMode; }
};

//**********************************************************************************
// *** クラスがシーンの条件を満たしているかの条件 ***
//**********************************************************************************
template<class T>
concept IsScene = std::derived_from<T, CScene> &&
requires (T t)
{ // 自クラスがどのモードに属しているかを取得する関数
	T::GetOwnMode();
};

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