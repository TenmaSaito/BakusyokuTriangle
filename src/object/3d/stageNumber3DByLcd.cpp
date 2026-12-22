//==================================================================================
// 
// ステージ上のLCDから浮かび上がる3D数値クラスのソースファイル [stageNumber3DByLcd.cpp]
// Author : TENMA SAITO
// Date   : 2026/12/22
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "object/3d/stageNumber3DByLcd.h"
#include "game/stage/stage.h"
#include "util/util.h"

//==================================================================================
// --- 生成処理 ---
//==================================================================================
CStageNumber3DByLcd *CStageNumber3DByLcd::Create(const LCD &lcd,
	const float fHeight,
	const Vector3 &rot,
	CStage *pStage,
	const int nValue)
{
	return Util::Create<CStageNumber3DByLcd>(lcd, fHeight, rot, pStage, nValue);
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CStageNumber3DByLcd::CStageNumber3DByLcd()
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CStageNumber3DByLcd::~CStageNumber3DByLcd()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CStageNumber3DByLcd::Init(const LCD &lcd,
	const float fHeight,
	const Vector3 &rot,
	CStage *pStage,
	const int nValue)
{ // ステージありきのクラスの為、nullの場合失敗
	if (pStage == nullptr) return E_FAIL;

	Vector3 pos = Vector3(0.0f, fHeight, 0.0f);	// 3D空間上の座標
	Vector2 size = VECTOR2_NULL;				// 3D空間上のサイズ
	const Vector3 &posOnLcd = lcd.pos;					// LCD上の座標
	const Vector2 &sizeOnLcd = lcd.size;				// LCD上のサイズ
	const Vector2 &sizeLcd = lcd.lcdSize;				// LCDのサイズ
	const Vector2 *pStageSize = pStage->GetSize();		// ステージのサイズ

	// LCD基準の座標を割合に変換
	pos.x = posOnLcd.x / sizeLcd.x;
	pos.z = posOnLcd.y / sizeLcd.y;

	// 求めた割合を3D空間に変換
	pos.x = (pos.x * pStageSize->x) - (pStageSize->x * 0.5f);
	pos.z = (pos.z * -pStageSize->y) + (pStageSize->y * 0.5f);
	
	// LCD基準のサイズを比率に変換後、3D空間のサイズを求める
	size.x = (lcd.size.x / sizeLcd.x) * pStageSize->x;
	size.y = (lcd.size.y / sizeLcd.y) * pStageSize->y;
	
	// 親クラスの初期化 + 角度・親設定
	HRESULT hr = CNumber3D::Init(pos, size, nValue);
	SetRotation(rot);
	SetParent(pStage->GetMatrix());
	return hr;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CStageNumber3DByLcd::Uninit(void)
{ // 親クラスの終了
	CNumber3D::Uninit();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CStageNumber3DByLcd::Update(void)
{ // 親クラスの更新
	CNumber3D::Update();
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CStageNumber3DByLcd::Draw(void)
{ // 親クラスの描画
	CNumber3D::Draw();
}
