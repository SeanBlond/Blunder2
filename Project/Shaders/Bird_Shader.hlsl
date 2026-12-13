// Shadercode for Material: Bird

// Input Struct contains:
// float3 input.Position, world position of the object
// float2 input.TexCoord, texture coordinate of the object

// Available Uniforms:
float2 rotatePoint(float2 p, float angle)
{
    return mul(float2x2(cos(angle), -sin(angle), sin(angle), cos(angle)), p);
}
float lineSegment(float2 p, float2 a, float2 b, float r)
{
    float2 pa = p - a;
    float2 ba = b - a;
    float h = saturate(dot(pa, ba) / dot(ba, ba));
    float d = length(pa - ba * h) - r;
    float fw = fwidth(d);
    float mask = 1.0 - smoothstep(-fw, fw, d);
    return mask;
}
float lineSegment(float2 p, float2 a, float length, float angle, float thickness)
{
    float2 end = a + rotatePoint(float2(length, 0.0), angle);
    return lineSegment(p, a, end, thickness);
}

// Main Function
float4 mainColor(Input input) 
{
    float angle = abs(1.1 * sin(3 * _Time));
    float wing1 = lineSegment(input.TexCoord * float2(1, 0.5), float2(0.5, 0.075), 0.4, angle, 0.075);
    float wing2 = lineSegment(input.TexCoord * float2(1, 0.5), float2(0.5, 0.075), 0.4, 3.1415 - angle, 0.075);
    return float4(_Color, (float) max(wing1, wing2));
};
