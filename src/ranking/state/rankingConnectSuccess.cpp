//==================================================================================
// 
// ランキングの接続成功ステートのソースファイル [rankingConnectSuccess.cpp]
// Author : TENMA SAITO
// Date   : 2026/12/21
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "ranking/state/rankingConnectSuccess.h"
#include "ranking/state/rankingEnding.h"
#include "core/manager.h"
#include "core/serviceLocator.h"
#include "input/inputKeyboard.h"
#include "input/joypad.h"
#include "object/2d/object2DLcd.h"
#include "lcd/pushNotification.h"
#include "render/texture.h"
#include "ui/score.h"
#include "scene/ranking.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr std::string_view HEADER_TEXTURE = "data/TEXTURE/tablet/ranking/info.png";	// 見出しのテクスチャ
	const Vector3 HEADER_POS = Vector3(640.0f, 135.0f, 0.0f);		// 見出しの位置
	const Vector2 HEADER_SIZE = Vector2(800.0f, 133.0f);			// 見出しの表示サイズ
	constexpr std::string_view NUMBER_TEXTURE = "data/TEXTURE/voltNumber003.png";	// 数値のテクスチャ
	constexpr int RANK_DIGIT = 1;			// 順位の桁数
	constexpr int SCORE_DIGIT = 8;			// スコアの桁数
	const Vector2 RANK_SIZE = Vector2(60.0f, 80.0f);		// 順位の表示サイズ
	const Vector2 SCORE_SIZE = Vector2(480.0f, 80.0f);		// スコアの表示サイズ
	constexpr float RANK_SPACE = 40.0f;		// 順位とスコアの間隔
	constexpr float LINE_SPACE = 98.0f;	// 各順位の行間
	constexpr float TOP_POS_Y = 215.0f;		// 1位のY座標
	constexpr std::string_view RANK_UNIT_TEXTURE = "data/TEXTURE/rank.png";		// 「位」文字のテクスチャ
	const Vector2 RANK_UNIT_SIZE = Vector2(60.0f, 80.0f);			// 「位」文字の表示サイズ
	constexpr std::string_view SCORE_UNIT_TEXTURE = "data/TEXTURE/tablet/kcal.png";		// スコアの単位 (kcal) のテクスチャ
	const Vector2 SCORE_UNIT_SIZE = Vector2(111.0f, 61.0f);			// スコアの単位の表示サイズ
	constexpr float SCORE_UNIT_SPACE = 10.0f;			// スコアと単位の間隔
	constexpr float SCORE_UNIT_BOTTOM_MARGIN = 4.0f;	// 単位の下端の余白 (数字の下端に揃える)
}

//==================================================================================
// --- 接続成功の開始処理 ---
//==================================================================================
void CRankingConnectSuccess::OnEnter(CRanking *pRanking)
{
	int nIdxTexture = CServiceLocator::GetTexture()->Register(NUMBER_TEXTURE);		// 数値のテクスチャインデックス
	const float fRowWidth = RANK_SIZE.x + RANK_UNIT_SIZE.x + RANK_SPACE + SCORE_SIZE.x + SCORE_UNIT_SPACE + SCORE_UNIT_SIZE.x;	// 行全体の幅
	const float fLeft = SCREEN_MIDDLE.x - fRowWidth * 0.5f;					// 行の左端
	const std::span<const int, MAX_RANKING> aScore = GetScore(pRanking);	// 各スコア

	// 接続成功時の通知を出す
	CPushNotification::Create(CPushNotification::NOTIFY::SUCCESS,
		Vector3(SCREEN_MIDDLE.x, -80.0f, 0.0f),
		Vector2(850.0f, 160.0f),
		220.0f);

	// 見出しを生成 (終了時に破棄するため、ポインタを保存)
	m_vpDisplay.push_back(CObject2DLcd::Create(CObject2DLcd::Info{ HEADER_POS, HEADER_SIZE, HEADER_TEXTURE }));

	for (int nCntRank = 0; nCntRank < MAX_RANKING; nCntRank++)
	{
		float fPosY = TOP_POS_Y + LINE_SPACE * nCntRank;		// 行のY座標 (上端)

		// 順位を生成
		CScore *pRank = CScore::Create(nIdxTexture,
			Vector3(fLeft, fPosY, 0.0f),
			RANK_SIZE,
			RANK_DIGIT,
			nCntRank + 1);

		// 「位」の文字を生成 (Object2Dは中心座標で配置)
		CObject2DLcd::Info rankUnit = {};
		rankUnit.pos = Vector3(fLeft + RANK_SIZE.x + RANK_UNIT_SIZE.x * 0.5f,
			fPosY + RANK_UNIT_SIZE.y * 0.5f,
			0.0f);
		rankUnit.size = RANK_UNIT_SIZE;
		rankUnit.texturePath = RANK_UNIT_TEXTURE;
		CObject2DLcd *pRankUnit = CObject2DLcd::Create(rankUnit);

		// スコアを生成
		CScore *pScore = CScore::Create(nIdxTexture,
			Vector3(fLeft + RANK_SIZE.x + RANK_UNIT_SIZE.x + RANK_SPACE, fPosY, 0.0f),
			SCORE_SIZE,
			SCORE_DIGIT,
			aScore[nCntRank]);

		// スコアの単位を生成 (Object2Dは中心座標で配置)
		CObject2DLcd::Info scoreUnit = {};
		scoreUnit.pos = Vector3(fLeft + fRowWidth - SCORE_UNIT_SIZE.x * 0.5f,
			fPosY + SCORE_SIZE.y - SCORE_UNIT_BOTTOM_MARGIN - SCORE_UNIT_SIZE.y * 0.5f,
			0.0f);
		scoreUnit.size = SCORE_UNIT_SIZE;
		scoreUnit.texturePath = SCORE_UNIT_TEXTURE;
		CObject2DLcd *pScoreUnit = CObject2DLcd::Create(scoreUnit);

		// 終了時に破棄するため、ポインタを保存
		m_vpDisplay.insert(m_vpDisplay.end(), { pRank, pRankUnit, pScore, pScoreUnit });

		if (GetRank(pRanking) == nCntRank)
		{ // ユーザーの順位のスコアだった場合、ポインタを保存
			m_pUserScore = pScore;
			m_pUserScoreUnit = pScoreUnit;
		}
	}
}

//==================================================================================
// --- 接続成功の更新処理 ---
//==================================================================================
void CRankingConnectSuccess::OnUpdate(CRanking *pRanking)
{
	const bool bVisible = (m_nCounterFrame % 60) / 30 != 0;		// 点滅の表示状態
	if (m_pUserScore != nullptr) m_pUserScore->SetEnable(bVisible);
	if (m_pUserScoreUnit != nullptr) m_pUserScoreUnit->SetEnable(bVisible);
	m_nCounterFrame++;

	CInputKeyboard *pKeyboard = CServiceLocator::GetInputKeyboard();
	CJoypad *pJoypad = CServiceLocator::GetJoypad();

	if ((pKeyboard->GetTrigger(DIK_RETURN)
		|| pJoypad->GetTrigger(CJoypad::KEY::A)
		|| pJoypad->GetTrigger(CJoypad::KEY::START))
		&& CManager::GetInstance()->IsTransition() == false)
	{ // 遷移中でなく、Enterが押されたら終了演出へ
		m_pMachine->ChangeState(std::make_unique<CRankingEnding>());
	}
}

//==================================================================================
// --- 接続成功の終了処理 ---
//==================================================================================
void CRankingConnectSuccess::OnExit(CRanking *pRanking)
{ // ランキング表示を破棄
	for (CObject *&rpDisplay : m_vpDisplay)
	{
		CObject::SafeUninit(rpDisplay);
	}
	m_vpDisplay.clear();
	m_pUserScore = nullptr;
	m_pUserScoreUnit = nullptr;
}
