#include<glad/glad.h>
#include <GLFW/glfw3.h>
#include<iostream>
#include<string>
#include<vector>
#include<glm/glm.hpp>
#include<glm/gtc/matrix_transform.hpp>
#include"Shader.h"
#include<Camera.h>
#include"SphereData.hpp"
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
float worldX,prevX, deltaMouseX;
float worldY,prevY, deltaMouseY;
const float Deg2Rad = 0.0174533;
int a = 2;
float zRotation = 0.0f;
float mixValue = 0.0f;
glm::vec3 pos = glm::vec3(0.0f, 0.0f, 2.0f);
glm::vec3 dir = glm::vec3(0.0f);
glm::vec3 objectScale = glm::vec3(1.0f);

//cam variables
glm::vec3 globalUp = glm::vec3(0.0f, 1.0f, 0.0f);

glm::vec3 camPos = glm::vec3(0.0f, 1.5f, 4.0f);
glm::vec3 camFront = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 camUp = glm::vec3(0.0f, 1.0f, 0.0f);

//fps variables
double currentFrameTime = 0.0f;
double prevFrameTime = 0.0f;
double delta = 0.0f;
int frameCounter = 0;
float timer = 0.0f;

#pragma endregion

#pragma region FwdDeclarations
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{

}
static void cursor_position_callback(GLFWwindow* window, double xpos, double ypos)
{
    prevX = worldX;
    prevY = worldY;

   /* worldX = 2.0f * (xpos / WIDTH) - 1.0f;
    worldY = 1.0f - 2.0f * (ypos / HEIGHT);*/

    worldX = xpos;
    worldY = ypos;

   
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
void FPSCounter(GLFWwindow* window)
{
    prevFrameTime = currentFrameTime;
    currentFrameTime = glfwGetTime();
    delta = currentFrameTime - prevFrameTime;
    frameCounter++;
    timer += delta;
    if (timer >= 1.0f)
    {
        std::string title = "CG Class | FPS : " +
            std::to_string(frameCounter) + " | delta : " + std::to_string(delta);
        glfwSetWindowTitle(window, title.c_str());
        frameCounter = 0;
        timer = 0;
    }
}
void CameraInput(GLFWwindow* window,Camera& cam)
{
    //keyboard
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    {
        cam.ProcessKeyboard(FORWARD, delta);
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    {
        cam.ProcessKeyboard(BACKWARD, delta);
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    {
        cam.ProcessKeyboard(LEFT, delta);
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    {
        cam.ProcessKeyboard(RIGHT, delta);
    }
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
    {
        cam.ProcessKeyboard(DOWN, delta);
    }
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
    {
        cam.ProcessKeyboard(UP, delta);
    }

    //mouse
    
    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS)
    {
        deltaMouseX = worldX - prevX;
        deltaMouseY = prevY - worldY;
        cam.ProcessMouseMovement(deltaMouseX*delta, deltaMouseY*delta);
    }
    //Log("camPos : " << cam.Position.z);
}

#pragma endregion

void LoadTexture(unsigned int& texture, const char* path)
{
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    // set the texture wrapping/filtering options (on the currently bound texture object)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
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
    //glfwSwapInterval(1);

    //glad loader
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }
#pragma endregion

#pragma region Vertex Data

    float vertices[] = {
        //pos               //texCoords(uv) 
         0.5f, 0.0f,  0.5f,  1.0f,1.0f,   // top right
         0.5f, 0.0f, -0.5f,  1.0f,0.0f,   // bottom right
        -0.5f, 0.0f, -0.5f,  0.0f,0.0f,   // bottom left
        -0.5f, 0.0f,  0.5f,  0.0f,1.0f   // top left 

    };
    unsigned int indices[] = {  // note that we start from 0!
        0, 1, 3,   // first triangle
        1, 2, 3,    // second triangle
    };
    
    float cubeVertices[] = {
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
    unsigned int cubeIndices[] = {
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

    float pyramidVertices[] = {
        //pos               //texCoords(uv) 
         0.5f, -0.5f,  0.5f,  1.0f,1.0f,   // top right
         0.5f, -0.5f, -0.5f,  1.0f,0.0f,   // bottom right
        -0.5f, -0.5f, -0.5f,  0.0f,0.0f,   // bottom left
        -0.5f, -0.5f,  0.5f,  0.0f,1.0f,   // top left 
         0.0f,  0.5f,  0.0f,  0.5f,0.5f,   //top most
    };
    unsigned int pyramidindices[] = {  // note that we start from 0!
        0, 1, 3,   // first triangle
        1, 2, 3,    // second triangle
        0,1,4,
        1,2,4,
        2,3,4,
        3,0,4
    };

    auto sphereData = GenerateSphere(1.0f, 5, 5);
    
#pragma endregion

#pragma region PyramidBuffers
    //VBO - vertex buffer object
    //VAO - vertex attribute object
    //EBO - element buffer object
    unsigned int pyVBO, pyVAO, pyEBO;
    glGenBuffers(1, &pyVBO);
    glGenBuffers(1, &pyEBO);

    glGenVertexArrays(1, &pyVAO);
    glBindVertexArray(pyVAO);
    //binding = selecting
    glBindBuffer(GL_ARRAY_BUFFER, pyVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(pyramidVertices), pyramidVertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, pyEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(pyramidindices), pyramidindices, GL_STATIC_DRAW);
   
    //pos attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    //texCoord attribute
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
#pragma endregion

#pragma region CubeBuffers
    //VBO - vertex buffer object
    //VAO - vertex attribute object
    //EBO - element buffer object
    unsigned int cubeVBO, cubeVAO, cubeEBO;
    glGenBuffers(1, &cubeVBO);
    glGenBuffers(1, &cubeEBO);

    glGenVertexArrays(1, &cubeVAO);
    glBindVertexArray(cubeVAO);
    //binding = selecting
    glBindBuffer(GL_ARRAY_BUFFER, cubeVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cubeVertices), cubeVertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, cubeEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(cubeIndices), cubeIndices, GL_STATIC_DRAW);

    //pos attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    //texCoord attribute
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
#pragma endregion

#pragma region planeBuffers
    //VBO - vertex buffer object
    //VAO - vertex attribute object
    //EBO - element buffer object
    unsigned int planeVBO, planeVAO, planeEBO;
    glGenBuffers(1, &planeVBO);
    glGenBuffers(1, &planeEBO);

    glGenVertexArrays(1, &planeVAO);
    glBindVertexArray(planeVAO);
    //binding = selecting
    glBindBuffer(GL_ARRAY_BUFFER, planeVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, planeEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    //pos attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    //texCoord attribute
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
#pragma endregion

#pragma region TextureSetup

    stbi_set_flip_vertically_on_load(true);

    unsigned int brickTexture;
    unsigned int containerTexture;
    unsigned int whiteTileTexture;
    LoadTexture(brickTexture, "Resources/Textures/brick.jpg");
    LoadTexture(containerTexture, "Resources/Textures/container2.png");
    LoadTexture(whiteTileTexture, "Resources/Textures/long_white_tiles_diff_1k.jpg");

    Shader defaultShader("Resources/Shaders/default.vert",
        "Resources/Shaders/default.frag");

    defaultShader.use();
    defaultShader.SetInt("texSampler0", 0);
    defaultShader.SetInt("texSampler1", 1);

   
#pragma endregion

    Camera cam(camPos, globalUp,-90.0f,-45.0f);

#pragma region RenderLoop

    std::cout << "starting game loop textures project" << std::endl;

    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    float xDir = 0.0005f;
    dir = glm::vec3(0.0f);


    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glEnable(GL_DEPTH_TEST);
    /* Loop until the user closes the window */
    while (!glfwWindowShouldClose(window))
    {
        /* Render here */
        glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glClearColor(0.282, 0.22, 0.369, 0.0f);

        //input
        FPSCounter(window);
        CameraInput(window, cam);
       /* Log("cam pos : " << cam.Position.x<<", "<< cam.Position.y <<", " << cam.Position.z);
        Log("cam rot Yaw : " << cam.Yaw << " , cam pitch " << cam.Pitch);*/
        //std::cout << glfwGetTime() << std::endl;   
        glm::mat4 model = glm::mat4(1.0f);
        glm::mat4 view = glm::mat4(1.0f);
        glm::mat4 proj = glm::mat4(1.0f);

        //view
        view = cam.GetViewMatrix();

        //proj
        proj = glm::perspective(glm::radians(45.0f), (float)WIDTH / (float)HEIGHT, 0.1f, 100.0f);

        model = glm::translate(model, pos);
        model = glm::scale(model, objectScale);
        model = glm::rotate(model, (float)glfwGetTime(), glm::vec3(0.0f, 1.0f, 0.0f));

        defaultShader.use();
        defaultShader.SetMat4("model", model);
        defaultShader.SetMat4("view", view);
        defaultShader.SetMat4("proj", proj);
        defaultShader.SetFloat("mixValue", mixValue);
        defaultShader.SetFloat("tiling", 5.0f);
        defaultShader.SetVec3("objectColor", glm::vec3(1.0f, 1.0f, 1.0f));

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, brickTexture);

        glBindVertexArray(pyVAO);
        glDrawElements(GL_TRIANGLES, 18, GL_UNSIGNED_INT, (void*)(0 * sizeof(float)));

        model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(0.0f,0.0f,0.0f));

        defaultShader.use();
        defaultShader.SetMat4("model", model);
        defaultShader.SetMat4("view", view);
        defaultShader.SetMat4("proj", proj);
        defaultShader.SetFloat("mixValue", mixValue);
        defaultShader.SetFloat("tiling", 1.0f);
        defaultShader.SetVec3("objectColor", glm::vec3(1.0f, 1.0f, 1.0f));

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, containerTexture);

        glBindVertexArray(cubeVAO);
        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, (void*)(0 * sizeof(float)));
       
        model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(0.0f, -1.0f, 0.0f));
        model = glm::scale(model, glm::vec3(5.0f, 0.0f, 5.0f));

        defaultShader.use();
        defaultShader.SetMat4("model", model);
        defaultShader.SetMat4("view", view);
        defaultShader.SetMat4("proj", proj);
        defaultShader.SetFloat("mixValue", mixValue);
        defaultShader.SetFloat("tiling", 3.0f);
        defaultShader.SetVec3("objectColor", glm::vec3(1.0f, 1.0f, 1.0f));

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, whiteTileTexture);

        glBindVertexArray(planeVAO);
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


