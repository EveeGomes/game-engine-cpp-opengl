# Set the minimum CMake version
cmake_minimum_required(VERSION 3.10)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Define the project name
project (GameDevelopmentProject)

# List the app sources
set(PROJECT_SOURCE_FILES source/main.cpp)

# Add source/ to the header search path, and build an executable target named GameDevelopmentProject
include_directories(source)
add_executable(${PROJECT_NAME} ${PROJECT_SOURCE_FILES})

# Add GLFW library.
# Tell CMake to configure and build GLFW from sources, placing its build artifacts in glfw_build/.
# Also expose its include so its possible to do include <GLFW/glfw3.h>
add_subdirectory(thirdparty/glfw-3.4 "${CMAKE_CURRENT_BINARY_DIR}/glfw_build")
include_directories(thirdparty/glfw-3.4/include)

# Add Glew library.
# Disable GLEW utilities not used.
# Build GLEW via its CMake scripts into glew_build/
# Add GLEW headers to the search path.
# The set_property(...FOLDER...) lines only affect how IDEs group targets (good for organization).
set(BUILD_UTILS OFF CACHE BOOL "utilities" FORCE)
add_subdirectory(thirdparty/glew/build/cmake "${CMAKE_CURRENT_BINARY_DIR}/glew_build")
include_directories(thirdparty/glew/include)
set_property(TARGET glew_s PROPERTY FOLDER GLEW)
set_property(TARGET glew PROPERTY FOLDER GLEW)

# Link all thirdparty libraries
# Link the app with GLFW and static GLEW (glew_s).
# That's all its needed to open a window and load OpenGL entry points.
target_link_libraries(${PROJECT_NAME} glfw glew_s)