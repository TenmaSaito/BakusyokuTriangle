//==================================================================================
//
// カメラホルダークラスのヘッダーファイル [cameraHolder.h]
// Author : TENMA SAITO
//
//==================================================================================
#ifndef _CAMERA_HOLDER_H_		// インクルードガード
#define _CAMERA_HOLDER_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"
#include "render/camera/camera.h"
#include <concepts>

//**********************************************************************************
// *** カメラホルダークラス ***
// 各シーンが持ち、カメラの所有・更新・フォーカスを管理する
// (シーンが破棄されると、所有しているカメラも全て破棄される)
//**********************************************************************************
class CCameraHolder
{
public:
	CCameraHolder();
	~CCameraHolder();

	CCameraHolder(const CCameraHolder &) = delete;
	CCameraHolder &operator=(const CCameraHolder &) = delete;

	template<class T> requires std::derived_from<T, CCamera>
	T *Add(std::unique_ptr<T> pCamera);
	void Remove(CCamera *pCamera);
	void Update(void);
	void SetFocus(CCamera *pCamera);
	CCamera *GetFocus(void) const { return m_pFocus; }
	CCamera *GetCamera(const size_t nIdx) const { return nIdx < m_vpCamera.size() ? m_vpCamera[nIdx].get() : nullptr; }
	size_t GetNumCamera(void) const { return m_vpCamera.size(); }
	bool IsOwned(const CCamera *pCamera) const;

private:
	void Clear(void);

	std::vector<std::unique_ptr<CCamera>> m_vpCamera;		// 所有しているカメラ (追加順)
	CCamera *m_pFocus = nullptr;							// フォーカス中のカメラ
};

//==================================================================================
// --- カメラの追加処理 (最初に追加したカメラは自動でフォーカスされる) ---
//==================================================================================
template<class T> requires std::derived_from<T, CCamera>
T *CCameraHolder::Add(std::unique_ptr<T> pCamera)
{
	if (pCamera == nullptr) return nullptr;

	T *pRaw = pCamera.get();		// 返却用のポインタ

	// 所有
	m_vpCamera.push_back(std::move(pCamera));

	// フォーカスが無ければ、追加したカメラをフォーカス
	if (m_pFocus == nullptr) m_pFocus = pRaw;

	return pRaw;
}
#endif
