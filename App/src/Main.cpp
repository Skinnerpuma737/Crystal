#include "Application.hpp"
#include "EntryPoint.hpp"
#include "io/Stream.hpp"
#include "rendering/RenderPass.hpp"
#include "rendering/resources/Buffer.hpp"
#include "rendering/resources/Sampler.hpp"
#include "rendering/resources/Shader.hpp"
#include "rendering/resources/GraphicsPipeline.hpp"
#include "rendering/resources/Texture.hpp"
#include "glm/glm.hpp"
struct Vertex {
	glm::vec3 Position;
	glm::vec2 UV;
	glm::vec4 Color;
};

class Main : public Cry::Application {
public:
	Cry::RenderPass* test = nullptr;
	Cry::Buffer* vertexBuffer = nullptr;
	Cry::Buffer* indexBuffer = nullptr;
	Cry::Shader* vShader = nullptr;
	Cry::Shader* fShader = nullptr;
	Cry::GraphicsPipeline* pipeline = nullptr;
	Cry::Texture* texture = nullptr;
	Cry::Sampler* sampler = nullptr;
	void Start() override {
		test = new Cry::RenderPass();
		vertexBuffer = new Cry::Buffer(sizeof(Vertex) * 4, Cry::BufferType::Vertex);
		indexBuffer = new Cry::Buffer(sizeof(std::uint32_t) * 6, Cry::BufferType::Index);

		Cry::Stream stream = Cry::Stream("verth.spv", Cry::Stream::Mode::Read);
		vShader = new Cry::Shader(stream,{
				.Type = Cry::ShaderType::Vertex,
				});
		
		stream = Cry::Stream("fragh.spv", Cry::Stream::Mode::Read);
		fShader = new Cry::Shader(stream, {
				.Type = Cry::ShaderType::Fragment,
				.SamplerCount = 1,
				});

		Cry::PipelineDesc pipelineDesc = {
			.Fragment = *fShader,
			.Vertex = *vShader,
			.Pitch = sizeof(Vertex),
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
		
		stream = Cry::Stream("./slughug.png",Cry::Stream::Mode::Read);
		texture = new Cry::Texture(stream, "slughug");
		sampler = new Cry::Sampler({});
	}
	void Render() override {
		test->Begin();
		test->BindPipeline(*pipeline);
		test->BindVertexBuffer(*vertexBuffer, 0);
		test->BindIndexBuffer(*indexBuffer, 0);
		test->BindFragmentSampler(*sampler, *texture);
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
