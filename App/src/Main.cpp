#include "Application.hpp"
#include "EntryPoint.hpp"
#include "glm/ext/matrix_clip_space.hpp"
#include "glm/ext/matrix_transform.hpp"
#include "io/Stream.hpp"
#include "rendering/RenderPass.hpp"
#include "rendering/resources/Buffer.hpp"
#include "rendering/resources/Sampler.hpp"
#include "rendering/resources/Shader.hpp"
#include "rendering/resources/GraphicsPipeline.hpp"
#include "rendering/resources/Texture.hpp"
#include "glm/glm.hpp"
#include "glm/ext.hpp"
#include "entities/Entity.hpp"
#include "Content.hpp"
struct Vertex {
	glm::vec3 Position;
	glm::vec2 UV;
	glm::vec4 Color;
};

struct FrameData {
	glm::mat4x4 projection;
	glm::mat4x4 view;
};

class Main : public Cry::Application {
public:
	FrameData frame;
	Cry::RenderPass* test = nullptr;
	Cry::Buffer* vertexBuffer = nullptr;
	Cry::Buffer* indexBuffer = nullptr;
	Cry::Shader* vShader = nullptr;
	Cry::Shader* fShader = nullptr;
	Cry::GraphicsPipeline* pipeline = nullptr;
	Cry::Texture* texture = nullptr;
	Cry::Sampler* sampler = nullptr;
	Cry::AssetHandle<Cry::Texture> textureHandle;
	Cry::AssetHandle<Cry::Shader> vShaderHandle;
	Cry::AssetHandle<Cry::Shader> fShaderHandle;
	void Start() override {
		Cry::Content::CreatePackage("./Content", "./p1.pack");
		Cry::Content::LoadPackageIndex("./p1.pack");
		textureHandle = Cry::Content::Load<Cry::Texture>("./Content/slughug.png");
		vShaderHandle = Cry::Content::Load<Cry::Shader>("./Content/testvert.vs");
		fShaderHandle = Cry::Content::Load<Cry::Shader>("./Content/testfrag.fs");
		Cry::Entity entity;
		
		test = new Cry::RenderPass();
		vertexBuffer = new Cry::Buffer(sizeof(Vertex) * 4, Cry::BufferType::Vertex);
		indexBuffer = new Cry::Buffer(sizeof(std::uint32_t) * 6, Cry::BufferType::Index);

		/*Cry::Stream stream = Cry::Stream("verth.spv", Cry::Stream::Mode::Read);
		vShader = new Cry::Shader(stream,{
				.Type = Cry::ShaderType::Vertex,
				.UniformBufferCount = 1,
				});
		
		stream = Cry::Stream("fragh.spv", Cry::Stream::Mode::Read);
		fShader = new Cry::Shader(stream, {
				.Type = Cry::ShaderType::Fragment,
				.SamplerCount = 1,
				});
		*/
		Cry::PipelineDesc pipelineDesc = {
			.Fragment = *fShaderHandle,
			.Vertex = *vShaderHandle,
			.BufferLayout = { Cry::BufferLayout::Float3, Cry::BufferLayout::Float2, Cry::BufferLayout::Float4 }
		};

		pipeline = new Cry::GraphicsPipeline(pipelineDesc);


		Vertex verts[] = {
			{
				.Position = {0,0,0},
				.UV = {0,1},
				.Color = {1,1,1,1},
			},
			{
				.Position = {0.5,0,0},
				.UV = {1,1},
				.Color = {1,1,1,1},
			},
			{
				.Position = {0.5,0.5,0},
				.UV = {1,0},
				.Color = {1,1,1,1},
			},
			{
				.Position = {0,0.5,0},
				.UV = {0,0},
				.Color = {1,1,1,1}
			}
		};
		std::uint32_t tris[] = {
			0,1,2,2,3,0
		};

		vertexBuffer->CopyData(&verts, sizeof(Vertex) * 4);
		indexBuffer->CopyData(&tris, sizeof(std::uint32_t) * 6);
		
		Cry::Stream stream = Cry::Stream("./slughug.png",Cry::Stream::Mode::Read);
		texture = new Cry::Texture(stream, "slughug");
		sampler = new Cry::Sampler({});
		//glm::translate(glm::vec3(0,0,0));
		frame = {
			.projection = glm::orthoLH(-1.78f, 1.78f, -1.0f, 1.0f, 0.01f, 1000.0f),
			.view = glm::inverse(glm::translate(glm::mat4x4(1.0f),glm::vec3(0.0f,0.0f,-1.0f))),
		};
	}
	void Render() override {
		test->Begin();
		test->BindPipeline(*pipeline);
		test->BindVertexBuffer(*vertexBuffer, 0);
		test->BindIndexBuffer(*indexBuffer, 0);
		test->BindFragmentSampler(*sampler, *textureHandle);
		test->BindUniformData(Cry::ShaderType::Vertex, &frame);
		test->DrawIndexed(6, 1);
		test->End();
	}

	void Exit() override {
		delete pipeline;
		delete fShader;
		delete vShader;
		delete indexBuffer;
		delete vertexBuffer;
		delete test;
		delete sampler;
		delete texture;
	}
	
};

Cry::Application* Cry::CreateApplication() {
	return new Main();
}
