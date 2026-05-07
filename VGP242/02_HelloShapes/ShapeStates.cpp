#include<TurboEngine/Inc/TurboEngine.h>

#include "ShapeStates.h"

using namespace TurboEngine;
using namespace TurboEngine::Graphics;

void ShapeStates::Initialize()
{
	CreateShape();
	std::filesystem::path shaderPath = L"../../Assets/Shaders/DoColor.fx";
	mVertexShader.Initialize<VertexPC>(shaderPath);
}
void ShapeStates::Terminate() 
{
	mVertices.clear();
	

}
void ShapeStates::Update(float deltaTime) 
{

}
void ShapeStates::Render()
{
	
}
void ShapeStates::CreateShape()
{
	mVertices.push_back({ {-0.5f, -0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Yellow} });
	mVertices.push_back({ { 0.0f,  0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Black} });
	mVertices.push_back({ { 0.5f, -0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Blue} });
}

void QuadState::Update(float deltaTime)
{

}
void QuadState::CreateShape()
{

}