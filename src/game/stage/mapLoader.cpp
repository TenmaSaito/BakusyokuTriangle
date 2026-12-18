//==================================================================================
// 
// マップスクリプト読み込みクラスのソースファイル [mapLoader.cpp]
// Author : TENMA SAITO
// 
//==================================================================================
//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/stage/mapLoader.h"
#include "util/stringUtil.h"
#include "render/texture.h"
#include "ui/timer.h"
#include "ui/score.h"
#include "game/player/player.h"
#include "game/item/item.h"
#include "game/stage/stage.h"
#include "game/stage/wall.h"
#include "game/lcd/lcdSideWall.h"
#include "util/util.h"
#include "game/spring.h"
#include "render/xfile.h"
#include "render/shader.h"
#include "core/serviceLocator.h"
#include "render/renderer.h"

//==================================================================================
// --- コンストラクタ ---
//==================================================================================
CMapLoader::CMapLoader()
{
}

//==================================================================================
// --- デストラクタ ---
//==================================================================================
CMapLoader::~CMapLoader()
{
}

//==================================================================================
// --- スクリプト読み込み処理 ---
//==================================================================================
HRESULT CMapLoader::Load(std::string_view path)
{
	HRESULT hr = S_OK;		// 読み込み結果
	std::optional<std::string> line;		// 読み込んだ文字列
	std::vector<IParentable*> vpParentable;		// 親マトリックスの設定可能なオブジェクト
	CStage *pStage = nullptr;				// ステージへのポインタ

	if (Open(path) == false)
	{ // ファイルオープン失敗時
		return E_FAIL;
	}

	if (SeekScriptBegin() == false)
	{ // スクリプト開始キーワードが見つからなかった場合
		return E_FAIL;
	}

	while (1)
	{ // 各オブジェクトを配置
		// 文字列を一列読み込み
		line = ReadCleanLine();
		if (line.has_value() == false || IsScriptEnd(*line))
		{ // 読み込み終了
			break;
		}
		else if (StringUtil::Contains(*line, "TIMERSET"))
		{ // タイマーの設置キーワードの場合
			std::string sTexturePath;		// テクスチャのパス
			Vector3 pos = VECTOR3_NULL;		// 位置
			Vector2 size = VECTOR2_NULL;	// サイズ
			int nTime = 0;					// 制限時間
			int nIdxTexture = IResourceable::INVALID_RESOURCE_ID;	// テクスチャ無効値

			while (1)
			{ // タイマーの設置に必要な各情報を読み込み
				// コメント・タブスペースを消去した文字列を一列読み込み
				std::optional<std::string> data = ReadCleanLine();
				if (data.has_value() == false)
				{ // 終了キーワードが見つからないままファイルが終わった場合、中断
					break;
				}
				std::string &sLine = data.value();		// 読み込んだ文字列

				if (StringUtil::Contains(sLine, "END_TIMERSET"))
				{ // タイマーの情報が終了した場合、設置
					CTimer::Create(pos, size, Util::GetNumInt(nTime), nTime, m_pTexture->Register(sTexturePath));
					break;
				}
				else if (auto value = StringUtil::GetValue(sLine, "POS = "))
				{ // 位置の情報だった場合、読み込み
					pos = StringUtil::ToVector3(*value);
				}
				else if (auto value = StringUtil::GetValue(sLine, "SIZE = "))
				{ // サイズの情報だった場合、読み込み
					size = StringUtil::ToVector2(*value);
				}
				else if (auto value = StringUtil::GetValue(sLine, "TIME = "))
				{ // 制限時間の情報だった場合、読み込み
					nTime = StringUtil::ToInt(*value);
				}
				else if (auto value = StringUtil::GetValue(sLine, "TEXTURE_FILENAME = "))
				{ // テクスチャパス情報だった場合、コメント消去後読み込み
					std::string_view filename = *value;		// 見つかった文字列
					sTexturePath = filename;		// テクスチャのパスを保存
				}
			}
		}
		else if (StringUtil::Contains(*line, "SCORESET"))
		{ // スコアの設置キーワードの場合
			std::string sTexturePath;		// テクスチャのパス
			Vector3 pos = VECTOR3_NULL;		// 位置
			Vector2 size = VECTOR2_NULL;	// サイズ
			int nDigit = 0;					// 桁数

			while (1)
			{ // スコアの設置に必要な各情報を読み込み
				// コメント・タブスペースを消去した文字列を一列読み込み
				std::optional<std::string> data = ReadCleanLine();
				if (data.has_value() == false)
				{ // 終了キーワードが見つからないままファイルが終わった場合、中断
					break;
				}
				std::string &sLine = data.value();		// 読み込んだ文字列

				if (StringUtil::Contains(sLine, "END_SCORESET"))
				{ // スコアの情報が終了した場合、設置
					CScore::Create(m_pTexture->Register(sTexturePath), pos, size, nDigit);
					break;
				}
				else if (auto value = StringUtil::GetValue(sLine, "POS = "))
				{ // 位置の情報だった場合、読み込み
					pos = StringUtil::ToVector3(*value);
				}
				else if (auto value = StringUtil::GetValue(sLine, "SIZE = "))
				{ // サイズの情報だった場合、読み込み
					size = StringUtil::ToVector2(*value);
				}
				else if (auto value = StringUtil::GetValue(sLine, "DIGIT = "))
				{ // 桁数の情報だった場合、読み込み
					nDigit = StringUtil::ToInt(*value);
				}
				else if (auto value = StringUtil::GetValue(sLine, "TEXTURE_FILENAME = "))
				{ // テクスチャパス情報だった場合、読み込み
					sTexturePath = *value;		// テクスチャのパスを保存
				}
			}
		}
		else if (StringUtil::Contains(*line, "PLAYERSET"))
		{ // プレイヤーの設置キーワードの場合
			std::string sModelPath;			// モデルのパス
			Vector3 pos = VECTOR3_NULL;		// 位置
			float fRadius = 0.0f;			// 当たり判定の半径

			while (1)
			{ // プレイヤーの設置に必要な各情報を読み込み
				// コメント・タブスペースを消去した文字列を一列読み込み
				std::optional<std::string> data = ReadCleanLine();
				if (data.has_value() == false)
				{ // 終了キーワードが見つからないままファイルが終わった場合、中断
					break;
				}
				std::string &sLine = data.value();		// 読み込んだ文字列

				if (StringUtil::Contains(sLine, "END_PLAYERSET"))
				{ // プレイヤーの情報が終了した場合、設置
					CPlayer *pPlayer = CPlayer::Create(sModelPath.c_str(), pos, fRadius);
					vpParentable.push_back(pPlayer);
					break;
				}
				else if (auto value = StringUtil::GetValue(sLine, "POS = "))
				{ // 位置の情報だった場合、読み込み
					pos = StringUtil::ToVector3(*value);
				}
				else if (auto value = StringUtil::GetValue(sLine, "RADIUS = "))
				{ // 半径の情報だった場合、読み込み
					fRadius = StringUtil::ToFloat(*value);
				}
				else if (auto value = StringUtil::GetValue(sLine, "MODEL_FILENAME = "))
				{ // モデルパス情報だった場合、コメント消去後読み込み
					std::string_view filename = *value;		// 見つかった文字列
					sModelPath = filename;		// モデルのパスを保存
				}
			}
		}
		else if (StringUtil::Contains(*line, "FIELDSET"))
		{ // 床の設置キーワードの場合
			std::string sTexturePath;		// テクスチャのパス
			Vector3 pos = VECTOR3_NULL;		// 位置
			Vector2 size = VECTOR2_NULL;	// サイズ

			while (1)
			{ // 床の設置に必要な各情報を読み込み
				// コメント・タブスペースを消去した文字列を一列読み込み
				std::optional<std::string> data = ReadCleanLine();
				if (data.has_value() == false)
				{ // 終了キーワードが見つからないままファイルが終わった場合、中断
					break;
				}
				std::string &sLine = data.value();		// 読み込んだ文字列

				if (StringUtil::Contains(sLine, "END_FIELDSET"))
				{ // 床の情報が終了した場合、設置
					pStage = CStage::Create(pos, VECTOR3_NULL, size);
					pStage->BindTexture(CServiceLocator::GetRenderer()->GetTargetTexture(static_cast<int>(CMRTManager::TARGET::LCD)));
					break;
				}
				else if (auto value = StringUtil::GetValue(sLine, "POS = "))
				{ // 位置の情報だった場合、読み込み
					pos = StringUtil::ToVector3(*value);
				}
				else if (auto value = StringUtil::GetValue(sLine, "SIZE = "))
				{ // サイズの情報だった場合、読み込み
					size = StringUtil::ToVector2(*value);
				}
				else if (auto value = StringUtil::GetValue(sLine, "TEXTURE_FILENAME = "))
				{ // テクスチャパス情報だった場合、コメント消去後読み込み
					std::string_view filename = *value;		// 見つかった文字列
					sTexturePath = filename;		// テクスチャのパスを保存
				}
			}
		}
		else if (StringUtil::Contains(*line, "WALLSET"))
		{ // 壁の設置キーワードの場合
			std::string sTexturePath;		// テクスチャのパス
			Vector3 pos = VECTOR3_NULL;		// 位置
			Vector3 rot = VECTOR3_NULL;		// 角度
			Vector2 size = VECTOR2_NULL;	// サイズ
			int nBlock = 0;		// 次のアイテムの表示数

			while (1)
			{ // 壁の設置に必要な各情報を読み込み
				// コメント・タブスペースを消去した文字列を一列読み込み
				std::optional<std::string> data = ReadCleanLine();
				if (data.has_value() == false)
				{ // 終了キーワードが見つからないままファイルが終わった場合、中断
					break;
				}
				std::string &sLine = data.value();		// 読み込んだ文字列

				if (StringUtil::Contains(sLine, "END_WALLSET"))
				{ // 壁の情報が終了した場合、設置
					CWall *pWall = CWall::Create(pos, rot, size);
					pWall->BindTexture(m_pTexture->Register(sTexturePath));
					CLcdSideWall *pLcdWall = CLcdSideWall::Create(pos, rot, size, nBlock);
					pLcdWall->BindTexture(m_pTexture->Register("data/TEXTURE/foods/rice.png"));
					vpParentable.push_back(pWall);
					vpParentable.push_back(pLcdWall);
					break;
				}
				else if (auto value = StringUtil::GetValue(sLine, "POS = "))
				{ // 位置の情報だった場合、読み込み
					pos = StringUtil::ToVector3(*value);
				}
				else if (auto value = StringUtil::GetValue(sLine, "ROT = "))
				{ // 角度の情報だった場合、読み込み
					rot = StringUtil::ToVector3(*value);
				}
				else if (auto value = StringUtil::GetValue(sLine, "SIZE = "))
				{ // サイズの情報だった場合、読み込み
					size = StringUtil::ToVector2(*value);
				}
				else if (auto value = StringUtil::GetValue(sLine, "BLOCK = "))
				{ // サイズの情報だった場合、読み込み
					nBlock = StringUtil::ToInt(*value);
				}
				else if (auto value = StringUtil::GetValue(sLine, "TEXTURE_FILENAME = "))
				{ // テクスチャパス情報だった場合、コメント消去後読み込み
					std::string_view filename = *value;		// 見つかった文字列
					sTexturePath = filename;		// テクスチャのパスを保存
				}
			}
		}
		else if (StringUtil::Contains(*line, "END_SETSPRING") == false && StringUtil::Contains(*line, "SETSPRING"))
		{ // バネの設置キーワードの場合
			Vector3 pos = VECTOR3_NULL;		// 位置
			Vector3 vec = VECTOR3_UP;		// 跳ねる向き
			float fPower = 0.0f;			// 跳ねる強さ

			while (1)
			{ // バネの設置に必要な各情報を読み込み
				// コメント・タブスペースを消去した文字列を一列読み込み
				std::optional<std::string> data = ReadCleanLine();
				if (data.has_value() == false)
				{ // 終了キーワードが見つからないままファイルが終わった場合、中断
					break;
				}
				std::string &sLine = data.value();		// 読み込んだ文字列

				if (StringUtil::Contains(sLine, "END_SETSPRING"))
				{ // バネの情報が終了した場合、設置
					CSpring *pSpring = CSpring::Create(pos, vec, fPower);
					if (pSpring != nullptr) vpParentable.push_back(pSpring);
					break;
				}
				else if (auto value = StringUtil::GetValue(sLine, "POS = "))
				{ // 位置の情報だった場合、読み込み
					pos = StringUtil::ToVector3(*value);
				}
				else if (auto value = StringUtil::GetValue(sLine, "VEC = "))
				{ // 跳ねる向きの情報だった場合、読み込み
					vec = StringUtil::ToVector3(*value);
				}
				else if (auto value = StringUtil::GetValue(sLine, "POWER = "))
				{ // 跳ねる強さの情報だった場合、読み込み
					fPower = StringUtil::ToFloat(*value);
				}
			}
		}
		else if (StringUtil::Contains(*line, "END_PRELOAD") == false && StringUtil::Contains(*line, "PRELOAD"))
		{ // リソースの事前読み込みキーワードの場合
			while (1)
			{ // 読み込むリソースのパスを読み込み、即座に読み込む
				// コメント・タブスペースを消去した文字列を一列読み込み
				std::optional<std::string> data = ReadCleanLine();
				if (data.has_value() == false)
				{ // 終了キーワードが見つからないままファイルが終わった場合、中断
					break;
				}
				std::string &sLine = data.value();		// 読み込んだ文字列

				if (StringUtil::Contains(sLine, "END_PRELOAD"))
				{ // 事前読み込みの情報が終了
					break;
				}
				else if (auto value = StringUtil::GetValue(sLine, "TEXTURE_FILENAME = "))
				{ // テクスチャパスだった場合、読み込み
					if (m_pTexture != nullptr) m_pTexture->Register(*value);
				}
				else if (auto value = StringUtil::GetValue(sLine, "MODEL_FILENAME = "))
				{ // モデルパスだった場合、読み込み
					if (CXFile *pXFile = CServiceLocator::GetXFile()) pXFile->Register(*value);
				}
				else if (auto value = StringUtil::GetValue(sLine, "SHADER_FILENAME = "))
				{ // シェーダーパスだった場合、読み込み
					if (CShader *pShader = CServiceLocator::GetShader()) pShader->Register(*value);
				}
			}
		}
	}

	// ファイルを閉じる
	Close();

	if (pStage != nullptr)
	{ // ステージがnullでなければ、各オブジェクトの親に設定
		for (auto &pParentable : vpParentable)
		{
			pParentable->SetParent(pStage->GetMatrix());
		}
	}

	return hr;
}