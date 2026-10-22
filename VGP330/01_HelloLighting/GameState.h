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

    TurboEngine::Graphics::Camera mCamera;
	TurboEngine::Graphics::DirectionalLight mDirectionalLight;
    TurboEngine::Graphics::StandardEffect mStandardEffect;
    TurboEngine::Graphics::StandardEffect mStandardEffectCell;
	TurboEngine::Graphics::RenderTarget mRenderTarget;

    TurboEngine::Graphics::RenderObject mRenderObject;
    TurboEngine::Graphics::RenderObject mRockRenderObject;
    TurboEngine::Graphics::RenderObject mBbRenderObject;
	bool mUseCellShading = false;
};