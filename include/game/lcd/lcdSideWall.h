//==================================================================================
// 
// LCD側面の壁クラスのヘッダーファイル [lcdSideWall.h]
// Author : TENMA SAITO
// 
//==================================================================================
#ifndef _LCD_SIDE_WALL_H_		// インクルードガード
#define _LCD_SIDE_WALL_H_

//**********************************************************************************
// *** インクルードファイル ***
//**********************************************************************************
#include "game/stage/wall.h"

//**********************************************************************************
// *** LCD側面の壁クラス ***
//**********************************************************************************
class CLcdSideWall : public CWall
{
public:
	CLcdSideWall();
	~CLcdSideWall();

	static CLcdSideWall *Create(const Vector3 &pos,
		const Vector3 &rot,
		const Vector2 &size,
		const int nBlock);

	HRESULT Init(const Vector3 &pos,
		const Vector3 &rot,
		const Vector2 &size,
		const int nBlock);
	void Uninit(void) override;
	void Update(const ManagerContext::RenderContext &context) override;
	void Draw(const ManagerContext::RenderContext &context) override;
	static constexpr int GetDefaultPriority(void) { return CWall::GetDefaultPriority(); }	// 既定の優先順位を取得

private:
	std::array<Vector2, DEFAULT_VERTEX_NUM> m_aUV;		// UVアニメーションの座標
	int m_nBlock = 0;			// 分割数
	int m_nCounterFrame = 0;	// フレームカウント
};
#endif
