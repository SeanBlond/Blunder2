// Shadercode for Material: Player

// Input Struct contains:
// float3 input.Position, world position of the object
// float2 input.TexCoord, texture coordinate of the object

// Available Uniforms:

// Main Function
float2 rotatePoint(float2 p, float angle)
{
    float s, c;
    sincos(angle, s, c); 
    return mul(float2x2(c, -s, s, c), p);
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
float limbAngle(float time)
{
    return 0.5 * sin(4 * time) + (3.1415 * 1.5);
}
float headCircle(float2 p, float r)
{
    float head = length(p) - r;
    float fw = fwidth(head);
    return (1.0 - smoothstep(-fw, fw, head));
}

// Main Function
float4 mainColor(Input input)
{
    // Defining the uv of the body
    float2 uv = input.TexCoord * float2(1, 2);
    
    // Defining the time value
    float targetTime = (_Walking != 0) ? fmod(_Time, 6.283185) : 0.2;
    
    // Defining the legs
    float leg1 = lineSegment(uv, float2(0.5, 0.6), 0.5, limbAngle(targetTime), 0.075);
    float leg2 = lineSegment(uv, float2(0.5, 0.6), 0.5, limbAngle(-targetTime), 0.075);
    float legs = max(leg1, leg2);
    
    // Defining the arms
    float arm1 = lineSegment(uv, float2(0.5, 1.2), 0.6, limbAngle(targetTime + 0.1), 0.075);
    float arm2 = lineSegment(uv, float2(0.5, 1.2), 0.6, limbAngle(-targetTime - 0.1), 0.075);
    float arms = max(arm1, arm2);
    
    // Defining the head
    float headOffset = 0.025 * sin(4 * targetTime);
    float headOuter = headCircle(2 * (uv - float2(0.5, 1.55 - headOffset)), 0.8);
    float headInner = headCircle(2 * (uv - float2(0.5, 1.55 - headOffset)), 0.5);
    float head = headOuter - headInner;
    
    // Defining the overall body
    float bodyLine = lineSegment(uv, float2(0.5, 0.6), float2(0.5, 1.2), 0.075);
    float body = min(legs + arms + bodyLine + head, 1.0);
    
    return float4(_Color, body);
};
