#include "rendering/resources/GraphicsPipeline.hpp"

#include "generic/Logger.hpp"
#include "rendering/GraphicsContext.hpp"

#include <SDL3/SDL_gpu.h>
#include <cstdint>

using namespace Cry;

GraphicsPipeline::GraphicsPipeline(
	const PipelineDesc& desc,
	RefCounted<GraphicsContext> context) {
	mGraphicsContextPtr = context;
	if (!mGraphicsContextPtr) {
		mGraphicsContextPtr = GraphicsContext::GetGraphicsContextPtr();
	}

	mGpuDevicePtr = mGraphicsContextPtr->GetGpuDevicePtr();

	std::vector<SDL_GPUVertexAttribute> attributes;
	attributes.reserve(desc.BufferLayout.size());

	std::uint32_t location = 0;
	std::uint32_t offset = 0;
	for (BufferLayout l : desc.BufferLayout) {
		attributes.push_back({
			.location = location,
			.buffer_slot = 0,
			.format = static_cast<SDL_GPUVertexElementFormat>(l),
			.offset = offset,
		});
		location++;
		offset += GetOffsetValue(l);
	}

	SDL_GPUVertexBufferDescription bufferDescs[1] = { {
		.slot = 0,
		.pitch = offset,
		.input_rate = static_cast<SDL_GPUVertexInputRate>(desc.InputRate),
		.instance_step_rate = 0,
	} };

	SDL_GPUColorTargetDescription colorDescs[1] = {};
	colorDescs[0].blend_state = {
		.src_color_blendfactor = SDL_GPU_BLENDFACTOR_SRC_ALPHA,
		.dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA,
		.color_blend_op = SDL_GPU_BLENDOP_ADD,
		.src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE,
		.dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA,
		.alpha_blend_op = SDL_GPU_BLENDOP_ADD,
		.enable_blend = true,
	};
	colorDescs[0].format = mGraphicsContextPtr->GetSwapchainFormat();

	SDL_GPUGraphicsPipelineCreateInfo info{
		.vertex_shader = desc.Vertex.GetShaderPtr(),
		.fragment_shader = desc.Fragment.GetShaderPtr(),
		.vertex_input_state = {
			.vertex_buffer_descriptions = bufferDescs,
			.num_vertex_buffers = 1,
			.vertex_attributes = attributes.data(),
			.num_vertex_attributes = static_cast<std::uint32_t>(attributes.size()),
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

	mPipelinePtr =
		Resource<SDL_GPUGraphicsPipeline>(SDL_CreateGPUGraphicsPipeline(mGpuDevicePtr, &info),
										  [device = mGpuDevicePtr](RefCounted<SDL_GPUGraphicsPipeline> type) mutable {
											  Logger::Log("Deallocating pipeline");
											  SDL_WaitForGPUIdle(device);
											  SDL_ReleaseGPUGraphicsPipeline(device, type);
										  });
}

GraphicsPipeline::~GraphicsPipeline() {}

Resource<SDL_GPUGraphicsPipeline> GraphicsPipeline::GetPipelinePtr() const {
	return mPipelinePtr;
}

std::uint32_t Cry::GraphicsPipeline::GetOffsetValue(
	BufferLayout layout) {
	constexpr std::uint32_t offsets[] = {
		0,
		sizeof(std::int32_t),
		sizeof(std::int32_t) * 2,
		sizeof(std::int32_t) * 3,
		sizeof(std::int32_t) * 4,

		sizeof(std::uint32_t),
		sizeof(std::uint32_t) * 2,
		sizeof(std::uint32_t) * 3,
		sizeof(std::uint32_t) * 4,

		sizeof(float),
		sizeof(float) * 2,
		sizeof(float) * 3,
		sizeof(float) * 4,

		sizeof(char) * 2,
		sizeof(char) * 4,

		sizeof(unsigned char) * 2,
		sizeof(unsigned char) * 4,

		sizeof(char) * 2,
		sizeof(char) * 4,

		sizeof(unsigned char) * 2,
		sizeof(unsigned char) * 4,

		sizeof(std::int16_t) * 2,
		sizeof(std::int16_t) * 4,

		sizeof(std::uint16_t) * 2,
		sizeof(std::uint16_t) * 4,

		sizeof(std::int16_t) * 2,
		sizeof(std::int16_t) * 4,

		sizeof(std::uint16_t) * 2,
		sizeof(std::uint16_t) * 4,

		sizeof(float),
		sizeof(float) * 2,
	};

	return offsets[static_cast<std::size_t>(layout)];
}
