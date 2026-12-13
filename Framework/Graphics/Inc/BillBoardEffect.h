#pragma once

#include "ConstantBuffer.h"
#include "PixelShader.h"
#include "VertexShader.h"
#include "Sampler.h"
#include "BlendState.h"

namespace TurboEngine::Graphics
{
	class Camera;
	class RenderObject;

	class BillBoardEffect
	{
	public:
		void Initialize();
		void Terminate();

		void Begin();
		void End();
		void Render(const RenderObject& renderObject);
		void SetCamera(const Camera& camera);
	private:
		struct TransformData
		{
			Math::Matrix4 wvp;
		};
		using TransformBuffer = TypedConsstantBuffer<TransformData>;
		TransformBuffer mTransformBuffer;

		VertexShader mVertexShader;
		PixelShader mPixelShader;
		Sampler mSampler;
		BlendState mBlendState;

		const Camera* mCamera = nullptr;
	};
}