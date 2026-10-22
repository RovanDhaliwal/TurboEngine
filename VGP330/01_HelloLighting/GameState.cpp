#include "GameState.h"

using namespace TurboEngine;
using namespace TurboEngine::Graphics;
using namespace TurboEngine::Input;

void GameState::Initialize()
{
	mCamera.SetPosition({ 0.0f, 1.0f, -20.0f });
	mCamera.SetLookAt({ 0.0f, 0.0f, 0.0f });

	mDirectionalLight.direction = Math::Normalize({ 1.0f, -1.0f, 1.0f });
	mDirectionalLight.ambient = { 0.4f, 0.4f, 0.4f, 1.0f };
	mDirectionalLight.diffuse = { 0.7f, 0.7f, 0.7f, 1.0f };
	mDirectionalLight.specular = { 0.9f, 0.9f, 0.9f, 1.0f };

	Mesh mesh = MeshBuilder::CreateSphere(30, 30, 1.0f);


	mRenderObject.meshBuffer.Initialize(mesh);
	TextureManager* tm = TextureManager::Get();
	mRenderObject.diffuseMapId = tm->LoadTexture("earth.jpg");
	mRenderObject.specMapId = tm->LoadTexture("earth_spec.jpg");
	mRenderObject.normMapId = tm->LoadTexture("earth_normal.jpg");
	mRenderObject.bumpMapId = tm->LoadTexture("earth_bump.jpg");

	//rock
	Mesh rockMesh = MeshBuilder::CreateSphere(30, 30, 1.0f);
	mRockRenderObject.meshBuffer.Initialize(rockMesh);
	mRockRenderObject.diffuseMapId = tm->LoadTexture("rock.jpg");
	mRockRenderObject.normMapId = tm->LoadTexture("rock_normal.jpg");
	mRockRenderObject.transform.position = { 3.0f, 0.0f, 0.0f };

	//baseball
	Mesh bbMesh = MeshBuilder::CreateSphere(30, 30, 1.0f);
	mBbRenderObject.meshBuffer.Initialize(bbMesh);
	mBbRenderObject.diffuseMapId = tm->LoadTexture("baseball.jpg");
	mBbRenderObject.normMapId = tm->LoadTexture("baseball_normal.jpg");
	mBbRenderObject.transform.position = { -3.0f, 0.0f, 0.0f };

	std::filesystem::path shaderPath = L"../../Assets/Shaders/Standard.fx";
	mStandardEffect.Initialize(shaderPath);
	mStandardEffect.SetCamera(mCamera);
	mStandardEffect.SetDirectionalLight(mDirectionalLight);

	// cell
	shaderPath = L"../../Assets/Shaders/CellShader.fx";
	mStandardEffectCell.Initialize(shaderPath);
	mStandardEffectCell.SetCamera(mCamera);
	mStandardEffectCell.SetDirectionalLight(mDirectionalLight);

	// Initialize render target
	const uint32_t size = 512;
	mRenderTarget.Initialize(size, size, RenderTarget::Format::RGBA_U8);
}
void GameState::Terminate()
{
	mRenderTarget.Terminate();
	mStandardEffectCell.Terminate();
	mStandardEffect.Terminate();
	mRenderObject.Terminate();
	mRockRenderObject.Terminate();
	mBbRenderObject.Terminate();
}
void GameState::Update(float deltaTime)
{
	UpdateCamera(deltaTime);
}

void GameState::Render()
{
	SimpleDraw::AddGroundPlane(20.0f, Colors::White);
	SimpleDraw::Render(mCamera);

	if (mUseCellShading)
	{
		mStandardEffectCell.Begin();
			mStandardEffectCell.Render(mRenderObject);
			mStandardEffectCell.Render(mRockRenderObject);
			mStandardEffectCell.Render(mBbRenderObject);
		mStandardEffectCell.End();
	}
	else
	{
		mStandardEffect.Begin();
			mStandardEffect.Render(mRenderObject);
			mStandardEffect.Render(mRockRenderObject);
			mStandardEffect.Render(mBbRenderObject);
		mStandardEffect.End();
	}

	mRenderTarget.BeginRender();
		mStandardEffect.Begin();
			mStandardEffect.Render(mRenderObject);
			mStandardEffect.Render(mRockRenderObject);
			mStandardEffect.Render(mBbRenderObject);
		mStandardEffect.End();
	mRenderTarget.EndRender();
		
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

	if (ImGui::CollapsingHeader("Material", ImGuiTreeNodeFlags_DefaultOpen))
	{
		ImGui::ColorEdit4("Emmisive##Material", &mRenderObject.material.emissive.r);
		ImGui::ColorEdit4("Ambient##Material", &mRenderObject.material.ambient.r);
		ImGui::ColorEdit4("Diffuse##Material", &mRenderObject.material.diffuse.r);
		ImGui::ColorEdit4("Specular##Material", &mRenderObject.material.Specular.r);
		ImGui::DragFloat("Shininess##Material", &mRenderObject.material.shiniess, 0.1f, 0.0f, 1000.0f);
	}
	ImGui::Image(
		mRenderTarget.GetRawData(),
		{128, 128},
		{0,0},
		{1,1},
		{1,1,1,1},
		{1,1,1,1});
	ImGui::Checkbox("Use Cell Shading", &mUseCellShading);
	if (mUseCellShading)
	{
		mStandardEffectCell.DebugUI();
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