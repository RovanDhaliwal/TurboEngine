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
		static MeshPX CreatePlanePX(float numRows, int numColumns, float spacing, bool horizontal = true);
		static Mesh CreatePlane(float numRows, int numColumns, float spacing, bool horizontal = true);

		// cylinder
		static MeshPC CreateCylinderPC(int slices, int rings);

		// sphere
		static MeshPC CreateSpherePC(int slices, int rings, float radius);
		static MeshPX CreateSpherePX(int slices, int rings, float radius);
		static Mesh CreateSphere(int slices, int rings, float radius);

		// sky sphere
		static MeshPX CreateSkySpherePX(int slices, int rings, float radius);

		// screen quad
		static MeshPX CreateScreenQuadPX();

		static MeshPX CreateSpriteQuad(float width, float height);
	};
}