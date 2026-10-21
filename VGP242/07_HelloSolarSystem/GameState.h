#pragma once
#include <TurboEngine/Inc/TurboEngine.h>

class GameState : public TurboEngine::AppState
{
public:
    void Initialize() override;
    void Terminate() override;
    void Update(float deltaTime) override;
    void Render() override;
    void DebugUI() override;

private:
    void UpdateCamera(float deltaTime);

    // Rendering
    TurboEngine::Graphics::Camera         mCamera;
    TurboEngine::Graphics::VertexShader   mVertexShader;
    TurboEngine::Graphics::PixelShader    mPixelShader;
    TurboEngine::Graphics::ConstantBuffer mConstantBuffer;
    TurboEngine::Graphics::Sampler        mSampler;

    // Skysphere
    TurboEngine::Graphics::MeshBuffer     mSpaceMeshBuffer;
    TurboEngine::Graphics::TextureId      mSpaceTextureId;

    // Sun
    TurboEngine::Graphics::MeshBuffer     mSunMeshBuffer;
    TurboEngine::Graphics::TextureId      mSunTextureId;

#pragma region Mercury
    // Mercury
    TurboEngine::Graphics::TextureId      mMercuryTextureId;
    TurboEngine::Graphics::MeshBuffer     mMercuryMeshBuffer;
    float mMercuryRotation = 0.0f;
    float mMercuryOrbitRotation = 0.0f;
    float mMercuryOrbitDistance = 0.0f;
    float mMercuryOrbitRotationSpeed = 0.40f;
    float mMercuryRotationSpeed = 0.05f;
    
#pragma endregion

#pragma region Venus 
    // Venus
    TurboEngine::Graphics::TextureId      mVenusTextureId;
    TurboEngine::Graphics::MeshBuffer     mVenusMeshBuffer;
    float mVenusRotation = 0.0f;
    float mVenusOrbitRotation = 0.0f;
    float mVenusOrbitDistance = 0.0f;
    float mVenusRotationSpeed = 0.04f;
    float mVenusOrbitRotationSpeed = 0.25f;
#pragma endregion

#pragma region Earth
    // Earth
    TurboEngine::Graphics::TextureId      mEarthTextureId;
    TurboEngine::Graphics::MeshBuffer     mEarthMeshBuffer;
    float mEarthRotation = 0.0f;
    float mEarthOrbitRotation = 0.0f;
    float mEarthOrbitDistance = 0.0f;
    float mEarthRotationSpeed = 0.20f;
    float mEarthOrbitRotationSpeed = 0.18f;
#pragma endregion

#pragma region Mars
    // Mars
    TurboEngine::Graphics::TextureId      mMarsTextureId;
    TurboEngine::Graphics::MeshBuffer     mMarsMeshBuffer;
    float mMarsRotation = 0.0f;
    float mMarsOrbitRotation = 0.0f;
    float mMarsOrbitDistance = 0.0f;
    float mMarsRotationSpeed = 0.18f;
    float mMarsOrbitRotationSpeed = 0.12f;
#pragma endregion

#pragma region Jupiter
    // Jupiter
    TurboEngine::Graphics::TextureId      mJupiterTextureId;
    TurboEngine::Graphics::MeshBuffer     mJupiterMeshBuffer;
    float mJupiterRotation = 0.0f;
    float mJupiterOrbitRotation = 0.0f;
    float mJupiterOrbitDistance = 0.0f;
    float mJupiterRotationSpeed = 0.45f;
    float mJupiterOrbitRotationSpeed = 0.07f;
#pragma endregion

#pragma region Saturn
    // Saturn
    TurboEngine::Graphics::TextureId      mSaturnTextureId;
    TurboEngine::Graphics::MeshBuffer     mSaturnMeshBuffer;
    float mSaturnRotation = 0.0f;
    float mSaturnOrbitRotation = 0.0f;
    float mSaturnOrbitDistance = 0.0f;
    float mSaturnRotationSpeed = 0.42f;
    float mSaturnOrbitRotationSpeed = 0.05f;
#pragma endregion

#pragma region Uranus
    // Uranus
    TurboEngine::Graphics::TextureId      mUranusTextureId;
    TurboEngine::Graphics::MeshBuffer     mUranusMeshBuffer;
    float mUranusRotation = 0.0f;
    float mUranusOrbitRotation = 0.0f;
    float mUranusOrbitDistance = 0.0f;
    float mUranusRotationSpeed = 0.35f;
    float mUranusOrbitRotationSpeed = 0.03f;
#pragma endregion

#pragma region Neptune
    // Neptune
    TurboEngine::Graphics::TextureId      mNeptuneTextureId;
    TurboEngine::Graphics::MeshBuffer     mNeptuneMeshBuffer;
    float mNeptuneRotation = 0.0f;
    float mNeptuneOrbitRotation = 0.0f;
    float mNeptuneOrbitDistance = 0.0f;
    float mNeptuneRotationSpeed = 0.33f;
    float mNeptuneOrbitRotationSpeed = 0.02f;
#pragma endregion

#pragma region Pluto
    // Pluto
    TurboEngine::Graphics::TextureId      mPlutoTextureId;
    TurboEngine::Graphics::MeshBuffer     mPlutoMeshBuffer;
    float mPlutoRotation = 0.0f;
    float mPlutoOrbitRotation = 0.0f;
    float mPlutoOrbitDistance = 0.0f;
    float mPlutoRotationSpeed = 0.08f;
    float mPlutoOrbitRotationSpeed = 0.01f;
#pragma endregion
};