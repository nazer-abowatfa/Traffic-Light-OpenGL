#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>

// ================= WINDOW =================
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

// ================= GLOBAL CONTROL =================
bool forceGreen = false;   // when true -> lock traffic light to green

// ================= SHADERS =================

// Vertex Shader
const char* vertexShaderSource =
"#version 330 core\n"
"layout (location = 0) in vec3 aPos;\n"
"uniform float offsetY;\n"
"void main()\n"
"{\n"
"   gl_Position = vec4(aPos.x, aPos.y + offsetY, aPos.z, 1.0);\n"
"}";

// Fragment Shader
const char* fragmentShaderSource =
"#version 330 core\n"
"out vec4 FragColor;\n"
"uniform vec3 objectColor;\n"
"void main()\n"
"{\n"
"   FragColor = vec4(objectColor,1.0);\n"
"}";

// ================= INPUT =================
void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    // Press G -> force green light
    if (glfwGetKey(window, GLFW_KEY_G) == GLFW_PRESS)
        forceGreen = true;

    // Press N -> return to normal loop
    if (glfwGetKey(window, GLFW_KEY_N) == GLFW_PRESS)
        forceGreen = false;
}

// ================= MAIN =================
int main()
{
    glfwInit();

    GLFWwindow* window =
        glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT,
            "Traffic Light Project", NULL, NULL);

    glfwMakeContextCurrent(window);

    glewInit();

    // ================= SHADER SETUP =================
    unsigned int vertexShader =
        glCreateShader(GL_VERTEX_SHADER);

    glShaderSource(vertexShader, 1,
        &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    unsigned int fragmentShader =
        glCreateShader(GL_FRAGMENT_SHADER);

    glShaderSource(fragmentShader, 1,
        &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    unsigned int shaderProgram =
        glCreateProgram();

    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // ================= LIGHT RECTANGLE =================
    float lightVertices[] =
    {
         0.1f,  0.2f, 0.0f,
         0.1f, -0.2f, 0.0f,
        -0.1f, -0.2f, 0.0f,
        -0.1f,  0.2f, 0.0f
    };

    // ================= BACKGROUND BOX =================
    float boxVertices[] =
    {
         0.3f,  0.8f, 0.0f,
         0.3f, -0.8f, 0.0f,
        -0.3f, -0.8f, 0.0f,
        -0.3f,  0.8f, 0.0f
    };

    unsigned int indices[] =
    {
        0,1,3,
        1,2,3
    };

    // ===== LIGHT VAO =====
    unsigned int VAO, VBO, EBO;
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER,
        sizeof(lightVertices),
        lightVertices,
        GL_STATIC_DRAW);

    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
        sizeof(indices),
        indices,
        GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT,
        GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // ===== BOX VAO =====
    unsigned int boxVAO, boxVBO, boxEBO;
    glGenVertexArrays(1, &boxVAO);
    glBindVertexArray(boxVAO);

    glGenBuffers(1, &boxVBO);
    glBindBuffer(GL_ARRAY_BUFFER, boxVBO);
    glBufferData(GL_ARRAY_BUFFER,
        sizeof(boxVertices),
        boxVertices,
        GL_STATIC_DRAW);

    glGenBuffers(1, &boxEBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, boxEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
        sizeof(indices),
        indices,
        GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT,
        GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    int colorLoc =
        glGetUniformLocation(shaderProgram, "objectColor");

    int offsetLoc =
        glGetUniformLocation(shaderProgram, "offsetY");// ================= RENDER LOOP =================
    while (!glfwWindowShouldClose(window))
    {
        processInput(window);

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shaderProgram);

        // ===== Draw traffic light box =====
        glUniform3f(colorLoc,
            0.05f, 0.05f, 0.05f);

        glUniform1f(offsetLoc, 0.0f);

        glBindVertexArray(boxVAO);
        glDrawElements(GL_TRIANGLES,
            6, GL_UNSIGNED_INT, 0);

        // ===== Traffic Logic =====
        int state;

        if (forceGreen)
        {
            state = 6; // always green
        }
        else
        {
            float time = glfwGetTime();
            state = ((int)time) % 9;
        }

        // ===== RED =====
        if (state < 3)
            glUniform3f(colorLoc, 1, 0, 0);
        else
            glUniform3f(colorLoc, 0.3f, 0, 0);

        glUniform1f(offsetLoc, 0.5f);
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        // ===== YELLOW =====
        if (state >= 3 && state < 6)
            glUniform3f(colorLoc, 1, 1, 0);
        else
            glUniform3f(colorLoc, 0.3f, 0.3f, 0);

        glUniform1f(offsetLoc, 0.0f);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        // ===== GREEN =====
        if (state >= 6)
            glUniform3f(colorLoc, 0, 1, 0);
        else
            glUniform3f(colorLoc, 0, 0.3f, 0);

        glUniform1f(offsetLoc, -0.5f);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}