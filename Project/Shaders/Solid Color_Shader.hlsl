// Shadercode for Material: Solid Color

// Input Struct contains:
// float3 input.Position, world position of the object
// float2 input.TexCoord, texture coordinate of the object

// Available Uniforms:
// float _Time:
// float3 _Color;

// Main Function
float4 mainColor(Input input) 
{
    return float4(_Color, 1.0);
};
