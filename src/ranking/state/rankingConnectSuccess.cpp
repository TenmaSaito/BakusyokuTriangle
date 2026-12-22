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
	constexpr std::string_view INFO_TEXTURE = "data/TEXTURE/tablet/ranking_info.png";	// 各順位の枠のテクスチャ
	constexpr int RANK_DIGIT = 1;			// 順位の桁数
	constexpr int SCORE_DIGIT = 8;			// スコアの桁数

	// 以下は倍率1.0での値
	const Vector2 INFO_SIZE = Vector2(640.0f, 128.0f);		// 枠の表示サイズ
	const Vector2 RANK_OFFSET = Vector2(128.0f, 6.0f);		// 枠の左上から見た順位の位置 (「位」の左)
	const Vector2 RANK_SIZE = Vector2(32.0f, 40.0f);		// 順位の表示サイズ
	const Vector2 SCORE_OFFSET = Vector2(140.0f, 60.0f);	// 枠の左上から見たスコアの位置 (「kcal!」の左)
	const Vector2 SCORE_SIZE = Vector2(280.0f, 52.0f);		// スコアの表示サイズ

	constexpr float TOP_RANK_SCALE = 1.0f;		// 1位の倍率
	constexpr float OTHER_RANK_SCALE = 0.9f;	// 2位以降の倍率 (1位と横に並ぶので、合計1.9以内に収める)
	constexpr float STATUS_BAR_HEIGHT = 50.0f;	// 上のステータスバーの高さ
	constexpr float SCREEN_MARGIN = 24.0f;		// 画面端からの余白
	constexpr float OTHER_RANK_TOP_MARGIN = 16.0f;	// ステータスバーから2位の枠までの余白
}

//**********************************************************************************
// *** 内部関数 ***
//**********************************************************************************
namespace
{
	//==================================================================================
	// --- 1順位分 (枠・順位・スコア) の生成処理 ---
	//==================================================================================
	CScore *CreateRankInfo(const int nIdxTexture, const Vector2 &leftTop, const float fScale, const int nRank, const int nScore)
	{
		// 枠を生成 (Object2Dは中心座標で配置、数値より奥に描画するため先に生成)
		const Vector2 infoSize = INFO_SIZE * fScale;		// 枠の表示サイズ
		CObject2DLcd::Info info = {};
		info.pos = Vector3(leftTop.x + infoSize.x * 0.5f, leftTop.y + infoSize.y * 0.5f, 0.0f);
		info.size = infoSize;
		info.texturePath = INFO_TEXTURE;
		CObject2DLcd::Create(info);

		// 順位を生成
		CScore::Create(nIdxTexture,
			Vector3(leftTop.x + RANK_OFFSET.x * fScale, leftTop.y + RANK_OFFSET.y * fScale, 0.0f),
			RANK_SIZE * fScale,
			RANK_DIGIT,
			nRank);

		// スコアを生成
		return CScore::Create(nIdxTexture,
			Vector3(leftTop.x + SCORE_OFFSET.x * fScale, leftTop.y + SCORE_OFFSET.y * fScale, 0.0f),
			SCORE_SIZE * fScale,
			SCORE_DIGIT,
			nScore);
	}
}

//==================================================================================
// --- 接続成功の開始処理 ---
//==================================================================================
void CRankingConnectSuccess::OnEnter(CRanking *pRanking)
{
	int nIdxTexture = CServiceLocator::GetTexture()->Register(NUMBER_TEXTURE);		// 数値のテクスチャインデックス
	const std::span<const int, MAX_RANKING> aScore = GetScore(pRanking);	// 各スコア
	const int nUserRank = GetRank(pRanking);		// ユーザーの順位

	// 1位を左下に生成
	{
		const Vector2 leftTop = Vector2(SCREEN_MARGIN,
			SCREEN_HEIGHT - SCREEN_MARGIN - INFO_SIZE.y * TOP_RANK_SCALE);		// 枠の左上
		CScore *pScore = CreateRankInfo(nIdxTexture, leftTop, TOP_RANK_SCALE, 1, aScore[0]);
		if (nUserRank == 0)
		{ // ユーザーの順位のスコアだった場合、ポインタを保存
			m_pUserScore = pScore;
		}
	}

	// 2位以降を右端に、ステータスバーの下から画面下まで均等に生成
	{
		const float fLeft = SCREEN_WIDTH - SCREEN_MARGIN - INFO_SIZE.x * OTHER_RANK_SCALE;	// 枠の左端
		const float fTop = STATUS_BAR_HEIGHT + OTHER_RANK_TOP_MARGIN;						// 2位の枠の上端
		const float fBottom = SCREEN_HEIGHT - SCREEN_MARGIN - INFO_SIZE.y * OTHER_RANK_SCALE;	// 最下位の枠の上端
		const float fStep = (fBottom - fTop) / (MAX_RANKING - 2);		// 枠の上端同士の間隔

		for (int nCntRank = 1; nCntRank < MAX_RANKING; nCntRank++)
		{
			const Vector2 leftTop = Vector2(fLeft, fTop + fStep * (nCntRank - 1));		// 枠の左上
			CScore *pScore = CreateRankInfo(nIdxTexture, leftTop, OTHER_RANK_SCALE, nCntRank + 1, aScore[nCntRank]);
			if (nUserRank == nCntRank)
			{ // ユーザーの順位のスコアだった場合、ポインタを保存
				m_pUserScore = pScore;
			}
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
