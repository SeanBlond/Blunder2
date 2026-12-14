#ifndef MATERIAL_WRAPPER
#pragma once

#include <SDL3/SDL.h>
#include <Objects/Objects.h>

class MaterialWrapper
{
public:
    MaterialWrapper(Material* material) : mpMaterial(material) {}
    ~MaterialWrapper();

    // Getters
    Material* getMaterial() { return mpMaterial; }

    // Graphics Pipeline functions
    bool generateGraphicsPipeline();
    bool bind(SDL_GPUCommandBuffer* commandBuffer, SDL_GPURenderPass* renderPass, const float& time);
    bool hasValidPipeline() { return (mpPipeline != nullptr); }
    static std::string getBaseVertexCode() { return VERTEX_SHADER_CODE; }

private:
    Material* mpMaterial = nullptr;
    SDL_GPUGraphicsPipeline* mpPipeline = nullptr;

    // Private function for creating the fragment shader
    SDL_GPUShader* createFragmentShader();

    // Private function for getting the alignment offset of uniforms
    uint32_t alignTo(const uint32_t& offset, const uint32_t& alignment);

    // Static string of the vertex shader
    inline static const char* VERTEX_SHADER_CODE =
        R"(
cbuffer MatrixBuffer : register(b0, space1)
{
    float4x4 windowProjection;
    float4x4 worldTransformation;
};
struct Input
{
    float3 Position : POSITION0;
    float2 TexCoord : TEXCOORD0;
};
struct Output
{
    float4 ScreenPosition : SV_Position;
    float3 Position: POSITION0;
    float2 TexCoord : TEXCOORD0;
};
Output main(Input input)
{
    Output output;
    output.ScreenPosition = mul(float4(input.Position, 1), windowProjection);
    output.Position = mul(float4(input.Position, 1), worldTransformation).xyz;
    output.TexCoord = input.TexCoord;
    return output;
}
)";
};

#endif // !MATERIAL_WRAPPER
