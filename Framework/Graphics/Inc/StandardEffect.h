#pragma once

#include "ConstantBuffer.h"
#include "PixelShader.h"
#include "VertexShader.h"
#include "DirectionalLight.h"
#include "Material.h"
#include "Sampler.h"

namespace TurboEngine::Graphics
{
	class Camera;
	class RenderObject;
	class RenderGroup;
	class Texture;


	class StandardEffect final
	{
	public:
		void Initialize(const std::filesystem::path& shaderPath);
		void Terminate();

		void Begin();
		void End();

		void Render(const RenderObject& renderObject);
		void Render(const RenderGroup& renderGroup);


		void DebugUI();

		void SetCamera(const Camera& camera);
		void SetDirectionalLight(const DirectionalLight& directionalLight);
		void SetShadowMap(const Texture& shadowMap);
		void SetLightCamera(const Camera& lighCamera);

	private:
		struct TransformData
		{
			Math::Matrix4 wvp; 
			Math::Matrix4 world;
			Math::Matrix4 lwvp; 
			Math::Vector3 viewPosition;
			float padding = 0.0f;
		};

		struct SettingsData
		{
			int useDiffuseMap = 1;
			int useSpecMap = 1;
			int useNormMap = 1;
			int useBumpMap = 1;
			int useShadowMap = 1;
			float bumpWeight = 0.1f;
			float depthBias = 0.00003f;
			float padding = { 0.0f };
		};

		using TransformBuffer = TypedConsstantBuffer<TransformData>;
		TransformBuffer mTransformBuffer;

		using LightBuffer = TypedConsstantBuffer<DirectionalLight>;
		LightBuffer mLightBuffer;

		using MaterialBuffer = TypedConsstantBuffer<Material>;
		MaterialBuffer mMaterialBuffer;

		using SettingsBuffer = TypedConsstantBuffer<SettingsData>;
		SettingsBuffer mSettingsBuffer;

		VertexShader mVertexShader;
		PixelShader mPixelShader;
		Sampler mSampler;

		const Camera* mCamera = nullptr;
		const DirectionalLight* mDirectionalLight = nullptr;
		const Texture* mShadowMap = nullptr;
		const Camera* mLightCamera = nullptr;
		SettingsData mSettingsData;
	};
}