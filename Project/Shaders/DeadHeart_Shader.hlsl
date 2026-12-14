// Shadercode for Material: DeadHeart

// Input Struct contains:
// float3 input.Position, world position of the object
// float2 input.TexCoord, texture coordinate of the object

// Available Uniforms:
// float _Time:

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
float heartSDF(in float2 p)
{
    p.x = abs(p.x);
    if (p.y + p.x > 1.0)
        return sqrt(dot2(p - float2(0.25, 0.75))) - sqrt(2.0) / 4.0;
    
    return sqrt(min(dot2(p - float2(0.00, 1.00)), dot2(p - 0.5 * max(p.x + p.y, 0.0)))) * sign(p.x - p.y);
}
float heart(in float2 p)
{
    float d = heartSDF(p);
    float fw = fwidth(d);
    float mask = 1.0 - smoothstep(-fw, fw, d);
    return mask;
}

// Main Function
float4 mainColor(Input input)
{
    float2 uv = 1.25 * (input.TexCoord - float2(0.5, 0.05));
    float heartSD = heartSDF(uv);
    float heartMask = 1 - heart(heartSD);
    
    float droppingSD = smoothstep(0.65, 0.75, input.TexCoord.y) - smoothstep(0.1, -0.2, heartSD);
    float droppingMask = (droppingSD > 0.2) && (heartSD < 0.05);
    
    float3 col = lerp(_HeartColor, _DroppingColor, droppingMask);
    
    return float4(col, max(heartMask, droppingMask));
    //return float4(_HeartColor, heartMask);
};