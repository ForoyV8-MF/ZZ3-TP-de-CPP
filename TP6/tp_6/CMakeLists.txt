cmake_minimum_required(VERSION 3.25)
include(FetchContent)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

project(tp_6 LANGUAGES CXX)

if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wshadow -fsanitize=address,undefined")
endif()

#----------------------------------------
# Mandatory: Add any new source files here
set(sources
)

# Optional: Add any new header files here
set(headers
	src/nombre.hpp
	# src/boucle.hpp
)
#----------------------------------------

# Threads
set(CMAKE_THREAD_PREFER_PTHREAD TRUE)
set(THREADS_PREFER_PTHREAD_FLAG TRUE)
find_package(Threads REQUIRED)

add_library(tp_6 INTERFACE)
target_sources(tp_6 INTERFACE ${sources} ${headers})
target_include_directories(tp_6 INTERFACE src)

add_executable(tp6_sequentiel)
target_link_libraries(tp6_sequentiel PRIVATE Threads::Threads tp_6)
target_sources(tp6_sequentiel PRIVATE src/sequentiel.cpp)

add_executable(tp6_parallele)
target_link_libraries(tp6_parallele PRIVATE Threads::Threads tp_6)
target_sources(tp6_parallele PRIVATE src/parallele.cpp)

add_executable(tp6_parallele2)
target_link_libraries(tp6_parallele2 PRIVATE Threads::Threads tp_6)
target_sources(tp6_parallele2 PRIVATE src/parallele2.cpp)

add_executable(sandbox)
target_link_libraries(sandbox PRIVATE tp_6)
target_sources(sandbox PRIVATE sandbox/main.cpp)
target_include_directories(sandbox PRIVATE sandbox/src)
