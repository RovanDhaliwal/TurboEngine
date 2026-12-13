#include "Precompiled.h"
#include "BillBoardEffect.h"

#include "Camera.h"
#include "RenderObject.h"
#include "TextureManager.h"
#include "VertexTypes.h"

using namespace TurboEngine;
using namespace TurboEngine::Graphics;

void BillBoardEffect::Initialize()
{
    std::filesystem::path shaderPath = L"../../Assets/Shaders/DoTexture.fx";
    mVertexShader.Initialize<VertexPX>(shaderPath);
    mPixelShader.Initialize(shaderPath);
    mTransformBuffer.Initialize();
    mSampler.Initialize(Sampler::Filter::Linear, Sampler::AddressMode::Wrap);
    mBlendState.Initialize(BlendState::Mode::AlphaBlend);
}
void BillBoardEffect::Terminate()
{
    mBlendState.Terminate();
    mSampler.Terminate();
    mTransformBuffer.Terminate();
    mPixelShader.Terminate();
    mVertexShader.Terminate();
}
void BillBoardEffect::Begin()
{
    mVertexShader.Bind();
    mPixelShader.Bind();
    mTransformBuffer.BindVS(0);
    mSampler.BindPS(0);
    mBlendState.Set();
}
void BillBoardEffect::End()
{
    Texture::UnbindPS(0);
    BlendState::ClearState();
}
void BillBoardEffect::Render(const RenderObject& renderObject)
{
    Math::Matrix4 matView = mCamera->GetViewMatrix();
    Math::Matrix4 matWV = Math::Matrix4::Translation(Math::TransformCoord(renderObject.transform.position, matView));
    Math::Matrix4 matproj = mCamera->GetProjectionMatrix();

    TransformData data;
    data.wvp = Math::Transpose(matWV * matproj);
    mTransformBuffer.Update(data);
    TextureManager::Get()->BindPS(renderObject.diffuseMapId, 0);
    renderObject.meshBuffer.Render();
}
void BillBoardEffect::SetCamera(const Camera& camera)
{
    mCamera = &camera;
}