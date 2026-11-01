cmake_minimum_required(VERSION 3.28)
project(App LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_BINARY_DIR ${PROJECT_SOURCE_DIR}/out)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(${PROJECT_SOURCE_DIR}/include)

include(FetchContent)

FetchContent_Declare(
	Crystal
	SOURCE_DIR ${CMAKE_SOURCE_DIR}/../Crystal
)

FetchContent_MakeAvailable(Crystal)

set(HEADERS
	""
)

set(SOURCES
	"src/Main.cpp"
)

#add_compile_options(-fsanitize=address)
#add_link_options(-fsanitize=address)

add_executable(App ${PROJECT_SOURCE_DIR}/${SOURCES} ${PROJECT_SOURCE_DIR}/${HEADERS})
target_link_libraries(App PUBLIC Crystal)
target_include_directories(App PRIVATE ${Crystal_INCLUDE_DIRS})
