#pragma once
#include<vector>
#include<glad/glad.h>
class Mesh
{
	std::vector<float> vertices;
	std::vector<unsigned int> indices;
	unsigned int VBO, VAO, EBO;
public:
	Mesh(std::vector<float> v, std::vector<unsigned int> i);
	void CreateBuffers();
	void Render(unsigned int& texture);
};

