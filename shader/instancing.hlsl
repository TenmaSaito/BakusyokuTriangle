//==================================================================================
// 
// インスタンシング描画用のシェーダーファイル [instancing.hlsl]
// Author : TENMA SAITO
// 
//==================================================================================
//**********************************************************************************
// *** パラメータ宣言 ***
//**********************************************************************************
float4x4 g_mParent;			// 親行列
float4x4 g_mViewProj;		// 座標変換行列
float3 g_vCamUp;			// カメラの上ベクトル
float3 g_vCamRight;			// カメラの右ベクトル
float g_fCurrentFrame;		// インスタンシングを開始してから経過したフレーム数
bool g_bParent;				// 親がいるか
texture g_texture;			// テクスチャ

//**********************************************************************************
// *** テクスチャサンプラー ***
//**********************************************************************************
sampler texSampler = sampler_state
{
	Texture = <g_texture>;
	MinFilter = LINEAR; 
	MagFilter = LINEAR; 
	MipFilter = LINEAR;
	AddressU = CLAMP; 
	AddressV = CLAMP;
};

//**********************************************************************************
// *** 頂点シェーダーで受け取る情報構造体 ***
//**********************************************************************************
struct VS_INPUT
{
	// VERTEX_GEOMETRY
	float3 posVtx : POSITION0;		// 頂点座標
	float2 tex : TEXCOORD0;			// テクスチャ座標

	// VERTEX_INSTANCE
	float3 posWorld : POSITION1;	// 絶対座標
	float3 move : TEXCOORD1;		// 移動量
	float fRadius : TEXCOORD2;		// 半径
	float fSpawnFrame : TEXCOORD4;	// 出現フレーム
	float4 col : COLOR0;			// 色
	float fLife : TEXCOORD5;		// 体力
	float fRadiusDecrease : TEXCOORD6;	// 半径の減少係数
};

//**********************************************************************************
// *** 頂点シェーダーで出力する情報構造体 ***
//**********************************************************************************
struct VS_OUTPUT
{
	float4 pos : POSITION;		// 位置
	float4 col : COLOR;			// 頂点カラー
	float2 tex : TEXCOORD0;		// テクスチャ座標
};

//==================================================================================
// --- 頂点シェーダー処理 ---
//==================================================================================
VS_OUTPUT VS_Main(VS_INPUT input)
{
	VS_OUTPUT output;		// 出力するデータ
	float t = g_fCurrentFrame - input.fSpawnFrame;
	float fRadius = input.fRadius - (input.fRadiusDecrease * t);		// 半径
	fRadius *= step(t, input.fLife) * step(0.0f, fRadius);
	float3 center = input.posWorld + input.move * t;

	// 頂点計算
	float3 pos = center
		+ g_vCamRight * (input.posVtx.x * fRadius)
		+ g_vCamUp * (input.posVtx.y * fRadius);
	output.pos = mul(float4(pos, 1.0f), g_mViewProj);

	// 頂点カラー
	output.col = input.col;

	// 寿命に合わせて透明にする (fLife は Set で 1 以上を保証)
	output.col.a *= saturate(1.0f - t / input.fLife);

	// テクスチャ座標
	output.tex = input.tex;
	return output;
}

//==================================================================================
// --- ピクセルシェーダー処理 ---
//==================================================================================
float4 PS_Main(VS_OUTPUT input) : COLOR0
{
	return tex2D(texSampler, input.tex) * input.col;
}

//==================================================================================
// --- シェーダーのコンパイル ---
//==================================================================================
technique Instancing
{
	pass P0
	{ // シェーダー
		VertexShader = compile vs_3_0 VS_Main();
		PixelShader = compile ps_3_0 PS_Main();
	}
}