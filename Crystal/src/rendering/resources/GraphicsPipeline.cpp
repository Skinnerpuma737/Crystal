#include "rendering/resources/GraphicsPipeline.hpp"
#include <SDL3/SDL_gpu.h>
#include "rendering/GraphicsContext.hpp"
#include "generic/Logger.hpp"

using namespace Cry;

GraphicsPipeline::GraphicsPipeline(const PipelineDesc& desc, RefCounter<GraphicsContext> context) {
	mGraphicsContextPtr = context;
	if (!mGraphicsContextPtr)
		mGraphicsContextPtr = GraphicsContext::GetGraphicsContextPtr();

	mGpuDevicePtr = mGraphicsContextPtr->GetGpuDevicePtr();

	SDL_GPUVertexBufferDescription bufferDescs[1] = {
		{
			.slot = 0,
			.pitch = desc.Pitch,
			.input_rate = static_cast<SDL_GPUVertexInputRate>(desc.InputRate),
			.instance_step_rate = 0,
		}
	};
	
	std::vector<SDL_GPUVertexAttribute> attributes;
	attributes.reserve(desc.BufferLayout.size());


	std::uint32_t location = 0;
	for (BufferLayout l : desc.BufferLayout) {
		attributes.push_back({
			.location = location,
			.buffer_slot = 0,
			.format = static_cast<SDL_GPUVertexElementFormat>(l),
			});
		location++;
	}

	SDL_GPUVertexAttribute attributes[2] = {
		{
			.location = 0,
			.buffer_slot = 0,
			.format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3,
			.offset = 0
		},
		{
			.location = 1,
			.buffer_slot = 0,
			.format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4,
			.offset = sizeof(float) * 3
		}
	};

	SDL_GPUColorTargetDescription colorDescs[1] = {};
	colorDescs[0].format = mGraphicsContextPtr->GetSwapchainFormat();

	SDL_GPUGraphicsPipelineCreateInfo info{
		.vertex_shader = desc.Vertex.GetShaderPtr(),
		.fragment_shader = desc.Fragment.GetShaderPtr(),
		.vertex_input_state = {
			.vertex_buffer_descriptions = bufferDescs,
			.num_vertex_buffers = 1,
			.vertex_attributes = attributes,
			.num_vertex_attributes = 2
		},
		.primitive_type = desc.Topology,
		.rasterizer_state = {
			.fill_mode = SDL_GPU_FILLMODE_FILL,
			.cull_mode = SDL_GPU_CULLMODE_BACK,
			.front_face = SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE,
		},
		.depth_stencil_state = desc.Depth,
		.target_info = {
			.color_target_descriptions = colorDescs,
			.num_color_targets = 1,
			.depth_stencil_format = SDL_GPU_TEXTUREFORMAT_D32_FLOAT_S8_UINT,
			.has_depth_stencil_target = false
		}
	};

	mPipelinePtr = RefCounter<SDL_GPUGraphicsPipeline>(SDL_CreateGPUGraphicsPipeline(mGpuDevicePtr, &info));
}


GraphicsPipeline::~GraphicsPipeline() {
	if (!mPipelinePtr || mPipelinePtr.GetReferenceCount() > 1)
		return;

	Logger::Log("Deallocating pipeline");
	SDL_WaitForGPUIdle(mGpuDevicePtr);
	SDL_ReleaseGPUGraphicsPipeline(mGpuDevicePtr, mPipelinePtr);
}

RefCounter<SDL_GPUGraphicsPipeline> GraphicsPipeline::GetPipelinePtr() const {
	return mPipelinePtr;
}

std::uint32_t Cry::GraphicsPipeline::GetOffsetValue(BufferLayout layout) {
	return std::uint32_t();
}
