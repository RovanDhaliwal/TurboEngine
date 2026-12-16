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
    TurboEngine::Graphics::StandardEffect mComicEffect;
    TurboEngine::Graphics::StandardEffect mCellEffect;

    TurboEngine::Graphics::RenderGroup mCharacter01;
    TurboEngine::Graphics::RenderGroup mCharacter02;
    TurboEngine::Graphics::RenderGroup mCharacter03;
	bool mUseComicShading = true;
};