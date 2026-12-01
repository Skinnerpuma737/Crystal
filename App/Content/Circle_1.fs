cbuffer FrameData : register( b0, space1 ) {
	uint StartInstance;
	uint ShaderInstance;
	uint2 Padding;
	float4x4 Projection;
	float4x4 View;
}

struct Data {
	float Width;
	float Sector;
	uint Instances;
	uint Padding;
};

StructuredBuffer<Data> DataBuffer : register( t1, space2 );

struct Vertex {
	float4 Position : SV_Position;
	float2 UV : TEXCOORD0;
	float4 Color : COLOR0;
	uint InstanceID : SV_InstanceID;
};

Texture2D texture0 : register(t0, space2);
SamplerState sampler0 : register(s0, space2);

#define TAU 6.28318530718

float2 ToPolarCoords(float2 coord) {
	float d = length(coord);
	float angle = atan2(coord.y,coord.x);
	return float2(angle/TAU,d);
}

float4 main(Vertex input) : SV_TARGET {
	Data data = DataBuffer[ShaderInstance];
	float2 uv = input.UV;
	uv -= 0.5;
	uv *= 2.0;
	float2 polar = ToPolarCoords(uv);
	float alpha = 1-floor(polar.y);
	alpha *= floor(polar.y+(1.0/data.Width));
	polar.y = -polar.y;
	polar = frac(polar);

	float sector = floor(polar.x+data.Sector);
	alpha *= sector;
	polar.x *= data.Instances;
	polar.y *= data.Width;
	return texture0.Sample(sampler0, fmod(polar,1.0)) * float4(1,1,1,alpha) * input.Color;
}
