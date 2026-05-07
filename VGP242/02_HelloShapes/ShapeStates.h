#pragma once

#include <TurboEngine/Inc/TurboEngine.h>

class ShapeStates : public TurboEngine::AppState
{
public:
	void Initialize() override;
	void Terminate() override;
	void Update(float deltaTime) override;
	void Render() override;
private:
	virtual void CreateShape();

	struct Vertex
	{
		TurboEngine::Math::Vector3 position;
		TurboEngine::Graphics::Color color;
	};
	using Vertices = std::vector<TurboEngine::Graphics::VertexPC>;
	Vertices mVertices;

	TurboEngine::Graphics::MeshBuffer mMeshBuffer;
	TurboEngine::Graphics::VertexShader mVertexShader;
	TurboEngine::Graphics::PixelShader mPizelShader;
};

class QuadState : public ShapeStates
{
public:
	void Update(float deltaTime);
private:
	void CreateShape();
};