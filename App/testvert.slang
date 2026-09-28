struct VertexInput {
	float3 Position : POSITION0;
	float4 Color : COLOR0;
};

struct VertexOutput {
	float4 Position : SV_Position;
	float4 Color : COLOR0;
};

[shader("vertex")]
VertexOutput main(VertexInput input) {
	VertexOutput out;
	out.Position = float4(input.Position,1.0);
	out.Color = input.Color;
	return out;
}