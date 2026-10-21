#include "Precompiled.h"
#include "RenderObject.h"

using namespace TurboEngine;
using namespace TurboEngine::Graphics;

void RenderObject::Terminate()
{
	meshBuffer.Terminate();

	TextureManager* tm = TextureManager::Get();
	tm->ReleaseTexture(diffuseMapId);
	tm->ReleaseTexture(specMapId);
	tm->ReleaseTexture(normMapId);
	tm->ReleaseTexture(bumpMapId);

}
