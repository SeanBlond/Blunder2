// Shadercode for Material: Bird

// Input Struct contains:
// float3 input.Position, world position of the object
// float2 input.TexCoord, texture coordinate of the object

// Available Uniforms:

// Main Function
float4 mainColor(Input input) 
{
    float lineBase = abs(input.TexCoord.x - 0.5) - (1.0 / (1.5 * sin(_Time * 4.0) + 1.7)) * input.TexCoord.y + 0.55;
    bool birdLine = lineBase > 0.4 && lineBase < 0.6;
    return float4(_Color + (float3)birdLine, (float) birdLine);
};
