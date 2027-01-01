cmake_minimum_required(VERSION 4.0.2)
set(CMAKE_CXX_STANDARD 20)

set(PROJECT_NAME learning_opengl)
project(${PROJECT_NAME})

# Library directories
set(GLAD_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/Resources/glad")
set(GLFW_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/Resources/glfw")
set(GLM_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/Resources/glm")

# Set source files for compilation
set(SOURCE_FILES
        main.cpp
        ${GLAD_ROOT}/src/glad.c
        Graphics/ShaderProgram.cpp
        Graphics/ShaderProgram.h
        stb_image.cpp
        Camera/Camera.cpp
        Camera/Camera.h
        Graphics/Texture.cpp
        Graphics/Texture.h
        Geometry/Cube.cpp
        Geometry/Cube.h
        Core/Window.cpp
        Core/Window.h
)

add_executable(${PROJECT_NAME} ${SOURCE_FILES})

# Add libraries to the target executable
target_include_directories(${PROJECT_NAME} PRIVATE ${GLAD_ROOT}/include)
add_subdirectory(${GLFW_ROOT})
add_subdirectory(${GLM_ROOT})
target_link_libraries(${PROJECT_NAME} PRIVATE glfw)
target_link_libraries(${PROJECT_NAME} PRIVATE glm)

