#include "Application.hpp"
#include "EntryPoint.hpp"
#include "rendering/RenderPass.hpp"
#include "rendering/resources/Buffer.hpp"
#include "rendering/resources/Shader.hpp"
#include "rendering/resources/GraphicsPipeline.hpp"
#include "glm/glm.hpp"
struct Vertex {
	glm::vec3 Position;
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
	void Start() override {
		test = new Cry::RenderPass();
		vertexBuffer = new Cry::Buffer(sizeof(Vertex) * 3, Cry::BufferType::Vertex);
		indexBuffer = new Cry::Buffer(sizeof(std::uint32_t) * 3, Cry::BufferType::Index);
		void* buffer;
		std::size_t bytes;
		buffer = SDL_LoadFile("vert.spv", &bytes);

		vShader = new Cry::Shader({
				.Code = static_cast<std::uint8_t*>(buffer),	
				.CodeSize = bytes,
				.Type = Cry::ShaderType::Vertex
				});
		SDL_free(buffer);
		buffer = SDL_LoadFile("frag.spv", &bytes);
			
		fShader = new Cry::Shader({
				.Code = static_cast<std::uint8_t*>(buffer),	
				.CodeSize = bytes,
				.Type = Cry::ShaderType::Fragment
				});
		SDL_free(buffer);

		Cry::PipelineDesc pipelineDesc = {
			.Fragment = *fShader,
			.Vertex = *vShader,
			.Pitch = sizeof(Vertex),
			.BufferLayout = { Cry::BufferLayout::Float3, Cry::BufferLayout::Float4 }
		};

		pipeline = new Cry::GraphicsPipeline(pipelineDesc);


		Vertex verts[] = {
			{
				.Position = {0,0,0},
				.Color = {1,1,1,1},
			},
			{
				.Position = {1,0,0},
				.Color = {1,1,1,1},
			},
			{
				.Position = {1,1,0},
				.Color = {1,1,1,1},
			}
		};
		std::uint32_t tris[] = {
			0,1,2
		};

		vertexBuffer->CopyData(&verts, sizeof(Vertex)*3);
		indexBuffer->CopyData(&tris, sizeof(std::uint32_t) * 3);


	}
	void Render() override {
		test->Begin();
		test->BindPipeline(*pipeline);
		test->BindVertexBuffer(*vertexBuffer, 0);
		test->BindIndexBuffer(*indexBuffer, 0);
		test->DrawIndexed(3, 1);
		test->End();
	}
	
};

Cry::Application* Cry::CreateApplication() {
	return new Main();
}
