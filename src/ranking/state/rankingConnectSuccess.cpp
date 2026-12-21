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
#include "core/serviceLocator.h"
#include "object/2d/object2DLcd.h"
#include "render/texture.h"
#include "ui/score.h"
#include "scene/ranking.h"

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr std::string_view NUMBER_TEXTURE = "data/TEXTURE/voltNumber003.png";	// 数値のテクスチャ
	constexpr int RANK_DIGIT = 1;			// 順位の桁数
	constexpr int SCORE_DIGIT = 8;			// スコアの桁数
	const Vector2 RANK_SIZE = Vector2(60.0f, 80.0f);		// 順位の表示サイズ
	const Vector2 SCORE_SIZE = Vector2(480.0f, 80.0f);		// スコアの表示サイズ
	constexpr float RANK_SPACE = 40.0f;		// 順位とスコアの間隔
	constexpr float LINE_SPACE = 110.0f;	// 各順位の行間
	constexpr float TOP_POS_Y = 100.0f;		// 1位のY座標
	constexpr std::string_view RANK_UNIT_TEXTURE = "data/TEXTURE/rank.png";		// 「位」文字のテクスチャ
	const Vector2 RANK_UNIT_SIZE = Vector2(60.0f, 80.0f);			// 「位」文字の表示サイズ
}

//==================================================================================
// --- 接続成功の開始処理 ---
//==================================================================================
void CRankingConnectSuccess::OnEnter(CRanking *pRanking)
{
	int nIdxTexture = CServiceLocator::GetTexture()->Register(NUMBER_TEXTURE);		// 数値のテクスチャインデックス
	const float fRowWidth = RANK_SIZE.x + RANK_UNIT_SIZE.x + RANK_SPACE + SCORE_SIZE.x;	// 行全体の幅
	const float fLeft = SCREEN_MIDDLE.x - fRowWidth * 0.5f;					// 行の左端
	const std::span<const int, MAX_RANKING> aScore = GetScore(pRanking);	// 各スコア

	for (int nCntRank = 0; nCntRank < MAX_RANKING; nCntRank++)
	{
		float fPosY = TOP_POS_Y + LINE_SPACE * nCntRank;		// 行のY座標 (上端)

		// 順位を生成
		CScore::Create(nIdxTexture,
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
		CObject2DLcd::Create(rankUnit);

		// スコアを生成
		CScore *pScore = CScore::Create(nIdxTexture,
			Vector3(fLeft + RANK_SIZE.x + RANK_UNIT_SIZE.x + RANK_SPACE, fPosY, 0.0f),
			SCORE_SIZE,
			SCORE_DIGIT,
			aScore[nCntRank]);
		if (GetRank(pRanking) == nCntRank)
		{ // ユーザーの順位のスコアだった場合、ポインタを保存
			m_pUserScore = pScore;
		}
	}
}

//==================================================================================
// --- 接続成功の更新処理 ---
//==================================================================================
void CRankingConnectSuccess::OnUpdate(CRanking *pRanking)
{
	if (m_pUserScore != nullptr)
	{
		if ((m_nCounterFrame % 60) / 30 == 0)
		{
			m_pUserScore->SetEnable(false);
		}
		else
		{
			m_pUserScore->SetEnable(true);
		}
	}
	m_nCounterFrame++;
}

//==================================================================================
// --- 接続成功の終了処理 ---
//==================================================================================
void CRankingConnectSuccess::OnExit(CRanking *pRanking)
{
}
