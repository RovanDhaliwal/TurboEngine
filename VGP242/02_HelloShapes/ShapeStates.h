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

	
	using Vertices = std::vector<TurboEngine::Graphics::VertexPC>;
	Vertices mVertices;

	TurboEngine::Graphics::MeshBuffer mMeshBuffer;
	TurboEngine::Graphics::VertexShader mVertexShader;
	TurboEngine::Graphics::PixelShader mPixelShader;
};

class QuadState : public ShapeStates
{
public:
	void Update(float deltaTime);
private:
	void CreateShape();
};