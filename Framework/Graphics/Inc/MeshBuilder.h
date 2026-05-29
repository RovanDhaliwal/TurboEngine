#pragma once

#include "MeshTypes.h"

namespace TurboEngine::Graphics
{
	class MeshBuilder
	{
	public:
		static MeshPC CreateVertexCubePC(float size, const Color& color);
		static MeshPC CreateCubePC(float size);
		static MeshPX CreateCubePX(float size);

		// rectangle
		static MeshPC CreateRectanglePC(float width, float height, float depth);

		// pyramid
		static MeshPC CreatePyramidPC(float size);

		// plane
		static MeshPC CreatePlanePC(float numRows, int numColumns, float spacing, bool horizontal = true);

		// cylinder
		static MeshPC CreateCylinderPC(int slices, int rings);

		// sphere
		static MeshPC CreateSpherePC(int slices, int rings, float radius);
	};
}