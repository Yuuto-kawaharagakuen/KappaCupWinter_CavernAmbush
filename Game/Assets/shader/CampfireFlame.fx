struct SPSIn
{
	float4 pos : SV_POSITION;
	float3 normal : NORMAL;
	float3 tangent  : TANGENT;
	float3 biNormal : BINORMAL;
	float2 uv : TEXCOORD0;
};

cbuffer FlameCb : register(b1)
{
	float flameTime;
	float flameSeed;
	float flameEmission;
	float flamePad;
};

static const float FLAME_DEPTH_PULL = 80.0f;

#include "ModelVSCommon.h"

SPSIn VSMainCore(SVSIn vsIn, float4x4 mWorldLocal, uniform bool isUsePreComputedVertexBuffer)
{
	SPSIn psIn;
	psIn.pos = CalcVertexPositionInWorldSpace(vsIn.pos, mWorldLocal, isUsePreComputedVertexBuffer);
	float4 viewPos = mul(mView, psIn.pos);
	psIn.pos = mul(mProj, viewPos);
	float pull = min(FLAME_DEPTH_PULL * saturate(vsIn.uv.y) / max(length(viewPos.xyz), 1.0f), 0.5f);
	float4 pulledPos = mul(mProj, float4(viewPos.xyz * (1.0f - pull), 1.0f));
	psIn.pos.z = pulledPos.z / pulledPos.w * psIn.pos.w;
	CalcVertexNormalTangentBiNormalInWorldSpace(
		psIn.normal,
		psIn.tangent,
		psIn.biNormal,
		mWorldLocal,
		vsIn.normal,
		vsIn.tangent,
		vsIn.biNormal,
		isUsePreComputedVertexBuffer
	);
	psIn.uv = vsIn.uv;
	return psIn;
}

float Hash(float2 p)
{
	float3 q = frac(float3(p.xyx) * 0.1031f);
	q += dot(q, q.yzx + 33.33f);
	return frac((q.x + q.y) * q.z);
}

float Noise(float2 p)
{
	float2 i = floor(p);
	float2 f = frac(p);
	f = f * f * (3.0f - 2.0f * f);
	float a = Hash(i);
	float b = Hash(i + float2(1.0f, 0.0f));
	float c = Hash(i + float2(0.0f, 1.0f));
	float d = Hash(i + float2(1.0f, 1.0f));
	return lerp(lerp(a, b, f.x), lerp(c, d, f.x), f.y);
}

float Fbm(float2 p)
{
	float value = 0.0f;
	float weight = 0.5f;
	for (int i = 0; i < 4; i++) {
		value += Noise(p) * weight;
		p = float2(p.x * 1.6f + p.y * 1.2f, p.y * 1.6f - p.x * 1.2f);
		weight *= 0.5f;
	}
	return value;
}

float4 PSMain(SPSIn psIn) : SV_Target0
{
	float x = psIn.uv.x * 2.0f - 1.0f;
	float y = saturate(psIn.uv.y);
	float2 seed = float2(flameSeed * 17.3f, flameSeed * 9.1f);

	float sway = Fbm(float2(flameTime * 0.9f, y * 1.3f - flameTime * 1.1f) + seed) - 0.47f;
	x += sway * y * 0.9f;
	float curl = Fbm(float2(x * 2.2f, y * 2.6f - flameTime * 2.4f) + seed.yx) - 0.47f;
	x += curl * (0.15f + y * 0.75f);

	float lick = Fbm(float2(x * 3.4f, y * 2.2f - flameTime * 2.9f) + seed);
	float width = 0.62f * pow(saturate(1.0f - y), 0.75f) * smoothstep(-0.12f, 0.2f, y);
	float body = 1.0f - abs(x) / max(width, 0.001f);
	float heat = saturate(body * 1.25f + 0.1f) - lick * (0.2f + y * 1.45f) * 0.95f;
	heat = saturate(heat * 1.7f);
	heat *= smoothstep(0.0f, 0.1f, y) * smoothstep(1.0f, 0.6f, y) * smoothstep(1.0f, 0.85f, abs(psIn.uv.x * 2.0f - 1.0f));

	float3 color = float3(1.0f, 0.16f, 0.02f) * smoothstep(0.0f, 0.35f, heat);
	color = lerp(color, float3(1.0f, 0.4f, 0.05f), smoothstep(0.2f, 0.65f, heat));
	color = lerp(color, float3(1.0f, 0.72f, 0.22f), smoothstep(0.65f, 1.1f, heat));
	float strength = smoothstep(0.0f, 0.3f, heat);
	clip(strength - 0.004f);
	return float4(color * strength * flameEmission, 1.0f);
}