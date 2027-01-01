//
// Created by Joe Bristow on 31/12/2026.
//

#ifndef LEARNING_OPENGL_WINDOW_H
#define LEARNING_OPENGL_WINDOW_H
#include <string>

#include "glad/glad.h"
#include "GLFW/glfw3.h"


class Window
{
public:

    /*
     * Creates a GLFW window, activates an OpenGL context, and loads GLAD.
     *
     * @throws std::runtime_error If GLFW init, window creation, or GLAD loading fails.
     */
    Window(const std::string& title, int width, int height);

    void setFrameBufferSizeCallback(GLFWframebuffersizefun callback);
    void setCursorPosCallback(GLFWcursorposfun callback);
    void setScrollCallback(GLFWscrollfun callback);

    [[nodiscard]] GLFWwindow* getWindow() const { return _window;  };
private:
    GLFWwindow* _window;
};


#endif //LEARNING_OPENGL_WINDOW_H
