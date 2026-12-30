#include "ReShade.fxh"

uniform int Preset < ui_type = "combo"; ui_items = "Custom\0Default\0Clear PvP\0"; > = 0;
uniform float Gamma < ui_type = "slider"; ui_min = 0.5; ui_max = 1.5; > = 1.0;
uniform float Saturation < ui_type = "slider"; ui_min = 0.0; ui_max = 2.0; > = 1.0;
uniform float Sharpness < ui_type = "slider"; ui_min = 0.0; ui_max = 1.0; > = 0.0;
uniform bool Crosshair = false;
uniform float CrossSize < ui_type = "slider"; ui_min = 3.0; ui_max = 30.0; > = 8.0;
uniform float3 CrossColor < ui_type = "color"; > = float3(0.92, 0.78, 0.47);

float3 PS_ElJefe(float4 pos : SV_Position, float2 uv : TexCoord) : SV_Target
{
    float g = Gamma, s = Saturation, sh = Sharpness;
    if (Preset == 1) { g = 1.0; s = 1.0; sh = 0.0; }
    if (Preset == 2) { g = 1.2; s = 1.2; sh = 0.5; }

    float2 px = float2(BUFFER_RCP_WIDTH, BUFFER_RCP_HEIGHT);
    float3 c = tex2D(ReShade::BackBuffer, uv).rgb;
    float3 blur = (tex2D(ReShade::BackBuffer, uv + float2(px.x, 0)).rgb
                 + tex2D(ReShade::BackBuffer, uv - float2(px.x, 0)).rgb
                 + tex2D(ReShade::BackBuffer, uv + float2(0, px.y)).rgb
                 + tex2D(ReShade::BackBuffer, uv - float2(0, px.y)).rgb) * 0.25;
    c = saturate(c + (c - blur) * sh);
    c = pow(c, 1.0 / g);
    float luma = dot(c, float3(0.2126, 0.7152, 0.0722));
    c = saturate(lerp(luma.xxx, c, s));

    float2 d = abs(pos.xy - float2(BUFFER_WIDTH, BUFFER_HEIGHT) * 0.5);
    if (Crosshair && ((d.x < 1.0 && d.y < CrossSize) || (d.y < 1.0 && d.x < CrossSize)))
        c = CrossColor;
    return c;
}

technique ElJefeStefanosVisuals
{
    pass { VertexShader = PostProcessVS; PixelShader = PS_ElJefe; }
}
