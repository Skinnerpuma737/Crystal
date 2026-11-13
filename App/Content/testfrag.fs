struct VertexInput {
	float3 Position : POSITION0;
	float2 UV : TEXCOORD0;
	float4 Color : COLOR0;
};

struct VertexOutput {
	float4 Position : SV_POSITION;
	float2 UV : TEXCOORD0;
	float4 Color : COLOR0;
};

Texture2D texture0 : register(t0, space2);
SamplerState sampler0 : register(s0, space2);
float4 main(VertexOutput input) : SV_Target {
//	return float4(input.UV.x,input.UV.y,0,1);
	return texture0.Sample(sampler0,input.UV);
}
