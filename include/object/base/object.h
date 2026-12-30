//==================================================================================
// 
// オブジェクトクラスのヘッダーファイル [object.h]
// Author : TENMA SAITO
// Date   : 2026/5/8
// 
//==================================================================================
#ifndef _OBJECT_H_		// インクルードガード
#define _OBJECT_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "core/main.h"
#include "util/enumUtil.h"
#include "render/multiRenderingManager.h"
#include <any>

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
#define DEBUG_ASSERT_TYPE_NONE				// オブジェクトにタイプが指定されていなかった場合、アサーション

//**********************************************************************************
// *** 前方宣言 ***
//**********************************************************************************
namespace ManagerContext
{
	struct RenderContext;
}
struct IObserver;

//******************************************************************************
// *** オブジェクト継承をしている事を要求するコンセプト ***
//******************************************************************************
class CObject;
template<class T> concept Object = std::is_base_of_v<CObject, T>;

//**********************************************************************************
// *** オブジェクトクラス ***
//**********************************************************************************
class CObject
{
public:
	// オブジェクトの種類
	enum class TYPE
	{
		NONE = 0,		// 指定無し (アサーション対象)
		OBJ_2D,		// Object2D
		OBJ_3D,		// Object3D
		STAGE_POLYGON_3D_BY_LCD,	// ステージ上のLCDから浮かび上がるポリゴン
		OBJ_BILLBOARD_3D,	// Object3D[Billboard]
		OBJ_X,				// ObjectX
		OBJ_X_AFTERIMAGE,	// ObjectXの残像
		OBJ_LINE,		// ObjectLine
		FIELD,			// 床
		WALL,			// 壁
		PLAYER,			// プレイヤー
		SHADOW,			// 影
		ITEM,			// アイテム
		STAGE,			// ステージ
		TIMER,			// タイマー
		PARTICLE,		// パーティクル
		ITEM_MANAGER,	// アイテム統括管理
		ITEM_GENERATOR,	// アイテム生成機
		SCORE,			// スコア
		SCORE_FLOAT,	// 浮かび上がるスコア
		TIMER_FLOAT,	// 浮かび上がるタイマー
		SCREEN_EFFECT,	// 画面エフェクト (閃光)
		NEXTINFO,		// 次のアイテムの表示
		MODEL_PARTICLE,	// モデルパーティクル
		SPEECH_BUBBLE,	// 吹き出し
		CAMERA_TRANS,	// カメラの遷移管理
		CAMERA_SHOT,	// カメラの往復遷移管理
		CAMERA_PUNCH,	// カメラのパンチイン管理
		MESH_RING,		// メッシュリング

		// 以下はLCD用オブジェクトクラス
		LCD_OBJ_2D,			// LCD用Object2D
		LCD_SCREENEFFECT,	// LCD用エフェクト
		LCD_BOOK,			// LCD用の本
		LCD_DASHEDLINE,		// LCD用点線
		LCD_PUSHNOTIFICATION,	// LCD用プッシュ通知
		LCD_APPICON,		// LCD用アプリアイコン
		LCD_SCALEUP,		// LCD用拡大オブジェクト
		LCD_STATUSBAR,		// LCD用ステータスバー
		LCD_TITLELOGO,		// LCD用タイトルロゴ
		LCD_SPEECHBUBBLE,	// LCD用吹き出し
		LCD_SCALEDOWN,		// LCD用縮小オブジェクト
		MAX
	};

	// 有効値かどうかの判定
	static constexpr bool IsValid(const TYPE value) noexcept
	{
		return EnumUtil::InRange(value, TYPE::OBJ_2D, TYPE::MAX);
	}

	CObject(const int nPriority = DEFAULT_OBJ_PRIORITY);
	virtual ~CObject();

	virtual HRESULT Init(void) { return S_OK; }
	virtual void Uninit(void) {}
	virtual void Update(const ManagerContext::RenderContext &context) {}
	virtual void Draw(const ManagerContext::RenderContext &context) {}
	static constexpr int GetDefaultPriority(void) { return DEFAULT_OBJ_PRIORITY; }	// 既定の優先順位を取得
	virtual void SetEnable(const bool bEnable) { m_bEnable = bEnable; }
	virtual void OnLostDevice(void) {}
	virtual void OnResetDevice(void) {}

	void AddRenderState(const std::pair<D3DRENDERSTATETYPE, DWORD> state, const bool bAfter);
	void SetRenderState(const LPDIRECT3DDEVICE9 pDevice, const bool bAfter);
	bool IsValidRenderState(const bool bAfter) { return (bAfter == true) ? !m_vAfterRenderState.empty() : !m_vBeforeRenderState.empty(); }
	void NotifyAll(std::string_view message, const std::any &args = {});
	void SetType(const TYPE type) { m_type = type; }
	TYPE GetType(void) const { return m_type; }
	int GetCounterFrame(void) const { return m_nCounterFrame; }
	bool IsDeath(void) const { return m_bDeath; }
	bool IsEnable(void) const { return m_bEnable; }
	void AddObserver(IObserver *pObserver) const { m_vpObserver.push_back(pObserver); }
	void RemoveObserver(IObserver *pObserver) const { m_vpObserver.erase(std::remove(m_vpObserver.begin(), m_vpObserver.end(), pObserver), m_vpObserver.end()); }
	static CObject* GetTop(const int nPriority) { return m_apTop[nPriority]; }
	CObject *GetNext(void) const { return m_pNext; }
	static int GetNumAll(void) { return m_nNumAll; }
	static void ReleaseAll(void);
	static void UpdateAll(const ManagerContext::RenderContext &context);
	static void DrawAll(const ManagerContext::RenderContext &context, const CMRTManager::TARGET target);
	static void FlagCheckAll(void);
	static void OnLostDeviceAll(void);
	static void OnResetDeviceAll(void);
	static CObject *FindAnyObjectByType(const TYPE type);
	static CObject *FindAnyObjectByType(const int nPriority, const TYPE type);
	template<class T> static T *FindAnyObjectByType(void);
	template<class T> static T *FindAnyObjectByType(const int nPriority);
	static std::vector<CObject*> FindObjectsByType(const TYPE type);
	static std::vector<CObject*> FindObjectsByType(const int nPriority, const TYPE type);
	template<class T> static std::vector<T*> FindObjectsByType(void);
	template<class T> static std::vector<T*> FindObjectsByType(const int nPriority);
	template<Object T> static void SafeUninit(T *&rpObject);
	static void SetEnablePriority(const int nPriority, const bool bEnable) { m_vEnablePriority[nPriority] = bEnable; }
	static bool GetEnablePriority(const int nPriority) { return m_vEnablePriority[nPriority]; }
	static bool IsDeathMessage(std::string_view message) { return message == NOTIFY_WHEN_DEATH; }

protected:
	static constexpr int FIRST_PRIORITY = 0;			// 全てのオブジェクトが更新・描画される前の優先順位
	static constexpr int DEFAULT_BG_PRIORITY = 1;		// 背景の優先順位
	static constexpr int DEFAULT_OBJ_PRIORITY = 2;		// オブジェクトの優先順位
	static constexpr int DEFAULT_EFFECT_PRIORITY = 3;	// エフェクト関連の優先順位
	static constexpr int DEFAULT_ADD_PRIORITY = 3;		// 加算合成関連の優先順位
	static constexpr int DEFAULT_SHADOW_PRIORITY = 4;	// 影関連の優先順位
	static constexpr int DEFAULT_3DUI_PRIORITY = 5;		// 3DUI関連の優先順位
	static constexpr int DEFAULT_2DUI_PRIORITY = 6;		// 2DUI関連の優先順位 (基本)
	static constexpr int FRONT_2DUI_PRIORITY = 7;		// 2DUI関連の優先順位 (手前)
	static constexpr int TOP_2DUI_PRIORITY = 8;			// 2DUI関連の優先順位 (最前面)
	static constexpr int FINALLY_PRIORITY = 9;			// 全てのオブジェクトが更新・描画された後の最終優先順位 (描画物は置かない)
	static constexpr std::string_view NOTIFY_WHEN_DEATH = "Death";			// 死んだ際に通知される文字列

	void Release(void);
	void SetRenderTarget(const CMRTManager::TARGET target) { m_target = target; }

private:
	static constexpr int MAX_OBJPRIORITY = FINALLY_PRIORITY + 1;	// 優先順位の総数

	void AddList(void);
	void RemoveList(void);
	void NotifyAllWhenDeath(void);

	inline static CObject *m_apTop[MAX_OBJPRIORITY] = { nullptr };		// 先頭オブジェクトへのポインタ
	inline static CObject *m_apCur[MAX_OBJPRIORITY] = { nullptr };		// 最後尾オブジェクトへのポインタ
	inline static int m_nNumAll = 0;	// オブジェクトの総数
	inline static std::vector<bool> m_vEnablePriority = std::vector<bool>(MAX_OBJPRIORITY, true);		// 各優先順位のフラグ
	mutable std::vector<IObserver*> m_vpObserver = {};		// 監視者リストへのポインタ
	CObject *m_pPrev = nullptr;			// 前のオブジェクトへのポインタ
	CObject *m_pNext= nullptr;			// 次のオブジェクトへのポインタ
	int m_nPriority = 0;			// 優先順位の位置
	int m_nCounterFrame = 0;		// フレームカウント
	TYPE m_type = TYPE::NONE;		// オブジェクトタイプ
	CMRTManager::TARGET m_target = CMRTManager::TARGET::SCENE;		// レンダーターゲット
	bool m_bDeath = false;			// 死亡フラグ
	bool m_bEnable = false;			// 有効フラグ
	std::vector<std::pair<D3DRENDERSTATETYPE, DWORD>> m_vBeforeRenderState;		// 描画前に設定されるレンダーステートの種類
	std::vector<std::pair<D3DRENDERSTATETYPE, DWORD>> m_vAfterRenderState;		// 描画後に設定されるレンダーステートの種類
};

//==================================================================================
// --- オブジェクトの検索処理 (タイプ指定 : 初めに見つかったポインタ) ---
//==================================================================================
template<class T> T *CObject::FindAnyObjectByType(void)
{
	T *pCast = nullptr;		// キャスト後のポインタ

	for (int nCntPriority = 0; nCntPriority < MAX_OBJPRIORITY; nCntPriority++)
	{ // 全プライオリティを検索
		pCast = FindAnyObjectByType<T>(nCntPriority);

		// ポインタがnullでなければ終了
		if (pCast != nullptr) break;
	}

	return pCast;
}

//==================================================================================
// --- オブジェクトの検索処理 (タイプ・優先順位指定 : 初めに見つかったポインタ) ---
//==================================================================================
template<class T> T *CObject::FindAnyObjectByType(const int nPriority)
{ // 範囲外ならアサーション
	assert(nPriority >= 0 && nPriority < MAX_OBJPRIORITY);

	CObject *pObject = m_apTop[nPriority];		// オブジェクトへのポインタ
	T *pCast = nullptr;		// キャスト後のポインタ

	while (pObject != nullptr)
	{ // オブジェクトへのポインタがnullではない間ループ
		CObject *pObjectNext = pObject->GetNext();		// 次のオブジェクトへのポインタ

		if (pObject->IsEnable()
			&& pObject->IsDeath() == false)
		{ // タイプが同じだった場合、ループ終了
			pCast = dynamic_cast<T *>(pObject);
			if (pCast != nullptr) break;
		}

		pObject = pObjectNext;		// ポインタを進める
	}

	// 検索結果を返す
	return pCast;
}

//==================================================================================
// --- オブジェクトの検索処理 (タイプ指定 : 見つかったポインタ全て) ---
//==================================================================================
template<class T> std::vector<T*> CObject::FindObjectsByType(void)
{
	std::vector<T*> vpObject;				// 見つかったオブジェクトへのポインタ

	for (int nCntPriority = 0; nCntPriority < MAX_OBJPRIORITY; nCntPriority++)
	{ // 全プライオリティを検索
		std::vector<T*> vpFind;		// 今回のプライオリティで見つかった配列

		// 検索
		vpFind = FindObjectsByType<T>(nCntPriority);

		// 配列の要素を挿入
		vpObject.insert(vpObject.end(), vpFind.begin(), vpFind.end());
	}

	// 検索結果を返す
	return vpObject;
}

//==================================================================================
// --- オブジェクトの検索処理 (優先順位, タイプ指定 : 見つかったポインタ全て) ---
//==================================================================================
template<class T> std::vector<T*> CObject::FindObjectsByType(const int nPriority)
{ // 範囲外ならアサーション
	assert(nPriority >= 0 && nPriority < MAX_OBJPRIORITY);

	CObject *pObject = m_apTop[nPriority];		// オブジェクトへのポインタ
	std::vector<T*> vpObject;					// 見つかったオブジェクトへのポインタ

	while (pObject != nullptr)
	{ // オブジェクトへのポインタがnullではない間ループ
		CObject *pObjectNext = pObject->GetNext();		// 次のオブジェクトへのポインタ

		if (pObject->IsEnable()
			&& pObject->IsDeath() == false)
		{ // タイプが同じだった場合、ポインタを追加
			T *pCast = dynamic_cast<T *>(pObject);
			if (pCast != nullptr) vpObject.push_back(pCast);
		}

		pObject = pObjectNext;		// ポインタを進める
	}

	// 検索結果を返す
	return vpObject;
}

//==================================================================================
// --- オブジェクトのnull参照防止終了処理 ---
//==================================================================================
template<Object T> static void CObject::SafeUninit(T *&rpObject)
{ // nullの場合スキップ
	if (rpObject == nullptr) return;

	rpObject->Uninit();
	rpObject = nullptr;
}
#endif