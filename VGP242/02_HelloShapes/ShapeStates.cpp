#include<TurboEngine/Inc/TurboEngine.h>

#include "ShapeStates.h"


using namespace TurboEngine;
using namespace TurboEngine::Graphics;
using namespace TurboEngine::Input;

void ShapeStates::Initialize()
{
	CreateShape();
	std::filesystem::path shaderPath = L"../../Assets/Shaders/DoColor.fx";
	mVertexShader.Initialize<VertexPC>(shaderPath);
	mPixelShader.Initialize(shaderPath);
}
void ShapeStates::Terminate() 
{
	mVertices.clear();
	mPixelShader.Terminate();
	mVertexShader.Terminate();
	mMeshBuffer.Terminate();
}
void ShapeStates::Update(float deltaTime) 
{
	if (InputSystem::Get()->IsKeyPressed(KeyCode::UP))
	{
		MainApp().ChangeState("QuadState");
	}
}
void ShapeStates::Render()
{
	mVertexShader.Bind();
	mPixelShader.Bind();

	mMeshBuffer.Render();
}
void ShapeStates::CreateShape()
{
	mVertices.push_back({ {-0.5f, -0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Yellow} });
	mVertices.push_back({ { 0.0f,  0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Black} });
	mVertices.push_back({ { 0.5f, -0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Blue} });
}

void QuadState::Update(float deltaTime)
{
	if (InputSystem::Get()->IsKeyPressed(KeyCode::UP))
	{
		MainApp().ChangeState("ShapeState");
	}
	if (InputSystem::Get()->IsKeyPressed(KeyCode::DOWN))
	{
		MainApp().ChangeState("HouseState");
	}
}
void QuadState::CreateShape()
{
	mVertices.push_back({ {-0.5f, -0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Yellow} });
	mVertices.push_back({ {-0.5f,  0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Black} });
	mVertices.push_back({ { 0.5f,  0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Blue} });

	mVertices.push_back({ {-0.5f, -0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Yellow} });
	mVertices.push_back({ { 0.5f,  0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Black} });
	mVertices.push_back({ { 0.5f, -0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Blue} });
}