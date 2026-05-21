#include<TurboEngine/Inc/TurboEngine.h>

#include "ShapeStates.h"


using namespace TurboEngine;
using namespace TurboEngine::Graphics;
using namespace TurboEngine::Input;

void ShapeStates::Initialize()
{
	mCamera.SetPosition({ 0.0f, 1.0f, -3.0f });
	mCamera.SetLookAt({ 0.0f, 0.0f, 0.0f });

	CreateShape();
	mMeshBuffer.Initialize(mVertices.data(), sizeof(VertexPC), mVertices.size());
	std::filesystem::path shaderPath = L"../../Assets/Shaders/DoTransform.fx";
	mVertexShader.Initialize<VertexPC>(shaderPath);
	mPixelShader.Initialize(shaderPath);
	mConstantBuffer.Initialize(sizeof(Math::Matrix4));
}
void ShapeStates::Terminate() 
{
	mVertices.clear();
	mConstantBuffer.Terminate();
	mPixelShader.Terminate();
	mVertexShader.Terminate();
	mMeshBuffer.Terminate();
}
void ShapeStates::Update(float deltaTime) 
{
	InputSystem* input = Input::InputSystem::Get();
	const float moveSpeed = input->IsKeyDown(KeyCode::LSHIFT) ? 10.0f : 1.0f;
	const float turnSpeed = 0.1f;

	if (input->IsKeyDown(KeyCode::W))
	{
		mCamera.Walk(moveSpeed * deltaTime);
	}
	if (input->IsKeyDown(KeyCode::S))
	{
		mCamera.Walk(-moveSpeed * deltaTime);
	}
	if (input->IsKeyDown(KeyCode::D))
	{
		mCamera.Strafe(moveSpeed * deltaTime);
	}
	if (input->IsKeyDown(KeyCode::A))
	{
		mCamera.Strafe(-moveSpeed * deltaTime);
	}
	if (input->IsKeyDown(KeyCode::E))
	{
		mCamera.Rise(moveSpeed * deltaTime);
	}
	if (input->IsKeyDown(KeyCode::Q))
	{
		mCamera.Rise(-moveSpeed * deltaTime);
	}

	if (input->IsMouseDown(MouseButton::RBUTTON))
	{
		mCamera.Yaw(input->GetMouseMoveX() * turnSpeed * deltaTime);
		mCamera.Pitch(input->GetMouseMoveY() * turnSpeed * deltaTime);
	}

}
void ShapeStates::Render()
{
	// prepare the gpu
	mVertexShader.Bind();
	mPixelShader.Bind();

	// sync constant buffer
	mConstantBuffer.BindVS(0);
	
	// update buffer data
	Math::Matrix4 matWorld = Math::Matrix4::Identity;
	Math::Matrix4 matView = mCamera.GetViewMatrix();
	Math::Matrix4 matProj = mCamera.GetProjectionMatrix();
	Math::Matrix4 wvp = matWorld * matView * matProj;
	wvp = Math::Transpose(wvp);
	mConstantBuffer.Update(&wvp);

	mMeshBuffer.Render();
}
void ShapeStates::CreateShape()
{
	//mVertices.push_back({ {-0.5f, -0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Yellow} });
	//mVertices.push_back({ { 0.0f,  0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Black} });
	//mVertices.push_back({ { 0.5f, -0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Blue} });

	// Front Face
	mVertices.push_back({ {-0.5f, -0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Blue}});
	mVertices.push_back({ {-0.5f,  0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Blue} });
	mVertices.push_back({ { 0.5f,  0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Blue} });

	mVertices.push_back({ {-0.5f, -0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Blue} });
	mVertices.push_back({ { 0.5f,  0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Blue} });
	mVertices.push_back({ { 0.5f, -0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Blue} });
	// Back Face
	mVertices.push_back({ {-0.5f, -0.5f, 1.0f}, {TurboEngine::Graphics::Colors::Blue} });
	mVertices.push_back({ {-0.5f,  0.5f, 1.0f}, {TurboEngine::Graphics::Colors::Blue} });
	mVertices.push_back({ { 0.5f,  0.5f, 1.0f}, {TurboEngine::Graphics::Colors::Blue} });
										   
	mVertices.push_back({ {-0.5f, -0.5f, 1.0f}, {TurboEngine::Graphics::Colors::Blue} });
	mVertices.push_back({ { 0.5f,  0.5f, 1.0f}, {TurboEngine::Graphics::Colors::Blue} });
	mVertices.push_back({ { 0.5f, -0.5f, 1.0f}, {TurboEngine::Graphics::Colors::Blue} });
	// Top Face
	mVertices.push_back({ {-0.5f,  0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Blue} });
	mVertices.push_back({ {-0.5f,  0.5f, 1.0f}, {TurboEngine::Graphics::Colors::Blue} });
	mVertices.push_back({ { 0.5f,  0.5f, 1.0f}, {TurboEngine::Graphics::Colors::Blue} });

	mVertices.push_back({ {-0.5f,  0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Blue} });
	mVertices.push_back({ { 0.5f,  0.5f, 1.0f}, {TurboEngine::Graphics::Colors::Blue} });
	mVertices.push_back({ { 0.5f,  0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Blue} });
	// Bottom Face
	mVertices.push_back({ {-0.5f, -0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Blue} });
	mVertices.push_back({ { 0.5f, -0.5f, 1.0f}, {TurboEngine::Graphics::Colors::Blue} });
	mVertices.push_back({ {-0.5f, -0.5f, 1.0f}, {TurboEngine::Graphics::Colors::Blue} });
								  
	mVertices.push_back({ {-0.5f, -0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Blue} });
	mVertices.push_back({ { 0.5f, -0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Blue} });
	mVertices.push_back({ { 0.5f, -0.5f, 1.0f}, {TurboEngine::Graphics::Colors::Blue} });
	// Right Face
	mVertices.push_back({ { 0.5f, -0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Blue} });
	mVertices.push_back({ { 0.5f,  0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Blue} });
	mVertices.push_back({ { 0.5f,  0.5f, 1.0f}, {TurboEngine::Graphics::Colors::Blue} });

	mVertices.push_back({ { 0.5f, -0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Blue} });
	mVertices.push_back({ { 0.5f,  0.5f, 1.0f}, {TurboEngine::Graphics::Colors::Blue} });
	mVertices.push_back({ { 0.5f, -0.5f, 1.0f}, {TurboEngine::Graphics::Colors::Blue} });
	// Left Face
	mVertices.push_back({ {-0.5f, -0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Blue} });
	mVertices.push_back({ {-0.5f,  0.5f, 1.0f}, {TurboEngine::Graphics::Colors::Blue} });
	mVertices.push_back({ {-0.5f,  0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Blue} });

	mVertices.push_back({ {-0.5f, -0.5f, 0.0f}, {TurboEngine::Graphics::Colors::Blue} });
	mVertices.push_back({ {-0.5f, -0.5f, 1.0f}, {TurboEngine::Graphics::Colors::Blue} });
	mVertices.push_back({ {-0.5f,  0.5f, 1.0f}, {TurboEngine::Graphics::Colors::Blue} });
}

