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
		void* buffer;
		std::size_t bytes;
		buffer = SDL_LoadFile("verth.spv", &bytes);

		vShader = new Cry::Shader({
				.Code = static_cast<std::uint8_t*>(buffer),	
				.CodeSize = bytes,
				.Type = Cry::ShaderType::Vertex,
				.SamplerCount = 0,	
				});
		SDL_free(buffer);
		buffer = SDL_LoadFile("fragh.spv", &bytes);
			
		fShader = new Cry::Shader({
				.Code = static_cast<std::uint8_t*>(buffer),	
				.CodeSize = bytes,
				.Type = Cry::ShaderType::Fragment,
				.SamplerCount = 1,
				});
		SDL_free(buffer);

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
		
		Cry::Stream stream = Cry::Stream("./circle.png",Cry::Stream::Mode::Read);
		texture = new Cry::Texture(stream, "circle");
		Cry::SamplerDesc desc = {};
		sampler = new Cry::Sampler(desc);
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
