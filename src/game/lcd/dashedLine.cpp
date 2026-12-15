//==================================================================================
// 
// LCD用点線クラスのソースファイル [dashedLine.cpp]
// Author : TENMA SAITO
// Date   : 2026/12/15
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/lcd/dashedLine.h"
#include "core/serviceLocator.h"
#include "render/texture.h"
#include "math/vec3math.h"
#include "math/vec2math.h"
#include "util/util.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr std::string_view DASHEDLINE_TEXTUREPATH = "data/TEXTURE/tablet/dashed_line.png";		// 破線用テクスチャ
}

//==================================================================================
// --- 生成処理 ---
//==================================================================================
CDashedLine *CDashedLine::Create(const Vector3 &start, const Vector3 &end, const Vector2 &oneLineSize)
{
	return Util::Create<CDashedLine>(start, end, oneLineSize);
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CDashedLine::CDashedLine(const int nPriority) : CObject2DLcd(nPriority)
{ // タイプ指定
	SetType(TYPE::LCD_DASHEDLINE);
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CDashedLine::~CDashedLine()
{
}

//==================================================================================
// --- 初期化処理 ---
//==================================================================================
HRESULT CDashedLine::Init(const Vector3 &start, const Vector3 &end, const Vector2 &oneLineSize)
{ // 引数保存
	m_start = start;
	m_end = end;
	m_oneLineSize = oneLineSize;

	HRESULT hr = S_OK;				// 処理結果
	Vector3 len = end - start;
	float fLength = D3DXVec3Length(&len);		// 始点と終点の長さ
	float fRaito = fLength / oneLineSize.x;
	float fAngle = Vec2::Direction(Vec3::ToVector2(end), Vec3::ToVector2(start)) + HALF_PI;

	// 初期化
	hr = CObject2DLcd::Init(Vec3::Middle(start, end), Vector2(fLength, oneLineSize.y));
	SetRotation(Vector3(0.0f, fAngle, 0.0f));
	SetUV(std::array{ Vector2(0.0f, 0.0f), Vector2(fRaito, 0.0f), Vector2(0.0f, 1.0f), Vector2(fRaito, 1.0f) });
	BindTexture(CServiceLocator::GetTexture()->Register(DASHEDLINE_TEXTUREPATH));
	return hr;
}

//==================================================================================
// --- 終了処理 ---
//==================================================================================
void CDashedLine::Uninit(void)
{ // 親クラスの終了
	CObject2DLcd::Uninit();
}

//==================================================================================
// --- 更新処理 ---
//==================================================================================
void CDashedLine::Update(const ManagerContext::RenderContext &context)
{ // 親クラスの更新
	CObject2DLcd::Update(context);
}

//==================================================================================
// --- 描画処理 ---
//==================================================================================
void CDashedLine::Draw(const ManagerContext::RenderContext &context)
{ // 親クラスの描画
	CObject2DLcd::Draw(context);
}

//==================================================================================
// --- 始点設定処理 ---
//==================================================================================
void CDashedLine::SetStart(const Vector3 &start)
{ // 引数保存
	m_start = start;

	// 各値を計算
	Vector3 len = m_end - m_start;
	float fLength = D3DXVec3Length(&len);		// 始点と終点の長さ
	float fRaito = fLength / m_oneLineSize.x;
	float fAngle = Vec2::Direction(Vec3::ToVector2(m_end), Vec3::ToVector2(m_start)) + HALF_PI;

	// 各パラメータを設定
	SetPosition(Vec3::Middle(m_start, m_end));
	SetSize(Vector2(fLength, m_oneLineSize.y));
	SetRotation(Vector3(0.0f, fAngle, 0.0f));
	SetUV(std::array{ Vector2(0.0f, 0.0f), Vector2(fRaito, 0.0f), Vector2(0.0f, 1.0f), Vector2(fRaito, 1.0f) });
}

//==================================================================================
// --- 終点設定処理 ---
//==================================================================================
void CDashedLine::SetEnd(const Vector3 &end)
{// 引数保存
	m_end = end;

	// 各値を計算
	Vector3 len = m_end - m_start;
	float fLength = D3DXVec3Length(&len);		// 始点と終点の長さ
	float fRaito = fLength / m_oneLineSize.x;
	float fAngle = Vec2::Direction(Vec3::ToVector2(m_end), Vec3::ToVector2(m_start)) + HALF_PI;

	// 各パラメータを設定
	SetPosition(Vec3::Middle(m_start, m_end));
	SetSize(Vector2(fLength, m_oneLineSize.y));
	SetRotation(Vector3(0.0f, fAngle, 0.0f));
	SetUV(std::array{ Vector2(0.0f, 0.0f), Vector2(fRaito, 0.0f), Vector2(0.0f, 1.0f), Vector2(fRaito, 1.0f) });
}