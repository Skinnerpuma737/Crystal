struct Vertex {
	float4 Position : SV_Position;
	float2 UV : TEXCOORD0;
	float4 Color : COLOR0;
	uint InstanceID : SV_InstanceID;
};

Texture2D texture0 : register(t0, space2);
SamplerState sampler0 : register(s0, space2);
float4 main(Vertex input) : SV_TARGET {
	return texture0.Sample(sampler0, input.UV) * input.Color;
}
