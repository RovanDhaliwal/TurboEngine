#include "GameState.h"

using namespace TurboEngine;
using namespace TurboEngine::Graphics;
using namespace TurboEngine::Input;

void GameState::Initialize()
{
	mCamera.SetPosition({ 0.0f, 1.0f, -20.0f });
	mCamera.SetLookAt({ 0.0f, 0.0f, 0.0f });

	// Skysphere
	Graphics::MeshPX space = MeshBuilder::CreateSkySpherePX(30, 30, 500.0f);
	mSpaceMeshBuffer.Initialize(space);

	// Sun
	Graphics::MeshPX sun = MeshBuilder::CreateSpherePX(30, 30, 1.0f);
	mSunMeshBuffer.Initialize(sun);

	// Mercury
	Graphics::MeshPX mercury = MeshBuilder::CreateSpherePX(30, 30, 0.15f);
	mMercuryMeshBuffer.Initialize(mercury);

	// Venus
	Graphics::MeshPX venus = MeshBuilder::CreateSpherePX(30, 30, 0.35f);
	mVenusMeshBuffer.Initialize(venus);

	// Earth
	Graphics::MeshPX earth = MeshBuilder::CreateSpherePX(30, 30, 0.40f);
	mEarthMeshBuffer.Initialize(earth);

	// Mars
	Graphics::MeshPX mars = MeshBuilder::CreateSpherePX(30, 30, 0.25f);
	mMarsMeshBuffer.Initialize(mars);

	// Jupiter
	Graphics::MeshPX jupiter = MeshBuilder::CreateSpherePX(30, 30, 0.80f);
	mJupiterMeshBuffer.Initialize(jupiter);

	// Saturn
	Graphics::MeshPX saturn = MeshBuilder::CreateSpherePX(30, 30, 0.70f);
	mSaturnMeshBuffer.Initialize(saturn);

	// Uranus
	Graphics::MeshPX uranus = MeshBuilder::CreateSpherePX(30, 30, 0.55f);
	mUranusMeshBuffer.Initialize(uranus);

	// Neptune
	Graphics::MeshPX neptune = MeshBuilder::CreateSpherePX(30, 30, 0.50f);
	mNeptuneMeshBuffer.Initialize(neptune);

	// Pluto
	Graphics::MeshPX pluto = MeshBuilder::CreateSpherePX(30, 30, 0.12f);
	mPlutoMeshBuffer.Initialize(pluto);


	std::filesystem::path shaderPath = "C:/Users/Rovan/Documents/VGP242/TurboEngine/Assets/Shaders/DoTexture.fx";
	mVertexShader.Initialize<VertexPX>(shaderPath);
	mPixelShader.Initialize(shaderPath);
	mConstantBuffer.Initialize(sizeof(Math::Matrix4));

	mSampler.Initialize(Sampler::Filter::Linear, Sampler::AddressMode::Wrap);

	// Textures
	mSpaceTextureId = TextureManager::Get()->LoadTexture("skysphere/space.jpg");
	mSunTextureId = TextureManager::Get()->LoadTexture("planets/sun.jpg");
	mMercuryTextureId = TextureManager::Get()->LoadTexture("planets/mercury.jpg");
	mVenusTextureId = TextureManager::Get()->LoadTexture("planets/venus.jpg");
	mEarthTextureId = TextureManager::Get()->LoadTexture("earth.jpg");
	mMarsTextureId = TextureManager::Get()->LoadTexture("planets/mars.jpg");
	mJupiterTextureId = TextureManager::Get()->LoadTexture("planets/jupiter.jpg");
	mSaturnTextureId = TextureManager::Get()->LoadTexture("planets/saturn.jpg");
	mUranusTextureId = TextureManager::Get()->LoadTexture("planets/uranus.jpg");
	mNeptuneTextureId = TextureManager::Get()->LoadTexture("planets/neptune.jpg");
	mPlutoTextureId = TextureManager::Get()->LoadTexture("planets/pluto.jpg");

	// Orbit distances
	mMercuryOrbitDistance = 2.0f;
	mVenusOrbitDistance = 3.0f;
	mEarthOrbitDistance = 4.0f;
	mMarsOrbitDistance = 5.2f;
	mJupiterOrbitDistance = 7.0f;
	mSaturnOrbitDistance = 9.0f;
	mUranusOrbitDistance = 11.0f;
	mNeptuneOrbitDistance = 13.0f;
	mPlutoOrbitDistance = 15.0f;
}
void GameState::Terminate()
{
	TextureManager::Get()->ReleaseTexture(mPlutoTextureId);
	TextureManager::Get()->ReleaseTexture(mNeptuneTextureId);
	TextureManager::Get()->ReleaseTexture(mUranusTextureId);
	TextureManager::Get()->ReleaseTexture(mSaturnTextureId);
	TextureManager::Get()->ReleaseTexture(mJupiterTextureId);
	TextureManager::Get()->ReleaseTexture(mMarsTextureId);
	TextureManager::Get()->ReleaseTexture(mEarthTextureId);
	TextureManager::Get()->ReleaseTexture(mVenusTextureId);
	TextureManager::Get()->ReleaseTexture(mMercuryTextureId);
	TextureManager::Get()->ReleaseTexture(mSunTextureId);
	TextureManager::Get()->ReleaseTexture(mSpaceTextureId);

	mSampler.Terminate();
	mConstantBuffer.Terminate();
	mPixelShader.Terminate();
	mVertexShader.Terminate();

	mPlutoMeshBuffer.Terminate();
	mNeptuneMeshBuffer.Terminate();
	mUranusMeshBuffer.Terminate();
	mSaturnMeshBuffer.Terminate();
	mJupiterMeshBuffer.Terminate();
	mMarsMeshBuffer.Terminate();
	mEarthMeshBuffer.Terminate();
	mVenusMeshBuffer.Terminate();
	mMercuryMeshBuffer.Terminate();
	mSunMeshBuffer.Terminate();
	mSpaceMeshBuffer.Terminate();
}
void GameState::Update(float deltaTime)
{
	UpdateCamera(deltaTime);

	// Mercury Rotation and Orbit
	mMercuryRotation += mMercuryRotationSpeed * deltaTime;
	mMercuryOrbitRotation += mMercuryOrbitRotationSpeed * deltaTime;

	// Venus Rotation and Orbit
	mVenusRotation += mVenusRotationSpeed * deltaTime;
	mVenusOrbitRotation += mVenusOrbitRotationSpeed * deltaTime;

	// Earth Rotation and Orbit
	mEarthRotation += mEarthRotationSpeed * deltaTime;
	mEarthOrbitRotation += mEarthOrbitRotationSpeed * deltaTime;

	// Mars Rotation and Orbit
	mMarsRotation += mMarsRotationSpeed * deltaTime;
	mMarsOrbitRotation += mMarsOrbitRotationSpeed * deltaTime;

	// Jupiter Rotation and Orbit
	mJupiterRotation += mJupiterRotationSpeed * deltaTime;
	mJupiterOrbitRotation += mJupiterOrbitRotationSpeed * deltaTime;

	// Saturn Rotation and Orbit
	mSaturnRotation += mSaturnRotationSpeed * deltaTime;
	mSaturnOrbitRotation += mSaturnOrbitRotationSpeed * deltaTime;

	// Uranus Rotation and Orbit
	mUranusRotation += mUranusRotationSpeed * deltaTime;
	mUranusOrbitRotation += mUranusOrbitRotationSpeed * deltaTime;

	// Neptune Rotation and Orbit
	mNeptuneRotation += mNeptuneRotationSpeed * deltaTime;
	mNeptuneOrbitRotation += mNeptuneOrbitRotationSpeed * deltaTime;

	// Pluto Rotation and Orbit
	mPlutoRotation += mPlutoRotationSpeed * deltaTime;
	mPlutoOrbitRotation += mPlutoOrbitRotationSpeed * deltaTime;
}

void GameState::Render()
{
	mVertexShader.Bind();
	mPixelShader.Bind();

	mConstantBuffer.BindVS(0);
	mSampler.BindPS(0);


	// render sun ===============================================================================
	Math::Matrix4 matWorld = Math::Matrix4::Identity;
	Math::Matrix4 matView = mCamera.GetViewMatrix();
	Math::Matrix4 matProj = mCamera.GetProjectionMatrix();
	Math::Matrix4 wvp = matWorld * matView * matProj;
	wvp = Math::Transpose(wvp);
	mConstantBuffer.Update(&wvp);


	TextureManager::Get()->BindPS(mSunTextureId, 0);
	mSunMeshBuffer.Render();
	// ===========================================================================================

	// render space ==================================================================================
	Math::Matrix4 matSpace = Math::Matrix4::Translation(mCamera.GetPosition().x, mCamera.GetPosition().y, mCamera.GetPosition().z);
	wvp = Math::Transpose(matSpace * matView * matProj);
	mConstantBuffer.Update(&wvp);
	TextureManager::Get()->BindPS(mSpaceTextureId, 0);
	mSpaceMeshBuffer.Render();
	// ============================================================================================
#pragma region Mercury
	Math::Matrix4 mercuryMatRotation = Math::Matrix4::RotationY(mMercuryRotation);
	Math::Matrix4 mercuryMatTranslation = Math::Matrix4::Translation(mMercuryOrbitDistance, 0.0f, 0.0f);
	Math::Matrix4 mercuryMatOrbitRotation = Math::Matrix4::RotationY(mMercuryOrbitRotation);
	Math::Matrix4 mercuryMatWorld = mercuryMatRotation * mercuryMatTranslation * mercuryMatOrbitRotation;
	wvp = mercuryMatWorld * matView * matProj;
	wvp = Math::Transpose(wvp);
	mConstantBuffer.Update(&wvp);
	TextureManager::Get()->BindPS(mMercuryTextureId, 0);
	mMercuryMeshBuffer.Render();
	SimpleDraw::AddGroundCircle(20, mMercuryOrbitDistance, Math::Vector3::Zero, Colors::White);
#pragma endregion

#pragma region Venus
	Math::Matrix4 venusMatRotation = Math::Matrix4::RotationY(mVenusRotation);
	Math::Matrix4 venusMatTranslation = Math::Matrix4::Translation(mVenusOrbitDistance, 0.0f, 0.0f);
	Math::Matrix4 venusMatOrbitRotation = Math::Matrix4::RotationY(mVenusOrbitRotation);
	Math::Matrix4 venusMatWorld = venusMatOrbitRotation * venusMatTranslation * venusMatRotation;
	wvp = Math::Transpose(venusMatWorld * matView * matProj);
	mConstantBuffer.Update(&wvp);
	TextureManager::Get()->BindPS(mVenusTextureId, 0);
	mVenusMeshBuffer.Render();
	SimpleDraw::AddGroundCircle(20, mVenusOrbitDistance, Math::Vector3::Zero, Colors::White);
#pragma endregion

#pragma region Earth
	Math::Matrix4 earthMatRotation = Math::Matrix4::RotationY(mEarthRotation);
	Math::Matrix4 earthMatTranslation = Math::Matrix4::Translation(mEarthOrbitDistance, 0.0f, 0.0f);
	Math::Matrix4 earthMatOrbitRotation = Math::Matrix4::RotationY(mEarthOrbitRotation);
	Math::Matrix4 earthMatWorld = earthMatOrbitRotation * earthMatTranslation * earthMatRotation;
	wvp = Math::Transpose(earthMatWorld * matView * matProj);
	mConstantBuffer.Update(&wvp);
	TextureManager::Get()->BindPS(mEarthTextureId, 0);
	mEarthMeshBuffer.Render();
	SimpleDraw::AddGroundCircle(20, mEarthOrbitDistance, Math::Vector3::Zero, Colors::White);
#pragma endregion

#pragma region Mars
	Math::Matrix4 marsMatRotation = Math::Matrix4::RotationY(mMarsRotation);
	Math::Matrix4 marsMatTranslation = Math::Matrix4::Translation(mMarsOrbitDistance, 0.0f, 0.0f);
	Math::Matrix4 marsMatOrbitRotation = Math::Matrix4::RotationY(mMarsOrbitRotation);
	Math::Matrix4 marsMatWorld = marsMatOrbitRotation * marsMatTranslation * marsMatRotation;
	wvp = Math::Transpose(marsMatWorld * matView * matProj);
	mConstantBuffer.Update(&wvp);
	TextureManager::Get()->BindPS(mMarsTextureId, 0);
	mMarsMeshBuffer.Render();
	SimpleDraw::AddGroundCircle(20, mMarsOrbitDistance, Math::Vector3::Zero, Colors::White);
#pragma endregion

#pragma region Jupiter
	Math::Matrix4 jupiterMatRotation = Math::Matrix4::RotationY(mJupiterRotation);
	Math::Matrix4 jupiterMatTranslation = Math::Matrix4::Translation(mJupiterOrbitDistance, 0.0f, 0.0f);
	Math::Matrix4 jupiterMatOrbitRotation = Math::Matrix4::RotationY(mJupiterOrbitRotation);
	Math::Matrix4 jupiterMatWorld = jupiterMatOrbitRotation * jupiterMatTranslation * jupiterMatRotation;
	wvp = Math::Transpose(jupiterMatWorld * matView * matProj);
	mConstantBuffer.Update(&wvp);
	TextureManager::Get()->BindPS(mJupiterTextureId, 0);
	mJupiterMeshBuffer.Render();
	SimpleDraw::AddGroundCircle(20, mJupiterOrbitDistance, Math::Vector3::Zero, Colors::White);
#pragma endregion

#pragma region Saturn
	Math::Matrix4 saturnMatRotation = Math::Matrix4::RotationY(mSaturnRotation);
	Math::Matrix4 saturnMatTranslation = Math::Matrix4::Translation(mSaturnOrbitDistance, 0.0f, 0.0f);
	Math::Matrix4 saturnMatOrbitRotation = Math::Matrix4::RotationY(mSaturnOrbitRotation);
	Math::Matrix4 saturnMatWorld = saturnMatOrbitRotation * saturnMatTranslation * saturnMatRotation;
	wvp = Math::Transpose(saturnMatWorld * matView * matProj);
	mConstantBuffer.Update(&wvp);
	TextureManager::Get()->BindPS(mSaturnTextureId, 0);
	mSaturnMeshBuffer.Render();
	SimpleDraw::AddGroundCircle(20, mSaturnOrbitDistance, Math::Vector3::Zero, Colors::White);
#pragma endregion

#pragma region Uranus
	Math::Matrix4 uranusMatRotation = Math::Matrix4::RotationY(mUranusRotation);
	Math::Matrix4 uranusMatTranslation = Math::Matrix4::Translation(mUranusOrbitDistance, 0.0f, 0.0f);
	Math::Matrix4 uranusMatOrbitRotation = Math::Matrix4::RotationY(mUranusOrbitRotation);
	Math::Matrix4 uranusMatWorld = uranusMatOrbitRotation * uranusMatTranslation * uranusMatRotation;
	wvp = Math::Transpose(uranusMatWorld * matView * matProj);
	mConstantBuffer.Update(&wvp);
	TextureManager::Get()->BindPS(mUranusTextureId, 0);
	mUranusMeshBuffer.Render();
	SimpleDraw::AddGroundCircle(20, mUranusOrbitDistance, Math::Vector3::Zero, Colors::White);
#pragma endregion

#pragma region Neptune
	Math::Matrix4 neptuneMatRotation = Math::Matrix4::RotationY(mNeptuneRotation);
	Math::Matrix4 neptuneMatTranslation = Math::Matrix4::Translation(mNeptuneOrbitDistance, 0.0f, 0.0f);
	Math::Matrix4 neptuneMatOrbitRotation = Math::Matrix4::RotationY(mNeptuneOrbitRotation);
	Math::Matrix4 neptuneMatWorld = neptuneMatOrbitRotation * neptuneMatTranslation * neptuneMatRotation;
	wvp = Math::Transpose(neptuneMatWorld * matView * matProj);
	mConstantBuffer.Update(&wvp);
	TextureManager::Get()->BindPS(mNeptuneTextureId, 0);
	mNeptuneMeshBuffer.Render();
	SimpleDraw::AddGroundCircle(20, mNeptuneOrbitDistance, Math::Vector3::Zero, Colors::White);
#pragma endregion

#pragma region Pluto
	Math::Matrix4 plutoMatRotation = Math::Matrix4::RotationY(mPlutoRotation);
	Math::Matrix4 plutoMatTranslation = Math::Matrix4::Translation(mPlutoOrbitDistance, 0.0f, 0.0f);
	Math::Matrix4 plutoMatOrbitRotation = Math::Matrix4::RotationY(mPlutoOrbitRotation);
	Math::Matrix4 plutoMatWorld = plutoMatOrbitRotation * plutoMatTranslation * plutoMatRotation;
	wvp = Math::Transpose(plutoMatWorld * matView * matProj);
	mConstantBuffer.Update(&wvp);
	TextureManager::Get()->BindPS(mPlutoTextureId, 0);
	mPlutoMeshBuffer.Render();
	SimpleDraw::AddGroundCircle(20, mPlutoOrbitDistance, Math::Vector3::Zero, Colors::White);
#pragma endregion

	SimpleDraw::Render(mCamera);
}
void GameState::DebugUI()
{
	float* rotationSpeeds[] = {
	&mMercuryRotationSpeed,
	&mVenusRotationSpeed,
	&mEarthRotationSpeed,
	&mMarsRotationSpeed,
	&mJupiterRotationSpeed,
	&mSaturnRotationSpeed,
	&mUranusRotationSpeed,
	&mNeptuneRotationSpeed,
	&mPlutoRotationSpeed
	};

	float* orbitSpeeds[] = {
	&mMercuryOrbitRotationSpeed,
	&mVenusOrbitRotationSpeed,
	&mEarthOrbitRotationSpeed,
	&mMarsOrbitRotationSpeed,
	&mJupiterOrbitRotationSpeed,
	&mSaturnOrbitRotationSpeed,
	&mUranusOrbitRotationSpeed,
	&mNeptuneOrbitRotationSpeed,
	&mPlutoOrbitRotationSpeed
	};

	const char* names[] = {
		"Mercury", "Venus", "Earth", "Mars",
		"Jupiter", "Saturn", "Uranus", "Neptune", "Pluto"
	};

	ImGui::Begin("Debug", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
	// Content Goes Between Begin and End
	
	for (int i = 0; i < 9; i++)
	{
		if (ImGui::CollapsingHeader(names[i]))
		{
			ImGui::SliderFloat("Rotation Speed", rotationSpeeds[i], 0.0f, 5.0f);
			ImGui::SliderFloat("Orbit Rotation Speed", orbitSpeeds[i], 0.0f, 5.0f);
		}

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