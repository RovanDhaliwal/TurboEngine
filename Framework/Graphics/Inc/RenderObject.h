#pragma once

#include "MeshBuffer.h"
#include "Transform.h"
#include "Material.h"
#include "TextureManager.h"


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
}