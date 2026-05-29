#pragma once

#include <TurboEngine/Inc/TurboEngine.h>

class ShapeStates : public TurboEngine::AppState
{
public:
	void Initialize() override;
	void Terminate() override;
	void Update(float deltaTime) override;
	void Render() override;
protected:
	virtual void CreateShape();

	
	TurboEngine::Graphics::TextureId mTextureId;
	TurboEngine::Graphics::MeshPX mMesh;

	TurboEngine::Graphics::MeshBuffer mMeshBuffer;
	TurboEngine::Graphics::VertexShader mVertexShader;
	TurboEngine::Graphics::PixelShader mPixelShader;
	TurboEngine::Graphics::Sampler mSampler;

	TurboEngine::Graphics::Camera mCamera;
	TurboEngine::Graphics::ConstantBuffer mConstantBuffer;
};

