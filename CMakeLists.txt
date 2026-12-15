cmake_minimum_required(VERSION 3.28)
project(Crystal LANGUAGES CXX C)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
#set(CMAKE_BINARY_DIR ${PROJECT_SOURCE_DIR}/out)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

#SET (CMAKE_C_COMPILER "m:/clang/bin/clang.exe" CACHE STRING "C compiler" FORCE)
#SET (CMAKE_CXX_COMPILER "m:/clang/bin/clang++.exe" CACHE STRING "C++ compiler" FORCE)

include_directories(${PROJECT_SOURCE_DIR}/include)

set(CRYSTAL_STATIC ON)

if (${CRYSTAL_STATIC})
	set(SDL_STATIC ON)
	set(SDL3IMAGE_INSTALL OFF)
	set(BUILD_SHARED_LIBS OFF)
	set(SDLSHADERCROSS_STATIC ON)
endif(${CRYSTAL_STATIC})



#set(SDL3IMAGE_TIF OFF)
set(SDLIMAGE_TIF OFF)
set(SDLSHADERCROSS_VENDORED ON)
set(SDLSHADERCROSS_SPIRVCROSS_SHARED OFF)
set(SDLSHADERCROSS_CLI OFF)
set(SDLSHADERCROSS_DXC ON)

include(FetchContent)

if (MSVC)
	FetchContent_Declare(
		nasmpackage
		URL https://www.nasm.us/pub/nasm/releasebuilds/3.02/win64/nasm-3.02-win64.zip
	)
	FetchContent_MakeAvailable(nasmpackage)
	set(ENV{ASM_NASM} ${nasmpackage_SOURCE_DIR}/nasm.exe)
	set(ENV{NASM_PATH} ${nasmpackage_SOURCE_DIR})
	set(ASM_NASM_COMPILER ${nasmpackage_SOURCE_DIR}/nasm.exe)
	find_package(Perl)
	if (NOT PERL_FOUND)
		FetchContent_Declare(
			perlpackage
			URL https://github.com/StrawberryPerl/Perl-Dist-Strawberry/releases/download/SP_54231_64bit/strawberry-perl-5.42.3.1-64bit-portable.zip
		)
		FetchContent_MakeAvailable(perlpackage)
		set(PERL_EXECUTABLE ${perlpackage_SOURCE_DIR}/perl/bin/perl.exe)
	endif(NOT PERL_FOUND)
endif(MSVC)

#FetchContent_Declare(
#	SPIRV_cross
#	GIT_REPOSITORY https://github.com/KhronosGroup/SPIRV-Cross.git
#	GIT_TAG vulkan-sdk-1.4.363.0
#)

FetchContent_Declare(
	SDL3
	GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
	GIT_TAG release-3.4.20
)

FetchContent_Declare(
	SDL3_image
	GIT_REPOSITORY https://github.com/libsdl-org/SDL_image.git
	GIT_TAG release-3.4.6
)

FetchContent_Declare(
	SDL3_shadercross
	GIT_REPOSITORY https://github.com/libsdl-org/SDL_shadercross.git
	GIT_TAG 1ff05bec573988a98ef9e0260b4da44f512b8367
)

FetchContent_Declare(
	SDL3_ttf
	GIT_REPOSITORY https://github.com/libsdl-org/SDL_ttf.git
	GIT_TAG release-3.2.2
)

FetchContent_Declare(
	SDL3_mixer
	GIT_REPOSITORY https://github.com/libsdl-org/SDL_mixer.git 
	GIT_TAG release-3.2.6
)

FetchContent_Declare(
	glm
	GIT_REPOSITORY https://github.com/g-truc/glm.git
	GIT_TAG 1.0.3
)

FetchContent_Declare(
	EnTT
	GIT_REPOSITORY https://github.com/skypjack/entt.git
	GIT_TAG v3.16.0
)



#FetchContent_Declare(
#	lua
#	SOURCE_DIR ${CMAKE_SOURCE_DIR}/vendor/lua
#)

#FetchContent_Declare(
#	lua
#	GIT_REPOSITORY https://github.com/walterschell/Lua.git
#	GIT_TAG v5.4.7
#)

#FetchContent_Declare(
#	sol2
#	GIT_REPOSITORY https://github.com/ThePhD/sol2.git
#	GIT_TAG v3.5.0
#)
#FetchContent_MakeAvailable(SPIRV_cross)
#set(spirv_cross_c_shared_DIR ${SPIRV_cross_SOURCE_DIR})
#set (spriv_cross_c_shared SPIRV_cross::spriv_cross_c_shared)
FetchContent_MakeAvailable(SDL3)
FetchContent_MakeAvailable(SDL3_image)
FetchContent_MakeAvailable(SDL3_shadercross)
FetchContent_MakeAvailable(SDL3_ttf)
FetchContent_MakeAvailable(SDL3_mixer)
FetchContent_MakeAvailable(glm)
FetchContent_MakeAvailable(entt)


#find_package(Lua 5.4 EXACT REQUIRED)
#FetchContent_MakeAvailable(lua)
#FetchContent_MakeAvailable(sol2)
#FetchContent_Populate(luacpp)
#add_subdirectory(${luacpp_SOURCE_DIR}/Source)

set(HEADERS
	"include/Application.hpp"
	"include/EntryPoint.hpp"
	"include/Timing.hpp"
	"include/Init.hpp"

	"include/Content.hpp"
	"include/contentHandlers/TextureHandler.hpp"
	"include/contentHandlers/ShaderHandler.hpp"
	"include/contentHandlers/AudioHandler.hpp"

	"include/generic/RefCounter.hpp"
	"include/generic/SubAllocator.hpp"
	"include/generic/Logger.hpp"
	"include/generic/Resource.hpp"

	"include/math/Random.hpp"

	"include/io/Stream.hpp"
	"include/io/File.hpp"

	"include/input/Input.hpp"

	"include/audio/AudioClip.hpp"
	"include/audio/Mixer.hpp"
	"include/audio/Track.hpp"

	"include/rendering/GraphicsContext.hpp"
	"include/rendering/RenderPass.hpp"
	"include/rendering/resources/Buffer.hpp"
	"include/rendering/resources/Shader.hpp"
	"include/rendering/resources/GraphicsPipeline.hpp"
	"include/rendering/resources/Texture.hpp"
	"include/rendering/resources/Sampler.hpp"
	"include/rendering/Renderer2D.hpp"
	"include/rendering/Sprite.hpp"

	"include/entities/Entity.hpp"
	"include/entities/EntityHandler.hpp"
	"include/entities/EntityInfo.hpp"
	"include/entities/components/Hierarchy.hpp"
	"include/entities/components/Transform.hpp"
	"include/entities/systems/TransformSystem.hpp"
)

set(SOURCES
	"src/Application.cpp"
	"src/Timing.cpp"
	"src/Init.cpp"

	"src/Content.cpp"
	"src/contentHandlers/TextureHandler.cpp"
	"src/contentHandlers/ShaderHandler.cpp"
	"src/contentHandlers/AudioHandler.cpp"

	"src/generic/RefCounter.cpp"
	"src/generic/SubAllocator.cpp"
	"src/generic/Logger.cpp"

	"src/math/Random.cpp"

	"src/io/Stream.cpp"
	"src/io/File.cpp"

	"src/input/Input.cpp"

	#"src/audio/AudioClip.cpp"
	"src/audio/Mixer.cpp"

	"src/rendering/GraphicsContext.cpp"
	"src/rendering/RenderPass.cpp"
	"src/rendering/resources/Buffer.cpp"
	"src/rendering/resources/Shader.cpp"
	"src/rendering/resources/GraphicsPipeline.cpp"
	"src/rendering/resources/Texture.cpp"
	"src/rendering/resources/Sampler.cpp"
	"src/rendering/Renderer2D.cpp"
	"src/rendering/Sprite.cpp"

	"src/entities/EntityHandler.cpp"
	"src/entities/Entity.cpp"
	"src/entities/components/Hierarchy.cpp"
	"src/entities/components/Transform.cpp"
	"src/entities/systems/TransformSystem.cpp"
)

add_library(Crystal STATIC ${PROJECT_SOURCE_DIR}/${SOURCES} ${PROJECT_SOURCE_DIR}/${HEADERS})

target_include_directories(Crystal PUBLIC ${PROJECT_SOURCE_DIR}/include)

if (NOT MSVC)
	message(STATUS "CRYSTAL: HIT")
	set(COMPILE_OPTS stdc++exp)
endif (NOT MSVC)

if (${CRYSTAL_STATIC})
	set(SDL_LIBS 
		SDL3::SDL3-static
		SDL3_image::SDL3_image-static
		SDL3_shadercross::SDL3_shadercross-static
		SDL3_ttf::SDL3_ttf-static
		SDL3_mixer::SDL3_mixer-static
	)
else()
	set(SDL_LIBS 
		SDL3::SDL3
		SDL3_image::SDL3_image
		SDL3_shadercross::SDL3_shadercross
		SDL_ttf::SDL3_ttf-shared
		SDL3_mixer::SDL3_mixer-shared
	)
endif(${CRYSTAL_STATIC})

message(STATUS "CRYSTAL: ${COMPILE_OPTS}")
#message(STATUS "LUA: ${Lua_VERSION}")
#message(FATAL_ERROR "LUA: ${LUA_LIBRARIES}")
#include_directories(${LUA_INCLUDE_DIR})
target_link_libraries(Crystal
	PUBLIC
	${SDL_LIBS}
	glm::glm
	EnTT::EnTT
	#${LUA_LIBRARY}
#	lua_static
#	sol2
	PRIVATE
	${COMPILE_OPTS}
)


find_package(Doxygen OPTIONAL_COMPONENTS dot)
if (DOXYGEN_FOUND)
	set(DOXYGEN_PROJECT_NAME      "Crystal")
    set(DOXYGEN_EXTRACT_ALL       YES)
    set(DOXYGEN_JAVADOC_AUTOBRIEF YES)
    set(DOXYGEN_GENERATE_XML      YES)
	set(DOXYGEN_XML_OUTPUT        ${CMAKE_BINARY_DIR}/Docs/${PROJECT_NAME}/xml)
    set(DOXYGEN_GENERATE_HTML     YES)
	set(DOXYGEN_HTML_OUTPUT       ${CMAKE_BINARY_DIR}/Docs/${PROJECT_NAME}/html)
    set(DOXYGEN_HTML_DYNAMIC_SECTIONS YES)
    set(DOXYGEN_MARKDOWN_SUPPORT YES)
	set(DOXYGEN_CREATE_SUBDIRS YES)

	doxygen_add_docs(docs
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/src
    )
	message(STATUS "Generating Documention")
	file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/Docs/${PROJECT_NAME}/html)
	add_custom_command(TARGET Crystal PRE_BUILD
		COMMAND ${DOXYGEN_EXECUTABLE} ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile.docs
		WORKING_DIRECTORY ${CMAKE_BINARY_DIR}/Docs/${PROJECT_NAME}
		VERBATIM
	)
endif (DOXYGEN_FOUND)
