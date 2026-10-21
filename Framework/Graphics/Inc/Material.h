#pragma once

#include "Color.h"
namespace TurboEngine::Graphics
{
	struct Material
	{
		Color emissive = Colors::Black;
		Color ambient = Colors::White;
		Color diffuse = Colors::White;
		Color Specular = Colors::White;
		float shiniess = 10.0f;
		float padding[3] = { 0.0f };
	};
}
