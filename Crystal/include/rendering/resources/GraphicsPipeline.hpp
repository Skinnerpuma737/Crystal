#pragma once
#include <SDL3/SDL_gpu.h>
#include <vector>
#include "generic/RefCounter.hpp"
#include "rendering/resources/Shader.hpp"
#include <cstdint>
namespace Cry {
	class GraphicsContext;

	enum class VertexInputRate {
		Vertex = SDL_GPU_VERTEXINPUTRATE_VERTEX,
		Instance = SDL_GPU_VERTEXINPUTRATE_INSTANCE,
	};


	enum class BufferLayout {
		Invalid = SDL_GPU_VERTEXELEMENTFORMAT_INVALID,

		Int = SDL_GPU_VERTEXELEMENTFORMAT_INT,
		Int2 = SDL_GPU_VERTEXELEMENTFORMAT_INT2,
		Int3 = SDL_GPU_VERTEXELEMENTFORMAT_INT3,
		Int4 = SDL_GPU_VERTEXELEMENTFORMAT_INT4,

		UInt = SDL_GPU_VERTEXELEMENTFORMAT_UINT,
		UInt2 = SDL_GPU_VERTEXELEMENTFORMAT_UINT2,
		UInt3 = SDL_GPU_VERTEXELEMENTFORMAT_UINT3,
		UInt4 = SDL_GPU_VERTEXELEMENTFORMAT_UINT4,

		Float = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT,
		Float2 = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2,
		Float3 = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3,
		Float4 = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4,

		Byte2 = SDL_GPU_VERTEXELEMENTFORMAT_BYTE2,
		Byte4 = SDL_GPU_VERTEXELEMENTFORMAT_BYTE4,

		UByte2 = SDL_GPU_VERTEXELEMENTFORMAT_UBYTE2,
		UByte4 = SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4,

		Byte2Norm = SDL_GPU_VERTEXELEMENTFORMAT_BYTE2_NORM,
		Byte4Norm = SDL_GPU_VERTEXELEMENTFORMAT_BYTE4_NORM,

		UByte2Norm = SDL_GPU_VERTEXELEMENTFORMAT_UBYTE2_NORM,
		UByte4Norm = SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4_NORM,

		Short2 = SDL_GPU_VERTEXELEMENTFORMAT_SHORT2,
		Short4 = SDL_GPU_VERTEXELEMENTFORMAT_SHORT4,

		UShort2 = SDL_GPU_VERTEXELEMENTFORMAT_USHORT2,
		UShort4 = SDL_GPU_VERTEXELEMENTFORMAT_USHORT4,

		Short2Norm = SDL_GPU_VERTEXELEMENTFORMAT_SHORT2_NORM,
		Short4Norm = SDL_GPU_VERTEXELEMENTFORMAT_SHORT4_NORM,

		UShort2Norm = SDL_GPU_VERTEXELEMENTFORMAT_USHORT2_NORM,
		UShort4Norm = SDL_GPU_VERTEXELEMENTFORMAT_USHORT4_NORM,

		Half2 = SDL_GPU_VERTEXELEMENTFORMAT_HALF2,
		Half4 = SDL_GPU_VERTEXELEMENTFORMAT_HALF4,
	};



	struct PipelineDesc {
		Shader Fragment;
		Shader Vertex;
		SDL_GPUPrimitiveType Topology = SDL_GPUPrimitiveType::SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
		SDL_GPUDepthStencilState Depth = {};
		
		std::uint32_t Pitch;
		VertexInputRate InputRate = VertexInputRate::Vertex;

		std::vector<BufferLayout> BufferLayout;
	};
	class GraphicsPipeline {
	public:
		GraphicsPipeline(const PipelineDesc& desc, RefCounter<GraphicsContext> contextPtr = nullptr);
		virtual ~GraphicsPipeline();

		RefCounter<SDL_GPUGraphicsPipeline> GetPipelinePtr() const;
	private:
		std::uint32_t GetOffsetValue(BufferLayout layout);
		RefCounter<GraphicsContext> mGraphicsContextPtr = nullptr;
		RefCounter<SDL_GPUDevice> mGpuDevicePtr = nullptr;
		RefCounter<SDL_GPUGraphicsPipeline> mPipelinePtr = nullptr;
	};
}
