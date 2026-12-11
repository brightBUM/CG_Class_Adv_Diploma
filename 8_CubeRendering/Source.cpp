#include<glad/glad.h>
#include <GLFW/glfw3.h>
#include<iostream>
#include<string>
#include<vector>
#include<glm/glm.hpp>
#include<glm/gtc/matrix_transform.hpp>
#include"Shader.h"
#define STB_IMAGE_IMPLEMENTATION
#define Gravity -9.8
#define WIDTH 800
#define HEIGHT 800
#include<stb_image.h>

using namespace std;
using namespace glm;

#pragma region Global Variables

//global variables
//const int WIDTH = 800;
//const int HEIGHT = 800;
float worldX;
float worldY;
const float Deg2Rad = 0.0174533;
int a = 2;
float zRotation = 0.0f;
float mixValue = 0.0f;
glm::vec3 pos = glm::vec3(0.0f, 0.0f, 0.0f);
glm::vec3 dir = glm::vec3(0.0f);
glm::vec3 objectScale = glm::vec3(0.5f);

//cam variables
glm::vec3 globalUp = glm::vec3(0.0f, 1.0f, 0.0f);

glm::vec3 camPos = glm::vec3(0.0f, 0.0f, 1.0f);
glm::vec3 camFront = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 camUp = glm::vec3(0.0f, 1.0f, 0.0f);
#pragma endregion

#pragma region FwdDeclarations
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{

}
static void cursor_position_callback(GLFWwindow* window, double xpos, double ypos)
{
    worldX = 2.0f * (xpos / WIDTH) - 1.0f;
    worldY = 1.0f - 2.0f * (ypos / HEIGHT);

    /* cout << "xPos : "<< worldX << endl;
     cout << "yPos : " << worldY <<"\n" << endl;*/

}
void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (key == GLFW_KEY_SPACE && action == GLFW_PRESS)
    {
        mixValue = mixValue == 1 ? 0 : 1;
    }

}
#pragma endregion

void LoadTexture(unsigned int& texture, const char* path)
{
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    // set the texture wrapping/filtering options (on the currently bound texture object)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);


    // load and generate the texture
    int width, height, nrChannels;
    unsigned char* data = stbi_load(path, &width, &height, &nrChannels, 0);
    if (data)
    {
        switch (nrChannels)
        {
        case 3:
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
            glGenerateMipmap(GL_TEXTURE_2D);
            break;
        case 4:
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
            glGenerateMipmap(GL_TEXTURE_2D);
            break;
        default:
            break;
        }


        std::cout << "loaded texture : " << path << ", W : "
            << width << ", H : " << height << " , nrChannels : " << nrChannels << std::endl;
    }
    else
    {
        std::cout << "Failed to load texture" << std::endl;
    }
    stbi_image_free(data);
}

int main(void)
{

#pragma region WindowCreation

    GLFWwindow* window;

    /* Initialize the library */
    if (!glfwInit())
        return -1;

    /* Create a windowed mode window and its OpenGL context */
    window = glfwCreateWindow(WIDTH, HEIGHT, "CG_class", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        return -1;
    }
    /* Make the window's context current */
    glfwMakeContextCurrent(window);
    glfwSetMouseButtonCallback(window, mouse_button_callback);
    glfwSetCursorPosCallback(window, cursor_position_callback);
    glfwSetKeyCallback(window, key_callback);
    glfwSwapInterval(0);

    //glad loader
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }
#pragma endregion

#pragma region Vertex Data

    float vertices[] = {
        //pos               //col            //texCoords(uv) 
         0.5f,  0.5f, 0.0f,  1.0f,0.0f,0.0f,  1.0f,1.0f,   // top right
         0.5f, -0.5f, 0.0f,  0.0f,0.0f,1.0f,  1.0f,0.0f,   // bottom right
        -0.5f, -0.5f, 0.0f,  0.0f,1.0f,0.0f,  0.0f,0.0f,   // bottom left
        -0.5f,  0.5f, 0.0f,  1.0f,1.0f,1.0f,  0.0f,1.0f   // top left 

    };
    unsigned int indices[] = {  // note that we start from 0!
        0, 1, 3,   // first triangle
        1, 2, 3,    // second triangle
    };
    std::vector<float> cubeVertices = {
        // ===== FRONT FACE =====
        //    position           uv
        -0.5f, -0.5f,  0.5f,     0.0f, 0.0f,
         0.5f, -0.5f,  0.5f,     1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,     1.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,     0.0f, 1.0f,

        // ===== BACK FACE =====
        -0.5f, -0.5f, -0.5f,     1.0f, 0.0f,
         0.5f, -0.5f, -0.5f,     0.0f, 0.0f,
         0.5f,  0.5f, -0.5f,     0.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,     1.0f, 1.0f,

        // ===== LEFT FACE =====
        -0.5f, -0.5f, -0.5f,     0.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,     1.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,     1.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,     0.0f, 1.0f,

        // ===== RIGHT FACE =====
         0.5f, -0.5f, -0.5f,     1.0f, 0.0f,
         0.5f, -0.5f,  0.5f,     0.0f, 0.0f,
         0.5f,  0.5f,  0.5f,     0.0f, 1.0f,
         0.5f,  0.5f, -0.5f,     1.0f, 1.0f,

         // ===== TOP FACE =====
         -0.5f,  0.5f,  0.5f,     0.0f, 1.0f,
          0.5f,  0.5f,  0.5f,     1.0f, 1.0f,
          0.5f,  0.5f, -0.5f,     1.0f, 0.0f,
         -0.5f,  0.5f, -0.5f,     0.0f, 0.0f,

         // ===== BOTTOM FACE =====
         -0.5f, -0.5f,  0.5f,     0.0f, 0.0f,
          0.5f, -0.5f,  0.5f,     1.0f, 0.0f,
          0.5f, -0.5f, -0.5f,     1.0f, 1.0f,
         -0.5f, -0.5f, -0.5f,     0.0f, 1.0f
    };

    std::vector<unsigned int> cubeIndices = {
        // FRONT
        0, 1, 2,  2, 3, 0,

        // BACK
        4, 5, 6,  6, 7, 4,

        // LEFT
        8, 9, 10, 10, 11, 8,

        // RIGHT
        12, 13, 14, 14, 15, 12,

        // TOP
        16, 17, 18, 18, 19, 16,

        // BOTTOM
        20, 21, 22, 22, 23, 20
    };
#pragma endregion

#pragma region Buffers_Attributes
    //VBO - vertex buffer object
    //VAO - vertex attribute object
    //EBO - element buffer object
    unsigned int VBO, VAO, EBO;
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);
    //binding = selecting
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
    //attributes
    // 1st param - layout location
    // 2nd param - size of component
    // 5th param - total size of vertex
    // 6th param - offset within the vertex
    // 
    //pos attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    //col attribute
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    //texCoord attribute
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);
#pragma endregion

#pragma region TextureSetup

    stbi_set_flip_vertically_on_load(true);

    unsigned int houseTexture;
    unsigned int windmillTexture;
    LoadTexture(houseTexture, "Resources/Textures/cat_open.png");
    LoadTexture(windmillTexture, "Resources/Textures/cat_close.png");


#pragma endregion

    Shader defaultShader("Resources/Shaders/default.vert",
        "Resources/Shaders/default.frag");

    defaultShader.use();
    defaultShader.SetInt("texSampler0", 0);
    defaultShader.SetInt("texSampler1", 1);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, houseTexture);

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, windmillTexture);

#pragma region RenderLoop

    std::cout << "starting game loop textures project" << std::endl;

    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    float xDir = 0.0005f;
    dir = glm::vec3(0.0f);


    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    /* Loop until the user closes the window */
    while (!glfwWindowShouldClose(window))
    {
        /* Render here */
        glClear(GL_COLOR_BUFFER_BIT);
        glClearColor(0.282, 0.22, 0.369, 0.0f);

        //input
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        {
            camPos.y += 0.001f;
            //Log("camZ : " << camPos.z);
        }
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        {
            camPos.y -= 0.001f;
            //Log("camZ : " << camPos.z);
        }
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        {
            camPos.x += 0.001f;
        }
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        {
            camPos.x -= 0.001f;
        }
        Log("camX : " << camPos.x);

        pos += dir;
        //bounds
        if (pos.x + (objectScale.x / 2) >= 1.0f)
        {
            dir.x = -dir.x;
        }
        if (pos.x - (objectScale.x / 2) <= -1.0f)
        {
            dir.x = -dir.x;
        }
        if (pos.y + (objectScale.y / 2) >= 1.0f)
        {
            dir.y = -dir.y;
        }
        if (pos.y - (objectScale.y / 2) <= -1.0f)
        {
            dir.y = -dir.y;
        }

        //std::cout << glfwGetTime() << std::endl;   
        glm::mat4 model = glm::mat4(1.0f);
        glm::mat4 view = glm::mat4(1.0f);

        //cam direction from the target
        glm::vec3 camTarget = glm::vec3(0.0f);
        glm::vec3 camDir = glm::normalize(camPos - camTarget);
        glm::vec3 camRight = glm::normalize(glm::cross(globalUp, camDir));
        camUp = glm::cross(camDir, camRight);

        view = glm::translate(view, camPos);
        view = glm::lookAt(camPos, camPos + camFront, camUp);

        model = glm::translate(model, pos);
        model = glm::scale(model, objectScale);
        model = glm::rotate(model, 0.0f, glm::vec3(0.0f, 0.0f, 1.0f));

        defaultShader.use();
        defaultShader.SetMat4("model", model);
        defaultShader.SetMat4("view", view);
        defaultShader.SetFloat("mixValue", mixValue);
        defaultShader.SetVec3("objectColor", glm::vec3(1.0f, 1.0f, 1.0f));

        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (void*)(0 * sizeof(float)));

        model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(0.75f, 0.0f, 0.0f));
        model = glm::scale(model, glm::vec3(0.2f));
        //model = glm::rotate(model, (float)glfwGetTime(), glm::vec3(0.0f, 0.0f, 1.0f));

        defaultShader.use();
        defaultShader.SetMat4("model", model);
        defaultShader.SetMat4("view", view);
        defaultShader.SetFloat("mixValue", mixValue);
        defaultShader.SetVec3("objectColor", glm::vec3(1.0f, 1.0f, 1.0f));

        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (void*)(0 * sizeof(float)));
        /* Swap front and back buffers */
        glfwSwapBuffers(window);

        /* Poll for and process events */
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
#pragma endregion

}


