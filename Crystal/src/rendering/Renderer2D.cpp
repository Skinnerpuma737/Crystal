#include "rendering/Renderer2D.hpp"

#include "Content.hpp"
#include "entities/EntityInfo.hpp"
#include "entities/components/Transform.hpp"
#include "generic/Logger.hpp"
#include "glm/ext/matrix_clip_space.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/matrix_transform.hpp"
#include "rendering/Sprite.hpp"
#include "rendering/resources/GraphicsPipeline.hpp"
#include "rendering/resources/Sampler.hpp"

#include <malloc.h>
using namespace Cry;

Renderer2D::IRenderLayer::IRenderLayer(
	AssetHandle<Shader> fragment,
	AssetHandle<Shader> vertex) {
	mFragmentShader = fragment;
	mVertexShader = vertex;
}

Renderer2D::Renderer2D(
	const float& width,
	const float& height,
	const std::size_t& instanceBufferSize) :
	mSampler(SamplerDesc{ .SamplerModeU = SamplerMode::Repeat, .SamplerModeV = SamplerMode::Repeat }),
	mInstanceBuffer(instanceBufferSize, BufferType::Uniform) {
	mFrame.Projection = glm::orthoLH(0.0F, width, 0.0F, height, 0.01F, 1000.0F);
	mFrame.View = glm::inverse(glm::translate(glm::mat4x4(1.0F), glm::vec3(0, 0, -1.0F)));
}

Renderer2D::~Renderer2D() {
	for (auto& [id, pipeline] : mCachedPipelineStates) {
		delete pipeline;
	}
}

void Renderer2D::AddRenderLayer(
	std::unique_ptr<Renderer2D::IRenderLayer> layer) {
	std::pair<std::size_t, std::size_t> id = { layer->mVertexShader, layer->mFragmentShader };
	mRenderLayers.emplace(id, std::move(layer));
}

void Renderer2D::SetView(
	const glm::mat4x4& view) {
	mFrame.View = view;
}

void Renderer2D::Render() {
	auto view = EntityHandler::GetView<EntityInfo, Sprite, Transform>();

	for (Entity entity : view) {
		Sprite& sp = view.get<Sprite>(entity);

		if (sp.mAssignedInstanceData && view.get<EntityInfo>(entity).Enabled) {
			continue;
		}
		mSprites.push_back(entity);
		mInstances.push_back({
			.Transform =
				glm::scale(view.get<Transform>(entity).GetTransform(), { sp.mDimensions.x, sp.mDimensions.y, 1.0F }),
			.SrcRect = sp.mSrcRect,
			.Tint = sp.mTint,
		});
		sp.mAssignedInstanceData = true;
	}

	for (int i = mSprites.size() - 1; i >= 0; i--) {
		if (mSprites[i].IsValid() && view.get<EntityInfo>(mSprites[i]).Enabled) {
			auto [sp, transform] = view.get<Sprite, Transform>(mSprites[i]);
			mInstances[i].Transform =
				glm::scale(transform.GetTransform(), { sp.mDimensions.x, sp.mDimensions.y, 1.0F });
			mInstances[i].SrcRect = sp.mSrcRect;
			mInstances[i].Tint = sp.mTint;
			continue;
		}
		if (mSprites[i].IsValid()) {
			Sprite& sp = view.get<Sprite>(mSprites[i]);
			sp.mAssignedInstanceData = false;
		}
		mSprites.erase(mSprites.begin() + i);
		mInstances.erase(mInstances.begin() + i);
	}

	if (Sprite::sStateDirty) {

		auto zip = std::ranges::views::zip(mSprites, mInstances);
		std::ranges::sort(zip, [&](const auto& lhs, const auto& rhs) {
			Sprite& sp1 = view.get<Sprite>(std::get<0>(lhs));
			Sprite& sp2 = view.get<Sprite>(std::get<0>(rhs));

			return sp1.mDepth < sp2.mDepth;
		});

		mStateSwaps.clear();

		for (Entity entity : mSprites) {
			Sprite& sp = view.get<Sprite>(entity);
			if (mStateSwaps.empty()) {
				std::pair<std::size_t, std::size_t> pipeline = { sp.mVertexShader, sp.mFragmentShader };
				auto it = mCachedPipelineStates.find(pipeline);
				if (it == mCachedPipelineStates.end()) {
					PipelineDesc desc{
						.Fragment = *sp.mFragmentShader,
						.Vertex = *sp.mVertexShader,
						.InputRate = VertexInputRate::Instance,
					};
					mCachedPipelineStates.emplace(pipeline, new GraphicsPipeline(desc));
				}
				IRenderLayer* layer = nullptr;
				auto lit = mRenderLayers.find(pipeline);
				if (lit != mRenderLayers.end()) {
					layer = lit->second.get();
				}
				mStateSwaps.push_back({
					.Count = 1,
					.Texture = sp.mTexture,
					.Pipeline = mCachedPipelineStates.at(pipeline),
					.Layer = layer,
					.PipelineID = pipeline,
				});
				continue;
			}
			GraphicsState& state = mStateSwaps.back();
			std::pair<std::size_t, std::size_t> pipeline = { sp.mVertexShader, sp.mFragmentShader };
			if (state.Texture != sp.mTexture || pipeline != state.PipelineID) {
				auto it = mCachedPipelineStates.find(pipeline);
				if (it == mCachedPipelineStates.end()) {
					PipelineDesc desc{
						.Fragment = *sp.mFragmentShader,
						.Vertex = *sp.mVertexShader,
						.InputRate = VertexInputRate::Instance,
					};
					mCachedPipelineStates.emplace(pipeline, new GraphicsPipeline(desc));
				}
				IRenderLayer* layer = nullptr;
				auto lit = mRenderLayers.find(pipeline);
				if (lit != mRenderLayers.end()) {
					layer = lit->second.get();
				}
				mStateSwaps.push_back({
					.Count = 1,
					.Texture = sp.mTexture,
					.Pipeline = mCachedPipelineStates.at(pipeline),
					.Layer = layer,
					.PipelineID = pipeline,
				});
				continue;
			}
			state.Count++;
		}

		for (auto& [id, layer] : mRenderLayers) {
			layer->CreateRenderData(mSprites);
		}
		/*mStateSwaps.clear();
		for (Entity entity : mSprites) {
			Sprite& sp = view.get<Sprite>(entity);
			if (mStateSwaps.empty()) {
				std::pair<std::size_t,std::size_t> pipeline =
		{sp.mVertexShader,sp.mFragmentShader}; auto it =
		mCachedPipelineStates.find(pipeline); if (it ==
		mCachedPipelineStates.end()) { PipelineDesc desc{ .Fragment =
		*sp.mFragmentShader, .Vertex = *sp.mVertexShader, .InputRate =
		VertexInputRate::Instance,
					};
					mCachedPipelineStates.emplace(pipeline,new
		GraphicsPipeline(desc));
				}
				mStateSwaps.push_back({1,sp.mTexture,
		mCachedPipelineStates.at(pipeline), pipeline});

				continue;
			}
			GraphicsState& state = mStateSwaps.back();
			std::pair<std::size_t,std::size_t> pipeline =
		{sp.mVertexShader,sp.mFragmentShader}; if (state.Texture != sp.mTexture
		|| pipeline != state.PipelineID) { auto it =
		mCachedPipelineStates.find(pipeline); if (it ==
		mCachedPipelineStates.end()) { PipelineDesc desc{ .Fragment =
		*sp.mFragmentShader, .Vertex = *sp.mVertexShader, .InputRate =
		VertexInputRate::Instance,
					};
					mCachedPipelineStates.emplace(pipeline,new
		GraphicsPipeline(desc));
				}
				mStateSwaps.push_back({1,sp.mTexture,
		mCachedPipelineStates.at(pipeline), pipeline}); continue;
			}

			state.Count++;*/
		//}

		Sprite::sStateDirty = false;
	}
	if (mInstances.size()) {
		mInstanceBuffer.CopyData(mInstances.data(), mInstances.size() * sizeof(InstanceData), 0, true);
	}

	for (auto& [id, layer] : mRenderLayers) {
		layer->UpdateRenderData(mSprites);
	}

	mFrame.StartInstance = 0;



	mRenderPass.Begin();
	// mRenderPass.BindUniformData<FrameData>(ShaderType::Vertex, &mFrame);
	// mRenderPass.BindUniformData<FrameData>(ShaderType::Fragment, &mFrame);
	AssetHandle<Texture> boundTexture;
	std::pair<std::size_t, std::size_t> boundPipeline = { 0, 0 };
	for (GraphicsState& state : mStateSwaps) {
		if (boundTexture != state.Texture) {
			mRenderPass.BindFragmentSampler(mSampler, *state.Texture);
		}

		if (boundPipeline != state.PipelineID) {
			mRenderPass.BindPipeline(*state.Pipeline);
		}
		mRenderPass.BindUniformBuffer(ShaderType::Vertex, mInstanceBuffer);
		//mRenderPass.BindUniformBuffer(ShaderType::Fragment, mInstanceBuffer);

		if (state.Layer) {
			mFrame.ShaderInstance = state.Layer->mShaderInstance;
			state.Layer->mShaderInstance += state.Count;
			state.Layer->BindRenderData(mRenderPass);
		}

		mRenderPass.BindUniformData<FrameData>(ShaderType::Vertex, &mFrame);
		mRenderPass.BindUniformData<FrameData>(ShaderType::Fragment, &mFrame);

		mRenderPass.DrawPrimitives(6, state.Count);
		mFrame.StartInstance += state.Count;
		boundTexture = state.Texture;
		boundPipeline = state.PipelineID;
		mFrame.ShaderInstance = 0;
	}
	mRenderPass.End();

	for (auto& [id, layer] : mRenderLayers) {
		layer->mShaderInstance = 0;
	}
}
