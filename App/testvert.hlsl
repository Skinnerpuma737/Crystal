cbuffer FrameData : register(b0,space1) {
	float4x4 projection;
	float4x4 view;
}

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

//[shader("vertex")]
VertexOutput main(VertexInput input) {
	VertexOutput output;
	output.Position = float4(input.Position,1.0);
	output.Position = mul(view, output.Position);
	output.Position = mul(projection, output.Position);
	output.Color = input.Color;
	output.UV = input.UV;
	return output;
}
