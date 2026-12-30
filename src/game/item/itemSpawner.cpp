//==================================================================================
// 
// アイテム生成クラスのソースファイル [itemSpawner.cpp]
// Author : TENMA SAITO
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/item/itemSpawner.h"
#include "game/item/item.h"
#include "game/stage/stage.h"
#include "util/enumUtil.h"
#include "math/rand.h"
#include "math/vec2math.h"
#include "math/vec3math.h"

//**********************************************************************************
// *** マクロ定義 ***
//**********************************************************************************
#define FIELD_DIVIDE

//**********************************************************************************
// *** 定数宣言 ***
//**********************************************************************************
namespace
{
	constexpr int ITEM_LIFE = 1;		// アイテムの体力
	constexpr int DIVIDE_HORIZONTAL = 5;	// フィールド分割(横)
	constexpr int DIVIDE_VERTICAL = 4;		// フィールド分割(縦)
	const Vector2 START_OFFSET = Vector2(75.0f, -50.0f);		// 設置開始位置のオフセット
}

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CItemSpawner::CItemSpawner() 
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CItemSpawner::~CItemSpawner()
{
}

//==================================================================================
// --- アイテム生成処理 ---
//==================================================================================
std::vector<std::pair<int, CItem *>> CItemSpawner::Generate(const int nNumItem,
	CField *pField, 
	const Vector3 &posPlayer,
	const std::span<const std::pair<int, CItem*>> vAlreadySpawnItem,
	const CItem::TYPE offset)
{
	CItem::TYPE nextType = offset;	// 出現させる食べ物の種類
	std::vector<std::pair<int, CItem*>> vItems;		// 生成したアイテムとそのインデックス
	Vector4 boader;		// 境界線
	Vector2 fieldSize = *pField->GetSize();		// フィールドのサイズ
	Vector2 blockSize = Vector2(fieldSize.x / static_cast<float>(DIVIDE_HORIZONTAL),
		fieldSize.y / static_cast<float>(DIVIDE_VERTICAL));		// 1ブロック当たりのサイズ
	Vector2 startPosition = Vector2(pField->GetPosition()->x - (fieldSize.x * 0.5f) + m_fSpawnFieldMargin + START_OFFSET.x,
		pField->GetPosition()->y + (fieldSize.y * 0.5f) - m_fSpawnFieldMargin + START_OFFSET.y);			// 位置計算開始位置

	// 境界線を計算
	boader.x = pField->GetPosition()->x + (fieldSize.x * 0.5f) - m_fSpawnFieldMargin;		// 右端
	boader.y = pField->GetPosition()->y + (fieldSize.y * 0.5f) - m_fSpawnFieldMargin;		// 上端
	boader.z = pField->GetPosition()->y - (fieldSize.y * 0.5f) + m_fSpawnFieldMargin;		// 下端
	boader.w = pField->GetPosition()->x - (fieldSize.x * 0.5f) + m_fSpawnFieldMargin;		// 左端

	// 指定のマスに既にアイテムが存在するか
	auto isUsed = [&](const int nIdxTest) -> bool
	{
		auto isSame = [nIdxTest](const auto &items) { return nIdxTest == items.first; };
		return std::ranges::any_of(vAlreadySpawnItem, isSame) || std::ranges::any_of(vItems, isSame);
	};

	// 指定のマスが設置できない場所か (一番下の行かつ、列が奇数)
	auto isOutside = [](const int nIdxHorizontal, const int nIdxVertical) -> bool
	{
		return nIdxVertical == DIVIDE_VERTICAL - 1 && nIdxHorizontal % 2 != 0;
	};

	// 指定のマスの位置を計算
	auto calcPosition = [&](const int nIdxHorizontal, const int nIdxVertical) -> Vector3
	{
		Vector3 spawnPosition = Vec2::ToVector3(startPosition);
		std::swap(spawnPosition.y, spawnPosition.z);		// YZを逆にする
		spawnPosition.x += blockSize.x * nIdxHorizontal;
		spawnPosition.z -= blockSize.y * nIdxVertical;
		if (nIdxHorizontal % 2 != 0) spawnPosition.z -= blockSize.y * 0.5f;		// 列が奇数の場合、半マス下げる
		return spawnPosition;
	};

	// アイテムの数分サイズを確保
	vItems.reserve(nNumItem);

	for (int nCntItem = 0; nCntItem < nNumItem; nCntItem++)
	{ // 引数の回数分アイテム生成
		CRand *pRand = CRand::GetInstance();		// 乱数生成機
		Vector3 pos;		// 生成位置
		int nCntTry = 0;	// 試行回数
		int nIdx = 0;		// 出現するインデックス
		bool bSuccess = false;		// 位置を決められたか

		while (nCntTry < m_nTryIfFailed)
		{ // 指定の回数失敗するまで繰り返し
			nCntTry++;		// 試行回数増加

			int nIdxHorizontal = pRand->Generate(0, DIVIDE_HORIZONTAL - 1);		// 右から何番目か
			int nIdxVertical = pRand->Generate(0, DIVIDE_VERTICAL - 1);			// 上から何番目か
			int nIdxTest = nIdxHorizontal + (nIdxVertical * DIVIDE_HORIZONTAL);		// 検証用インデックス

			// 設置できない場所か、既にアイテムが存在する場合はやり直し
			if (isOutside(nIdxHorizontal, nIdxVertical) || isUsed(nIdxTest)) continue;

			// 位置決め
			pos = calcPosition(nIdxHorizontal, nIdxVertical);

			// プレイヤーと近すぎた場合はやり直し
			if (Vec3::Length(pos, posPlayer) < m_fDistanceFromPlayer) continue;

			nIdx = nIdxTest;
			bSuccess = true;
			break;
		}

		if (bSuccess == false)
		{ // 位置の計算に失敗し続けた場合、空いているマスの中でプレイヤーから一番遠い場所に設置
			float fLengthMax = -1.0f;		// 一番遠いマスとの距離
			for (int nCntBlock = 0; nCntBlock < DIVIDE_HORIZONTAL * DIVIDE_VERTICAL; nCntBlock++)
			{
				const int nIdxHorizontal = nCntBlock % DIVIDE_HORIZONTAL;		// 右から何番目か
				const int nIdxVertical = nCntBlock / DIVIDE_HORIZONTAL;			// 上から何番目か
				if (isOutside(nIdxHorizontal, nIdxVertical) || isUsed(nCntBlock)) continue;

				const Vector3 posTest = calcPosition(nIdxHorizontal, nIdxVertical);		// 検証用の位置
				const float fLength = Vec3::Length(posTest, posPlayer);					// プレイヤーとの距離
				if (fLength <= fLengthMax) continue;

				// より遠いマスを保存
				fLengthMax = fLength;
				pos = posTest;
				nIdx = nCntBlock;
				bSuccess = true;
			}
		}

		// 空いているマスが一つも無い場合、これ以上設置できないため終了
		if (bSuccess == false) break;

		// アイテムを生成
		CItem *pItem = CItem::Create(pos,
			m_fItemRadius,
			ITEM_LIFE,
			nextType);

		// 監視と親を設定
		pItem->SetParent(pField->GetMatrix());

		// ポインタ登録
		vItems.push_back({ nIdx, pItem });

		nextType = EnumUtil::AddEnum(nextType, 1);		// 次に取得する食事の番号を更新
		if (nextType >= CItem::TYPE::MAX)
		{ // 最後まで行った場合は、最初に戻る
			nextType = EnumUtil::AddEnum(CItem::TYPE::NONE, 1);
		}
	}

	// 生成したアイテムのポインタ配列を返す
	return vItems;
}