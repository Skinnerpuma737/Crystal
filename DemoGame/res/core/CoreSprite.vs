cbuffer FrameData : register( b0, space1 ) {
	uint StartInstance;
	uint StartShader
	uint2 Padding;
	float4x4 Projection;
	float4x4 View;
}

struct InstanceData {
	float4x4 Transform;
	float4 SrcRect;
	float4 Tint;
};

StructuredBuffer<InstanceData> Instances : register( t0, space0 );

struct Vertex {
	float4 Position : SV_Position;
	float2 UV : TEXCOORD0;
	float4 Color : COLOR0;
	uint InstanceID : SV_InstanceID;
};

static float2 Quad[4] = {
	float2(0,0),
	float2(1,0),
	float2(1,1),
	float2(0,1)
};

static uint Indices[6] = {
	0,1,2,
	2,3,0
};

Vertex main(uint vertex : SV_VertexID, uint instID : SV_InstanceID) {
	Vertex output;

	output.InstanceID = instID + StartInstance;
	InstanceData instance = Instances[output.InstanceID];
	float2 pos = Quad[Indices[vertex%6]] - float2(0.5,0.5);
	float2 uvs[4] = {
		float2(instance.SrcRect.r, instance.SrcRect.g + instance.SrcRect.a),
		float2(instance.SrcRect.r + instance.SrcRect.b, instance.SrcRect.g + instance.SrcRect.a),
		float2(instance.SrcRect.r + instance.SrcRect.b, instance.SrcRect.g),
		float2(instance.SrcRect.r, instance.SrcRect.g),
	};

	output.UV = uvs[Indices[vertex%6]];
	output.Color = instance.Tint;

	output.Position = float4(pos.r,pos.g,0.0,1.0);
	output.Position = mul(instance.Transform, output.Position);
	output.Position = mul(View, output.Position);
	output.Position = mul(Projection, output.Position);

	return output;
}

