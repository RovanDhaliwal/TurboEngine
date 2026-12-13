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



	mCharacter.Initialize(L"Character01/Paladin.model");

	mTerrian.Initialize(L"../../Assets/Textures/terrain/heightmap_512x512.raw", 30.0f);
	mGround.meshBuffer.Initialize(mTerrian.mesh);
	mGround.diffuseMapId = TextureManager::Get()->LoadTexture("terrain/grass_2048.jpg");
	mGround.specMapId = TextureManager::Get()->LoadTexture("terrain/dirt_seamless.jpg");

	std::filesystem::path shaderPath = L"../../Assets/Shaders/Standard.fx";
	mStandardEffect.Initialize(shaderPath);
	mStandardEffect.SetCamera(mCamera);
	mStandardEffect.SetDirectionalLight(mDirectionalLight);
	mStandardEffect.SetShadowMap(mShadowEffect.GetDepthMap());
	mStandardEffect.SetLightCamera(mShadowEffect.GetLightCamera());

	mShadowEffect.Initialize();
	mShadowEffect.SetDirectionalLight(mDirectionalLight);

	mTerrianEffect.Initialize();
	mTerrianEffect.SetCamera(mCamera);
	mTerrianEffect.SetDirectionalLight(mDirectionalLight);
	mTerrianEffect.SetLightCamera(mShadowEffect.GetLightCamera());
	mTerrianEffect.SetShadowMap(mShadowEffect.GetDepthMap());

	Math::Vector3 centerOfMap = Math::Vector3::Zero;
	centerOfMap.x = static_cast<float>(mTerrian.columns) * 0.5f;
	centerOfMap.z = static_cast<float>(mTerrian.rows) * 0.5f;
	centerOfMap.y = mTerrian.GetHeight(centerOfMap);

	Math::Vector3 cameraPosition = centerOfMap + mCamera.GetPosition();
	cameraPosition.y = mTerrian.GetHeight(cameraPosition) + 2.0f;
	mCamera.SetPosition(cameraPosition);

	mCharacter.transform.position = centerOfMap;
	mCharacter.transform.position.y = mTerrian.GetHeight(mCharacter.transform.position);

	mShadowEffect.SetFocus(centerOfMap);
}
void GameState::Terminate()
{
	mShadowEffect.Terminate();
	mGround.Terminate();
	mCharacter.Terminate();
	mStandardEffect.Terminate();
	
}
void GameState::Update(float deltaTime)
{
	UpdateCamera(deltaTime);
}

void GameState::Render()
{
	mShadowEffect.Begin();
		mShadowEffect.Render(mCharacter);
	mShadowEffect.End();


	mStandardEffect.Begin();
		mStandardEffect.Render(mCharacter);
	mStandardEffect.End();
	
	mTerrianEffect.Begin();
		mTerrianEffect.Render(mGround);
	mTerrianEffect.End();
	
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
	mStandardEffect.DebugUI();
	mShadowEffect.DebugUI();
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