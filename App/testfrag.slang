

struct VertexInput {
	float3 Position : POSITION0;
	float4 Color : COLOR0;
};

struct VertexOutput {
	float4 Position : SV_Position;
	float4 Color : COLOR0;
};

[shader("fragment")]
float4 main(VertexOutput input) : SV_Target {
	return input.Color;
}
