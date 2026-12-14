// Shadercode for Material: Heart

// Input Struct contains:
// float3 input.Position, world position of the object
// float2 input.TexCoord, texture coordinate of the object

// Available Uniforms:
// float _Time:

float dot2(float2 v)
{ 
    return dot(v, v);
}

// Heart SDF function, credit to the amazing Inigo Quilez
float heart(in float2 p)
{
    float d = 0.0f;
    
    p.x = abs(p.x);
    if (p.y + p.x > 1.0)
        d = sqrt(dot2(p - float2(0.25, 0.75))) - sqrt(2.0) / 4.0;
    else
        d = sqrt(min(dot2(p - float2(0.00, 1.00)), dot2(p - 0.5 * max(p.x + p.y, 0.0)))) * sign(p.x - p.y);
    
    float fw = fwidth(d);
    float mask = 1.0 - smoothstep(-fw, fw, d);
    return mask;
    
    
}

// Main Function
float4 mainColor(Input input) 
{
    float2 uv = 1.25 * (input.TexCoord - float2(0.5, 0.05));
    float heartMask = heart(uv);
    
    return float4(_Color, heartMask);
};
