#include "GameState.h"

using namespace TurboEngine;
using namespace TurboEngine::Graphics;
using namespace TurboEngine::Input;

void GameState::Initialize()
{
	mCamera.SetPosition({ 0.0f, 2.0f, -3.0f });
	mCamera.SetLookAt({ 0.0f, 1.0f, 0.0f });

	mDirectionalLight.direction = Math::Normalize({ 1.0f, -1.0f, 1.0f });
	mDirectionalLight.ambient = { 0.4f, 0.4f, 0.4f, 1.0f };
	mDirectionalLight.diffuse = { 0.7f, 0.7f, 0.7f, 1.0f };
	mDirectionalLight.specular = { 0.9f, 0.9f, 0.9f, 1.0f };


	mCharacter01.Initialize(L"Character01/Paladin.model");

	mCharacter02.Initialize(L"Character02/Mutant.model");
	mCharacter02.transform.position.x += 2.5f;

	mCharacter03.Initialize(L"Character03/Doozy.model");
	mCharacter03.transform.position.x -= 2.5f;


	

	std::filesystem::path shaderPath = L"../../Assets/Shaders/Standard.fx";
	mStandardEffect.Initialize(shaderPath);
	mStandardEffect.SetCamera(mCamera);
	mStandardEffect.SetDirectionalLight(mDirectionalLight);

	// comic
	shaderPath = L"../../Assets/Shaders/ComicShader.fx";
	mComicEffect.Initialize(shaderPath);
	mComicEffect.SetCamera(mCamera);
	mComicEffect.SetDirectionalLight(mDirectionalLight);

	

	// Initialize render target
	const uint32_t size = 512;
}
void GameState::Terminate()
{	
	mComicEffect.Terminate();
	mStandardEffect.Terminate();
	mCharacter01.Terminate();
	mCharacter02.Terminate();
	mCharacter03.Terminate();
}
void GameState::Update(float deltaTime)
{
	UpdateCamera(deltaTime);
}

void GameState::Render()
{
	SimpleDraw::AddGroundPlane(20.0f, Colors::White);
	SimpleDraw::Render(mCamera);

	if (mUseComicShading)
	{
		mComicEffect.Begin();
			mComicEffect.Render(mCharacter01);
			mComicEffect.Render(mCharacter02);
			mComicEffect.Render(mCharacter03);
		mComicEffect.End();
	}
	else
	{
		mStandardEffect.Begin();
			mStandardEffect.Render(mCharacter01);
			mStandardEffect.Render(mCharacter02);
			mStandardEffect.Render(mCharacter03);
		mStandardEffect.End();
	}
		
}
void GameState::DebugUI()
{
	ImGui::Begin("Debug", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
	if (ImGui::CollapsingHeader("Light", ImGuiTreeNodeFlags_DefaultOpen))
	{
		if (ImGui::DragFloat3("Light Direction", &mDirectionalLight.direction.x, 0.01f))
		{
			mDirectionalLight.direction = Math::Normalize(mDirectionalLight.direction);
		}

		ImGui::ColorEdit4("Ambient##Light", &mDirectionalLight.ambient.r);
		ImGui::ColorEdit4("Diffuse##Light", &mDirectionalLight.diffuse.r);
		ImGui::ColorEdit4("Specular##Light", &mDirectionalLight.specular.r);
	}

	ImGui::Checkbox("Use Comic Shading", &mUseComicShading);
	if (mUseComicShading)
	{
		mComicEffect.DebugUI();
	}
	else
	{
		mStandardEffect.DebugUI();
	}
	ImGui::End();
}
void GameState::UpdateCamera(float deltaTime)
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