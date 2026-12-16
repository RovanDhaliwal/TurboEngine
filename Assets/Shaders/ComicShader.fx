cbuffer TransformBuffer : register(b0)
{
    matrix wvp;
    matrix world;
    matrix lwvp;
    float3 viewPosition;
}

cbuffer LightBuffer : register(b1)
{
    float4 lightAmbient;
    float4 lightDiffuse;
    float4 lightSpecular;
    float3 lightDirection;
}

cbuffer MaterialBuffer : register(b2)
{
    float4 materialEmissive;
    float4 materialAmbient;
    float4 materialDiffuse;
    float4 materialSpecular;
    float materialShininess;
}

cbuffer SettingsBuffer : register(b3)
{
    bool useDiffuseMap;
    bool useSpecMap;
    bool useNormMap;
    bool useBumpMap;
    bool useShadowMap;
    bool bumpWeight;
    float depthBias;
    
}

SamplerState textureSampler : register(s0);

Texture2D diffuseMap : register(t0);
Texture2D specMap : register(t1);
Texture2D normMap : register(t2);
Texture2D bumpMap : register(t3);

static const float lightBand = 0.65f;    // Light intensity (0-1) above which a surface is fully lit with flat color and no hatching
static const float midBand = 0.30f;      // Light intensity above which a surface is mid-tone (hatched) below this it is shadow
static const float hatchSpacing = 5.0f;  // Distance in screen pixels between diagonal hatch lines
static const float specCutoff = 0.5f;    // Specular strength above which a pixel becomes a solid white highlight (no falloff)
static const float outlineThreshold = 0.3f;  // Rim value (0 = facing camera, 1 = silhouette) above which a pixel is painted black.
                                             // LOWER = THICKER outline

struct VS_INPUT
{
    float3 position : POSITION;
    float3 normal : NORMAL;
    float3 tangent : TANGENT;
    float2 texCoord : TEXCOORD;
};

struct VS_OUTPUT
{
    float4 position : SV_Position;
    float3 worldNormal : NORMAL;
    float3 worldTangent : TANGENT;
    float2 texCoord : TEXCOORD0;
    float3 dirToLight : TEXCOORD1;
    float3 dirToView : TEXCOORD2;
};

VS_OUTPUT VS(VS_INPUT input)
{
    float3 localPosition = input.position;
    if (useBumpMap)
    {
        float4 bumpMapColor = bumpMap.SampleLevel(textureSampler, input.texCoord, 0.0f);
        float bumpHeight = (bumpMapColor.r * 2.0f) - 1.0f;
        localPosition += (input.normal * bumpHeight * bumpWeight);
    }
    VS_OUTPUT output;
    output.position = mul(float4(localPosition, 1.0f), wvp);
    output.worldNormal = mul(input.normal, (float3x3) world);
    output.worldTangent = mul(input.tangent, (float3x3) world);
    output.texCoord = input.texCoord;
    output.dirToLight = -lightDirection;
    
    float4 worldPos = mul(float4(localPosition, 1.0f), world);
    output.dirToView = normalize(viewPosition - worldPos.xyz);
    
    return output;
}

float Hatch(float2 screenPos, float spacing)
{
    float t = frac((screenPos.x + screenPos.y) / spacing);
    return step(0.5f, t);
}

float4 PS(VS_OUTPUT input) : SV_Target
{
    float3 n = normalize(input.worldNormal);
    float3 light = normalize(input.dirToLight);
    float3 view = normalize(input.dirToView);
    
    if (useNormMap)
    {
        float3 t = normalize(input.worldTangent);
        float3 b = normalize(cross(n, t));
        float3x3 tbnw = float3x3(t, b, n);
        float4 normMapColor = normMap.Sample(textureSampler, input.texCoord);
        float3 unpackedNormMap = normalize(float3((normMapColor.xy * 2.0f) - 1.0f, normMapColor.z));
        n = normalize(mul(unpackedNormMap, tbnw));
    }
    
    // Outline: black where the surface turns away from the camera
    float rim = 1.0f - saturate(dot(view, n));
    if (rim > outlineThreshold)
    {
        return float4(0.0f, 0.0f, 0.0f, 1.0f);
    }

    // Base color
    float4 diffuseColor = (useDiffuseMap) ? diffuseMap.Sample(textureSampler, input.texCoord) : 1.0f;
    float3 whiteness = diffuseColor.rgb * materialDiffuse.rgb * lightDiffuse.rgb;

    // Cel bands + 3. hatching in the darker bands
    float d = saturate(dot(light, n));
    float hatch = Hatch(input.position.xy, hatchSpacing);
    float3 color;
    if (d > lightBand)
    {
        color = whiteness; // lit: flat color
    }
    else if (d > midBand)
    {
        color = lerp(whiteness * 0.5f, whiteness, hatch); // mid: hatched
    }
    else
    {
        color = lerp(float3(0.0f, 0.0f, 0.0f), whiteness * 0.35f, hatch); // shadow: mostly black
    }

    // Hard specular highlight: pure white blob, no falloff
    float3 r = reflect(-light, n);
    float s = pow(saturate(dot(r, view)), materialShininess);
    s = step(specCutoff, s);
    float3 specular = s * lightSpecular.rgb * materialSpecular.rgb;

    float3 emissive = materialEmissive.rgb;
    float3 finalColor = emissive + color + specular;
    return float4(finalColor, 1.0f);
}