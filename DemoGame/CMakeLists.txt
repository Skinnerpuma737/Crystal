cmake_minimum_required(VERSION 3.28)
project(App LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_BINARY_DIR ${PROJECT_SOURCE_DIR}/out)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/App)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(${PROJECT_SOURCE_DIR}/include)

include(FetchContent)

FetchContent_Declare(
	Crystal
	SOURCE_DIR ${CMAKE_SOURCE_DIR}/../Crystal
)

FetchContent_MakeAvailable(Crystal)

set(HEADERS
	"include/Main.hpp"
	"include/effect/PolarSprite.hpp"
	"include/effect/Scrolling.hpp"

	"include/game/CelesteBoss.hpp"
	"include/game/Bullet.hpp"

)

set(SOURCES
	"src/Program.cpp"
	"src/Main.cpp"
	"src/effect/PolarSprite.cpp"
	"src/effect/Scrolling.cpp"

	"src/game/CelesteBoss.cpp"
	"src/game/Bullet.cpp"
)

add_compile_options(-fsanitize=address)
add_link_options(-fsanitize=address)

add_executable(App ${PROJECT_SOURCE_DIR}/${SOURCES} ${PROJECT_SOURCE_DIR}/${HEADERS})
target_link_libraries(App PUBLIC Crystal)
target_include_directories(App PRIVATE ${Crystal_INCLUDE_DIRS})
set(content_source ${PROJECT_SOURCE_DIR}/res)
set(content_dest ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/res)

add_custom_command(
	TARGET App POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${content_source} ${content_dest}
)
