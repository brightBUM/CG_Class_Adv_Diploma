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
#include "Source.h"

using namespace std;
using namespace glm;

#pragma region Global Variables

//global variables
//const int WIDTH = 800;
//const int HEIGHT = 800;
float worldX;
float worldY;
const float Deg2Rad = 0.0174533;
float zRotation = 0.0f;
glm::vec3 pos = glm::vec3(0.0f);
glm::vec3 dir = glm::vec3(0.0f);
glm::vec3 objectScale = glm::vec3(0.5f);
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
        zRotation += 30.0f;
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

    unsigned int houseTexture = 0; 
    unsigned int windmillTexture = 0;
    LoadTexture(houseTexture, "Resources/Textures/building.jpg");
    LoadTexture(windmillTexture, "Resources/Textures/windmill_flat_1.png");

    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
#pragma endregion

    Shader defaultShader("Resources/Shaders/default.vert",
        "Resources/Shaders/default.frag");

#pragma region RenderLoop

    std::cout << "starting game loop textures project" << std::endl;
   
    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    float xDir = 0.0005f;
    dir = glm::vec3(0.0001f, 0.0002f, 0.0f);
    /* Loop until the user closes the window */
    while (!glfwWindowShouldClose(window))
    {
        /* Render here */
        glClear(GL_COLOR_BUFFER_BIT);
        glClearColor(0.282, 0.22, 0.369, 0.0f);

        //input
        /*if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        {
            yPos += 0.0001f;
        }
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        {
            yPos -= 0.0001f;
        }
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        {
            xPos += 0.0001f;
        }
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        {
            xPos -= 0.0001f;
        }*/
        
        pos += dir;
        //bounds
        if (pos.x+(objectScale.x/2) >= 1.0f)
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
        model = glm::translate(model, pos);
        model = glm::scale(model, objectScale);
        model = glm::rotate(model, zRotation*Deg2Rad, glm::vec3(0.0f, 0.0f, 1.0f));
        
        defaultShader.use(); 
        defaultShader.SetMat4("model", model);
        defaultShader.SetVec3("objectColor", glm::vec3(1.0f, 1.0f, 1.0f));
        defaultShader.SetFloat("texSampler", 0);
        glBindTexture(GL_TEXTURE_2D, houseTexture);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, (void*)(0 * sizeof(float)));
        
        
        model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(0.0f,0.0f,0.0f));
        model = glm::scale(model, glm::vec3(0.5f, 0.5f, 0.0f));
        model = glm::rotate(model, zRotation * Deg2Rad, glm::vec3(0.0f, 0.0f, 1.0f));
        defaultShader.use();
        defaultShader.SetMat4("model", model);
        glBindTexture(GL_TEXTURE_2D, windmillTexture);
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


