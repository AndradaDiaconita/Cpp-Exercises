
//Computer Graphics


#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>

//vertex Shader
const char* vertexShaderSource = R"(
    #version 330 core
    layout(location = 0) in vec3 aPos;
    uniform mat4 transform;
    void main() {
        gl_Position = transform * vec4(aPos, 1.0);
}
)";

//fragment Shader
const char* fragmentShaderSource = R"(
    #version 330 core
    out vec4 FragColor;
    void main() {
        FragColor = vec4(1.0, 0.0, 0.0, 1.0); //red
}
)";

//compile and link shaders
unsigned int createShaderProgram() {

    //vertex shader
    unsigned int vertexShader=glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, nullptr);
    glCompileShader(vertexShader);

    //fragment shader
    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, nullptr);
    glCompileShader(fragmentShader);

    //shader program
    unsigned int shaderProgram= glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return shaderProgram;
}
//vec3 changes x y and z at the same time
//handle inputs for transforming the triangle (translate, rotate, scale, escape)
void processInput(GLFWwindow* window, glm::vec3& translation, float& rotation, glm::vec3& scale) {
    const float moveSpeed = 0.001f;
    //30 DEGREES ... VERY FAST???
    const float rotationSpeed = glm::radians(30.0f);

    //slower rotating 
    //const float rotationSpeed = glm::radians(0.3f);

    const float scaleSpeed = 0.005f;

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        translation.y += moveSpeed;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        translation.y -= moveSpeed;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        translation.x -= moveSpeed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        translation.x += moveSpeed;
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
        rotation += rotationSpeed;
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
        rotation -= rotationSpeed;
    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
        scale += glm::vec3(scaleSpeed);
    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS)
        scale -= glm::vec3(scaleSpeed);
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

int main() {
    //initialize GLFW
    if (!glfwInit()) {
        std::cout << "Could not initialize GLFW" << std::endl;
        return -1;
    }

    //create window
    GLFWwindow* window = glfwCreateWindow(1280, 1024, "OpenGL Window", nullptr, nullptr);
    //makes sure "window" is affected by any OPenGL calls
    glfwMakeContextCurrent(window);

    
    //allows new openGL features
    glewExperimental = GL_TRUE;

    //initialize GLEW
    if (glewInit() != GLEW_OK) {
        std::cout << "Could not initialize GLEW" << std::endl;
        return -1;
    }

    //shader program
    unsigned int shaderProgram = createShaderProgram();
    glUseProgram(shaderProgram);

    // Define vertices for a triangle
    float verticesTriangle[] = {
        -0.5f, -0.5f, 0.0f,
         0.5f, -0.5f, 0.0f,
         0.0f,  0.5f, 0.0f
    };

    unsigned int VAO[2], VBO[2], EBO;
    glGenVertexArrays(2, VAO);
    glGenBuffers(2, VBO);
    glGenBuffers(1, &EBO);
    //bind VAO for the triangle
    glBindVertexArray(VAO[0]);

    //binds vbo, any buffer operations affect vbo
    glBindBuffer(GL_ARRAY_BUFFER, VBO[0]);
    //allocates memory for buffer, uploads vertex data to it, static_|draw means data will not change a lot
    glBufferData(GL_ARRAY_BUFFER, sizeof(verticesTriangle), verticesTriangle, GL_STATIC_DRAW);

    //defining format of vertex data
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);

    glBindVertexArray(0);

    //transformation variables. vec3 = x y z change at the same time
    glm::vec3 translation(0.0f);
    float rotation = 0.0f;
    glm::vec3 scale(1.0f);

    while (!glfwWindowShouldClose(window)) {
        processInput(window, translation, rotation, scale);

        glm::mat4 transform = glm::mat4(1.0f);
        transform = glm::translate(transform, translation);
        transform = glm::rotate(transform, rotation, glm::vec3(0.0f, 0.0f, 1.0f));
        transform = glm::scale(transform, scale);

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shaderProgram);

        //find uniform variable in shader program and set it
        unsigned int transformLoc = glGetUniformLocation(shaderProgram, "transform");
        glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(transform));

        glBindVertexArray(VAO[0]);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        //front nd back buffers
        glfwSwapBuffers(window);
        //waits for input... if removed, can't move triangle
        glfwPollEvents();
    }

    glDeleteVertexArrays(2, VAO);
    glDeleteBuffers(2, VBO);
    glDeleteBuffers(1, &EBO);
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
