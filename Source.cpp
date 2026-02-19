#include <iostream>
using namespace std;

#define GLEW_STATIC
#include <GL/glew.h>
#include <GLFW/glfw3.h>

const GLint SCR_WIDTH = 800;
const GLint SCR_HEIGHT = 600;

// ===== Control Variables =====
int   colorIndex = 0;
float alphaValue = 1.0f;
float scaleValue = 1.0f;

// ===== Vertex Shader =====
const char* vertexShaderSource = "#version 330 core\n"
"layout (location = 0) in vec3 aPos;\n"
"uniform float xMove;\n"
"uniform float zMove;\n"
"uniform float scale;\n"
"void main()\n"
"{\n"
"   gl_Position = vec4((aPos.x * scale) + xMove,\n"
"                     aPos.y * scale,\n"
"                     aPos.z + zMove,\n"
"                     1.0);\n"
"}\0";

// ===== Fragment Shader =====
const char* fragmentShaderSource = "#version 330 core\n"
"out vec4 FragColor;\n"
"uniform int colorIndex;\n"
"uniform float alpha;\n"
"void main()\n"
"{\n"
"   vec3 colors[6] = vec3[6](\n"
"       vec3(1.0, 0.0, 0.0),\n"
"       vec3(0.0, 1.0, 0.0),\n"
"       vec3(0.0, 0.0, 1.0),\n"
"       vec3(1.0, 1.0, 0.0),\n"
"       vec3(1.0, 0.0, 1.0),\n"
"       vec3(0.0, 1.0, 1.0)\n"
"   );\n"
"   FragColor = vec4(colors[colorIndex], alpha);\n"
"}\n\0";

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

// ===== Keyboard Controls =====
void processInput(GLFWwindow* window)
{
    static bool dPressed = false;
    static bool aPressed = false;

    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    // Scale up
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        scaleValue += 0.01f;

    // Scale down
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        scaleValue -= 0.01f;

    // Next color (D)
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    {
        if (!dPressed)
        {
            colorIndex++;
            if (colorIndex > 5) colorIndex = 0;
            dPressed = true;
        }
    }
    else
    {
        dPressed = false;
    }

    // Previous color (A)
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    {
        if (!aPressed)
        {
            colorIndex--;
            if (colorIndex < 0) colorIndex = 5;
            aPressed = true;
        }
    }
    else
    {
        aPressed = false;
    }

    // Increase transparency
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
        alphaValue += 0.01f;

    // Decrease transparency
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
        alphaValue -= 0.01f;

    // Clamp values
    if (alphaValue < 0.0f) alphaValue = 0.0f;
    if (alphaValue > 1.0f) alphaValue = 1.0f;
    if (scaleValue < 0.1f) scaleValue = 0.1f;
}

// ===== Main =====
int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "OpenGL Stable Colors", nullptr, nullptr);
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    glewExperimental = GL_TRUE;
    glewInit();

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_DEPTH_TEST);

    // ===== Create Shaders =====
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // ===== Triangle Data =====
    float vertices[] = {
        -0.4f, -0.3f, 0.0f,
         0.4f, -0.3f, 0.0f,
         0.0f,  0.4f, 0.0f
    };

    unsigned int indices[] = { 0, 1, 2 };

    unsigned int VBO, VAO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // ===== Render Loop =====
    while (!glfwWindowShouldClose(window))
    {
        processInput(window);

        glClearColor(0.08f, 0.08f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(shaderProgram);

        glUniform1i(glGetUniformLocation(shaderProgram, "colorIndex"), colorIndex);
        glUniform1f(glGetUniformLocation(shaderProgram, "alpha"), alphaValue);
        glUniform1f(glGetUniformLocation(shaderProgram, "scale"), scaleValue);

        glBindVertexArray(VAO);

        // Triangle 1
        glUniform1f(glGetUniformLocation(shaderProgram, "xMove"), -0.4f);
        glUniform1f(glGetUniformLocation(shaderProgram, "zMove"), 0.0f);
        glDrawElements(GL_TRIANGLES, 3, GL_UNSIGNED_INT, 0);

        // Triangle 2
        glUniform1f(glGetUniformLocation(shaderProgram, "xMove"), 0.4f);
        glUniform1f(glGetUniformLocation(shaderProgram, "zMove"), -0.5f);
        glDrawElements(GL_TRIANGLES, 3, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
