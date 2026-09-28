cmake_minimum_required(VERSION 3.28)
project(Crystal LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_BINARY_DIR ${PROJECT_SOURCE_DIR}/out)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(SDL_STATIC on)

include_directories(${PROJECT_SOURCE_DIR}/include)

include(FetchContent)

FetchContent_Declare(
	SDL3
	GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
	GIT_TAG release-3.4.16
)

FetchContent_Declare(
	glm
	GIT_REPOSITORY https://github.com/g-truc/glm.git
	GIT_TAG 1.0.3
)

FetchContent_Declare(
	EnTT
	GIT_REPOSITORY https://github.com/skypjack/entt.git
	GIT_TAG v4.0.0
)

FetchContent_MakeAvailable(SDL3)
FetchContent_MakeAvailable(glm)
FetchContent_MakeAvailable(entt)

set(HEADERS
	"include/Application.hpp"
	"include/EntryPoint.hpp"

	"include/generic/RefCounter.hpp"
	"include/generic/SubAllocator.hpp"
	"include/generic/Logger.hpp"

	"include/rendering/GraphicsContext.hpp"
	"include/rendering/RenderPass.hpp"
	"include/rendering/resources/Buffer.hpp"
	"include/rendering/resources/Shader.hpp"
	"include/rendering/resources/GraphicsPipeline.hpp"
)

set(SOURCES
	"src/Application.cpp"

	"src/generic/SubAllocator.cpp"
	"src/generic/Logger.cpp"

	"src/rendering/GraphicsContext.cpp"
	"src/rendering/RenderPass.cpp"
	"src/rendering/resources/Buffer.cpp"
	"src/rendering/resources/Shader.cpp"
	"src/rendering/resources/GraphicsPipeline.cpp"
)

add_library(Crystal STATIC ${PROJECT_SOURCE_DIR}/${SOURCES} ${PROJECT_SOURCE_DIR}/${HEADERS})

target_include_directories(Crystal PUBLIC ${PROJECT_SOURCE_DIR}/include)

if (!MSVC)
	set(COMPILE_OPTS stdc++exp)
endif (!MSVC)

target_link_libraries(Crystal
	PUBLIC
	SDL3::SDL3-static
	glm::glm
	EnTT::EnTT
	PRIVATE
	${COMPILE_OPTS}
)