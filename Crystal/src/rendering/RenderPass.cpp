#include "rendering/RenderPass.hpp"

#include "SDL3/SDL_gpu.h"
#include "generic/Logger.hpp"
#include "rendering/GraphicsContext.hpp"
using namespace Cry;

SDL_GPURenderPass* RenderPass::sRenderPassPtr = nullptr;

RenderPass::RenderPass(
	RefCounted<GraphicsContext> contextPtr) {
	mGraphicsContextPtr = contextPtr;
	if (!mGraphicsContextPtr) {
		mGraphicsContextPtr = GraphicsContext::GetGraphicsContextPtr();
	}
	mColorInfo = { .clear_color = { 0.388F, 0.584F, 0.933F, 1.0F },
				   .load_op = SDL_GPU_LOADOP_CLEAR,
				   .store_op = SDL_GPU_STOREOP_STORE };
}

RenderPass::~RenderPass() {}

void RenderPass::Begin() {
	if (sRenderPassPtr) {
		Logger::LogError("Previous RenderPass must call End() before Begin() can be called");
		throw;
	}

	mCommandBufferPtr = mGraphicsContextPtr->GetCommandBuffer();
	mRenderTargetPtr = mGraphicsContextPtr->GetActiveRenderTarget(mCommandBufferPtr);

	mColorInfo.texture = mRenderTargetPtr;

	sRenderPassPtr = SDL_BeginGPURenderPass(mCommandBufferPtr, &mColorInfo, 1, nullptr);
}

void RenderPass::End() {

	if (!sRenderPassPtr || !mCommandBufferPtr) {
		Logger::LogError("RenderPass must call Begin() before End()");
		throw;
	}

	SDL_EndGPURenderPass(sRenderPassPtr);
	SDL_SubmitGPUCommandBuffer(mCommandBufferPtr);
	sRenderPassPtr = nullptr;
	mCommandBufferPtr = nullptr;
	mRenderTargetPtr = nullptr;
}

void RenderPass::BindPipeline(
	GraphicsPipeline& pipeline) {
	SDL_BindGPUGraphicsPipeline(sRenderPassPtr, pipeline.GetPipelinePtr());
}

void RenderPass::BindVertexBuffer(
	Buffer& buffer,
	const std::size_t& offset) {
	SDL_GPUBufferBinding bufferBindings[1] = { {
		.buffer = buffer.GetBufferPtr(),
		.offset = static_cast<std::uint32_t>(offset),
	} };
	SDL_BindGPUVertexBuffers(sRenderPassPtr, 0, bufferBindings, 1);
}

void RenderPass::BindIndexBuffer(
	Buffer& buffer,
	const std::size_t& offset) {
	SDL_GPUBufferBinding bufferBindings[1] = { {
		.buffer = buffer.GetBufferPtr(),
		.offset = static_cast<std::uint32_t>(offset),
	} };

	SDL_BindGPUIndexBuffer(sRenderPassPtr, bufferBindings, SDL_GPU_INDEXELEMENTSIZE_32BIT);
}

void RenderPass::BindFragmentSampler(
	Sampler& sampler,
	Texture& texture) {
	SDL_GPUTextureSamplerBinding bindings[1] = {
		{
			.texture = texture.GetTexturePtr(),
			.sampler = sampler.GetSamplerPtr(),
		},
	};

	SDL_BindGPUFragmentSamplers(sRenderPassPtr, 0, bindings, 1);
}

void RenderPass::BindUniformBuffer(
	const ShaderType& type,
	Buffer& buffer,
	const std::uint32_t& slot) {
	SDL_GPUBuffer* buffers[]{
		buffer.GetBufferPtr(),
	};

	switch (type) {
	case ShaderType::Vertex:
		SDL_BindGPUVertexStorageBuffers(sRenderPassPtr, slot, buffers, 1);
		break;
	case ShaderType::Fragment:
		SDL_BindGPUFragmentStorageBuffers(sRenderPassPtr, slot, buffers, 1);
		break;
	}
}

void RenderPass::BindUniformData(
	const ShaderType& type,
	const void* data,
	const std::uint32_t& size,
	const std::uint32_t& slot) {
	switch (type) {
	case ShaderType::Vertex:
		SDL_PushGPUVertexUniformData(mCommandBufferPtr, slot, data, size);
		break;
	case ShaderType::Fragment:
		SDL_PushGPUFragmentUniformData(mCommandBufferPtr, slot, data, size);
		break;
	}
}

void RenderPass::DrawIndexed(
	const std::uint32_t& indexCount,
	const std::uint32_t& instanceCount,
	const std::uint32_t& indexOffset,
	const std::int32_t& vertexOffset) {
	SDL_DrawGPUIndexedPrimitives(sRenderPassPtr, indexCount, instanceCount, indexOffset, vertexOffset, 0);
}

void RenderPass::DrawPrimitives(
	const std::uint32_t& vertexCount,
	const std::uint32_t& instanceCount) {
	SDL_DrawGPUPrimitives(sRenderPassPtr, vertexCount, instanceCount, 0, 0);
}
