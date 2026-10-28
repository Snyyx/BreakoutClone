#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>

// Vertex shader using 2D positions and an offset vector
constexpr const char* vertexSource = R"(
#version 330 core
layout (location = 0) in vec2 position;
uniform vec2 offset;
uniform vec2 scale;
void main() {
    vec2 scaledPosition = position * scale;
    gl_Position = vec4(scaledPosition.x + offset.x, scaledPosition.y + offset.y, 0.0, 1.0);
}
)";

// Fragment shader for the bright cyan color
constexpr const char* fragmentSource = R"(
#version 330 core
out vec4 color;
void main() {
    color = vec4(0.2, 0.75, 0.95, 1.0);
}
)";

// Simple helper to compile a shader and check for errors
GLuint compileShader(GLenum type, const char* source) {
    const GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint success = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char log[512]{};
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        std::cerr << "Shader compilation failed: " << log << '\n';
    }
    return shader;
}

// Links vertex and fragment shaders into a usable shader program
GLuint createProgram() {
    const GLuint vertex = compileShader(GL_VERTEX_SHADER, vertexSource);
    const GLuint fragment = compileShader(GL_FRAGMENT_SHADER, fragmentSource);

    const GLuint program = glCreateProgram();
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);
    glLinkProgram(program);

    glDeleteShader(vertex);
    glDeleteShader(fragment);
    return program;
}

// Game Objects structs
struct Paddle {
    float posX = 0.0f;
    float posY = -0.75f;
    float scaleX = 1.0f;
    float scaleY = 0.1f;
    float moveSpeed = 2.5f;
};

struct Brick {
    float posX, posY;
    float scaleX, scaleY;
    bool destroyed = false;
};

struct Ball {
    float posX = 0.0f;
    float posY = 0.0f;
    float scaleX = 0.05f;
    float scaleY = 0.05f;
    float velocityX = 1.0f;
    float velocityY = 1.5f;
};

// AABB Collision function
template <typename T1, typename T2>
bool checkCollision(const T1& a, const T2& b) {
    float aHalfW = 0.25f * a.scaleX;
    float aHalfH = 0.25f * a.scaleY;
    float bHalfW = 0.25f * b.scaleX;
    float bHalfH = 0.25f * b.scaleY;

    bool collisionX = a.posX + aHalfW >= b.posX - bHalfW &&
                      b.posX + bHalfW >= a.posX - aHalfW;

    bool collisionY = a.posY + aHalfH >= b.posY - bHalfH &&
                      b.posY + bHalfH >= a.posY - aHalfH;

    return collisionX && collisionY;
}


int main() {
    // Initialize GLFW and Window
    if (!glfwInit()) return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(960, 640, "2D Game Engine", nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    // Load OpenGL Functions via GLAD
    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
        std::cerr << "Failed to load OpenGL functions.\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }
    glfwSwapInterval(1); // Enable VSync

    // Compile Shaders and Get Uniform Location
    const GLuint program = createProgram();
    const GLint offsetLocation = glGetUniformLocation(program, "offset");
    const GLint scaleLocation = glGetUniformLocation(program, "scale");

    // Geometry Setup (A static quad centered at 0,0)
    const float vertices[] = {
        -0.25f, -0.25f, // Bottom Left
         0.25f, -0.25f, // Bottom Right
         0.25f,  0.25f, // Top Right
        -0.25f,  0.25f  // Top Left
    };
    const unsigned int indices[] = {
        0, 1, 2, // First Triangle
        2, 3, 0  // Second Triangle
    };

    GLuint vao = 0, vbo = 0, ebo = 0;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);

    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), nullptr);
    glEnableVertexAttribArray(0);



    // The paddle
    Paddle paddle;

    // The bricks
    std::vector<Brick> bricks;
    for (int x = -4; x <= 4; x++){
        for (int y = 0; y < 3; y++){
            bricks.push_back({
                x * 0.17f,          // posX
                0.6f + (y * 0.1f), // posY
                0.3f,               // scaleX
                0.12f,              // scaleY
                false               // destroyed
            });
        }
    } 

    // The ball
    Ball ball;

    // Game variables
    float previousFrame = static_cast<float>(glfwGetTime());
    float deltaTime = 0.0f;

    // Input Processing Function
    auto processInput = [&](GLFWwindow* win) {
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - previousFrame;
        previousFrame = currentFrame;

        float paddleDistance = paddle.moveSpeed * deltaTime;

        //if (glfwGetKey(win, GLFW_KEY_W) == GLFW_PRESS || glfwGetKey(win, GLFW_KEY_UP) == GLFW_PRESS)    posY += distance;
        //if (glfwGetKey(win, GLFW_KEY_S) == GLFW_PRESS || glfwGetKey(win, GLFW_KEY_DOWN) == GLFW_PRESS)  posY -= distance;
        if (glfwGetKey(win, GLFW_KEY_A) == GLFW_PRESS || glfwGetKey(win, GLFW_KEY_LEFT) == GLFW_PRESS)  paddle.posX -= paddleDistance;
        if (glfwGetKey(win, GLFW_KEY_D) == GLFW_PRESS || glfwGetKey(win, GLFW_KEY_RIGHT) == GLFW_PRESS) paddle.posX += paddleDistance;
    };

    // Main Core Game Loop
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        
        processInput(window); // updates de paddle position based on input.

        // Collision and physics logic
        // Move the ball
        ball.posX += ball.velocityX * deltaTime;
        ball.posY += ball.velocityY * deltaTime;

        // Wall collisions (Left/Right/Top)
        if (ball.posX > 0.95f || ball.posX < -0.95f) ball.velocityX = -ball.velocityX;
        if (ball.posY > 0.95f) ball.velocityY = -ball.velocityY;

        // Paddle collision
        if (checkCollision(ball, paddle)) {
            ball.velocityY = -ball.velocityY;
            // Optional twist based on where it hit the paddle:
            float hitFactor = (ball.posX - paddle.posX) / (paddle.scaleX * 0.25f);
            ball.velocityX = hitFactor * 2.0f;
        }

        // Brick collisions
        for (auto& brick : bricks) {
            if (brick.destroyed) continue;
            if (checkCollision(ball, brick)) {
                brick.destroyed = true;
                ball.velocityY = -ball.velocityY;
                break; // Stop checking after hitting one brick per frame
            }
        }

        // Adjust for window resizing dynamically
        int width = 0, height = 0;
        glfwGetFramebufferSize(window, &width, &height);
        glViewport(0, 0, width, height);

        // Clear with a clean dark background color
        glClearColor(0.06f, 0.08f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        
        // Activate shader, and bind the VAO ONCE for everything
        glUseProgram(program);
        glBindVertexArray(vao);

        // Draw the paddle
        glUniform2f(offsetLocation, paddle.posX, paddle.posY);
        glUniform2f(scaleLocation, paddle.scaleX, paddle.scaleY);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);

        // Draw the bricks
        for (const auto& brick: bricks) {
            if (brick.destroyed) continue; // Skip the broken bricks

            glUniform2f(offsetLocation, brick.posX, brick.posY);
            glUniform2f(scaleLocation, brick.scaleX, brick.scaleY);
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
        }

        // Draw the ball
        glUniform2f(offsetLocation, ball.posX, ball.posY);
        glUniform2f(scaleLocation, ball.scaleX, ball.scaleY);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);

        glfwSwapBuffers(window);
    }

    // Cleanup
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
    glDeleteBuffers(1, &ebo);
    glDeleteProgram(program);
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
