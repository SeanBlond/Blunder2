// Shadercode for Material: Dropping

// Input Struct contains:
// float3 input.Position, world position of the object
// float2 input.TexCoord, texture coordinate of the object

// Available Uniforms:

// Main Function
float4 mainColor(Input input) 
{
    bool circle = length(input.TexCoord - float2(0.5, 0.5)) <= 0.5;
    return float4(_Color, (float)circle);
};
