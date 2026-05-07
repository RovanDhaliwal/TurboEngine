#include "Precompiled.h"
#include "PixelShader.h"
#include "GraphicsSystem.h"
void PixelShader::Initialize(const std::filesystem::path& shaderPath);
void PixelShader::Terminate();
void PixelShader::Bind();