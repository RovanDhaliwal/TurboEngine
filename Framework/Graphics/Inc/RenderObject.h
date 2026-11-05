#pragma once

#include "MeshBuffer.h"
#include "Transform.h"
#include "Material.h"
#include "TextureManager.h"
#include "ModelManager.h"


namespace TurboEngine::Graphics
{
	class RenderObject
	{
	public: 
		void Terminate();

		MeshBuffer meshBuffer;  // shape, vertices, indicies
		Transform transform;    // position, rotation, scale
		Material material;      // color, texture, shader
		TextureId diffuseMapId; // diffuse texture of the object
		TextureId specMapId;    // specular texture of the object
		TextureId normMapId;    // normal texture of the object
		TextureId bumpMapId;    // bump texture adds geometry offsets to objects
	};

	class RenderGroup
	{
	public:
		void Initialize(const std::filesystem::path& modelFilePath);
		void Initialize(const Model& model);
		void Terminate();

		ModelId modelId;
		Transform transform;
		std::vector<RenderObject> renderObjects;

	};
}