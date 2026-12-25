#include <metal_stdlib>
#include <simd/simd.h>
#ifdef __clang__
#pragma clang diagnostic ignored "-Wall"
#endif
using namespace metal;
struct CombinedUniformData {
float4 upper2x2_3;
float2 translation_3;
array<float4, 4> colors_5;
float4 offsets_5;
int tilemode_5;
int colorSpace_5;
int doUnPremul_5;
half mode_6;
float4 upper2x2_7;
float2 translation_7;
array<float4, 4> colors_9;
float4 offsets_9;
int tilemode_9;
int colorSpace_9;
int doUnPremul_9;
half mode_10;
half4 coeffs_11;
float4 upper2x2_13;
float2 translation_13;
array<float4, 4> colors_15;
float4 offsets_15;
int tilemode_15;
int colorSpace_15;
int doUnPremul_15;
half mode_16;
float4 upper2x2_17;
float2 translation_17;
array<float4, 4> colors_19;
float4 offsets_19;
int tilemode_19;
int colorSpace_19;
int doUnPremul_19;
half mode_20;
half4 coeffs_21;
};
struct Inputs {
    uint ssboIndexVar [[user(locn0) flat]];
    float2 LocalMatrix_3_Var [[user(locn1)]];
    float2 LocalMatrix_7_Var [[user(locn2)]];
    float2 LocalMatrix_13_Var [[user(locn3)]];
    float2 LocalMatrix_17_Var [[user(locn4)]];
};
struct Outputs {
    half4 sk_FragColor [[color(0)]];
};
struct CombinedUniforms {
CombinedUniformData combinedUniformData[1];
};
struct IntrinsicUniforms {
float4 viewport;
float4 dstReadBounds;
};
struct Globals {
    const device CombinedUniforms* _anonInterface0;
    uint uniformSsboIndex;
    constant IntrinsicUniforms* _anonInterface1;
};
half3 a_Qh3h3(half3 a);
half3 css_hsl_to_srgb_Qh3h3(half3 b);
half3 css_lab_to_xyz_Qh3h3(half3 a);
half3 css_oklab_gamut_map_to_linear_srgb_Qh3h3(half3 a);
half3 css_oklab_to_linear_srgb_Qh3h3(half3 a);
half b_Qhh2h2(half2 a, half2 b);
half4 interpolated_to_rgb_unpremul_Qh4h4ii(half4 a, int b, int c);
float2 v_Qf2if2(int a, float2 b);
half4 w_Qh4f4f4f2(array<float4, 4> a, float4 b, float2 c);
half4 sk_csxform_prealpha_h4h4h(half4 a, half b);
half4 sk_radial_grad_4_shader_h4f2f4f4iii(float2 a, array<float4, 4> b, float4 c, int d, int e, int f);
half3 a_Qh3h3(half3 a) {
return half3(a.z, a.y * cos(((a.x) * 0.0174532925)), a.y * sin(((a.x) * 0.0174532925)));
}
half3 css_hsl_to_srgb_Qh3h3(half3 b) {
    half _skTemp0;
    half _skTemp1;
    half3 _skTemp2;
    half _skTemp3;
b.x = (_skTemp0 = b.x, _skTemp1 = 360.0h, _skTemp0 - _skTemp1 * floor(_skTemp0 / _skTemp1));
if (b.x < 0.0h) b.x = b.x + 360.0h;
b.yz = b.yz * 0.01h;
half3 c = (_skTemp2 = half3(0.0h, 8.0h, 4.0h) + b.x * 0.0333333351h, _skTemp3 = 12.0h, _skTemp2 - _skTemp3 * floor(_skTemp2 / _skTemp3));
half d = b.y * min(b.z, 1.0h - b.z);
return b.z - d * clamp(min(c - 3.0h, 9.0h - c), -1.0h, 1.0h);
}
half3 css_lab_to_xyz_Qh3h3(half3 a) {
half3 d;
d.y = (a.x + 16.0h) * 0.00862069h;
d.x = a.y * 0.002h + d.y;
d.z = d.y - a.z * 0.005h;
half3 g = powr(d, half3(3.0h));
half3 h = half3(g.x > 0.008856452h ? g.x : (116.0h * d.x - 16.0h) * 0.00110705639h, a.x > 8.000001h ? g.y : a.x * 0.00110705639h, g.z > 0.008856452h ? g.z : (116.0h * d.z - 16.0h) * 0.00110705639h);
return h * half3(0.9642956h, 1.0h, 0.825104535h);
}
half3 css_oklab_gamut_map_to_linear_srgb_Qh3h3(half3 a) {
const half2 r = half2(-0.014804h, -0.162608h);
const half2 s = half2(-0.276786h, 0.004193h);
half2 z = a.yz;
half A;
half2 B;
half2 C;
if (dot(z, half2(0.409702h, -0.912219h)) < 0.0h) if (dot(z, half2(0.460276h, 0.887776h)) < 0.0h) if (dot(z, half2(-0.171122h, 0.98525h)) < 0.0h) {
A = 0.102047h;
B = r;
C = s;
} else {
A = 0.092029h;
B = half2(-0.038533h, -0.00165h);
C = half2(-0.232572h, -0.094331h);
} else if (dot(z, half2(0.947925h, 0.318495h)) < 0.0h) {
A = 0.081709h;
B = half2(-0.034601h, -0.002215h);
C = half2(0.012185h, 0.338031h);
} else {
A = 0.091132h;
B = half2(0.07037h, 0.034139h);
C = half2(0.01817h, 0.37855h);
} else if (dot(z, half2(-0.9068h, 0.421562h)) < 0.0h) if (dot(z, half2(-0.397919h, -0.917421h)) < 0.0h) {
A = 0.113902h;
B = half2(0.090836h, 0.036251h);
C = half2(0.226781h, 0.018764h);
} else {
A = 0.161739h;
B = half2(-0.008202h, -0.264819h);
C = half2(0.187156h, -0.284304h);
} else {
A = 0.102047h;
B = r;
C = s;
}
half D = 1.0h;
half E = dot(B, z);
if (E > 0.0h) {
half F = 1.0h - a.x;
half G = A * F;
if (G < E) D = min(D, G / E);
}
half F = dot(C, z);
if (F > 0.0h) {
half G = a.x;
half H = A * G;
if (H < F) D = min(D, H / F);
}
a.yz = a.yz * D;
return css_oklab_to_linear_srgb_Qh3h3(a);
}
half3 css_oklab_to_linear_srgb_Qh3h3(half3 a) {
half b = (a.x + 0.396337777h * a.y) + 0.215803757h * a.z;
half c = (a.x - 0.105561346h * a.y) - 0.06385417h * a.z;
half d = (a.x - 0.08948418h * a.y) - 1.29148555h * a.z;
half e = (b * b) * b;
half f = (c * c) * c;
half g = (d * d) * d;
return half3((4.0767417h * e - 3.3077116h * f) + 0.230969936h * g, (-1.268438h * e + 2.60975742h * f) - 0.341319382h * g, (-0.00419608643h * e - 0.7034186h * f) + 1.70761466h * g);
}
half b_Qhh2h2(half2 a, half2 b) {
return 2.0h * b.x <= b.y ? (2.0h * a.x) * b.x : a.y * b.y - (2.0h * (b.y - b.x)) * (a.y - a.x);
}
half4 interpolated_to_rgb_unpremul_Qh4h4ii(half4 a, int b, int c) {
if (bool(c)) switch (b) {
case 2:
case 3:
case 4:
a = half4(a.xyz / max(a.w, 0.0001h), a.w);
break;
case 5:
case 6:
case 7:
case 9:
case 10:
a = half4(a.x, a.yz / max(a.w, 0.0001h), a.w);
break;
}
switch (b) {
case 2:
a.xyz = css_lab_to_xyz_Qh3h3(a.xyz);
break;
case 3:
a.xyz = css_oklab_to_linear_srgb_Qh3h3(a.xyz);
break;
case 4:
a.xyz = css_oklab_gamut_map_to_linear_srgb_Qh3h3(a.xyz);
break;
case 5:
a.xyz = css_lab_to_xyz_Qh3h3(a_Qh3h3(a.xyz));
break;
case 6:
a.xyz = css_oklab_to_linear_srgb_Qh3h3(a_Qh3h3(a.xyz));
break;
case 7:
a.xyz = css_oklab_gamut_map_to_linear_srgb_Qh3h3(a_Qh3h3(a.xyz));
break;
case 9:
a.xyz = css_hsl_to_srgb_Qh3h3(a.xyz);
break;
case 10:
half3 _3_a = a.xyz;
half3 _4_b;
_3_a.yz = _3_a.yz * 0.01h;
if (_3_a.y + _3_a.z >= 1.0h) _4_b = half3(_3_a.y / (_3_a.y + _3_a.z)); else {
_4_b = css_hsl_to_srgb_Qh3h3(half3(_3_a.x, 100.0h, 50.0h));
_4_b *= (1.0h - _3_a.y) - _3_a.z;
_4_b += _3_a.y;
}
a.xyz = _4_b;
break;
}
return a;
}
float2 v_Qf2if2(int a, float2 b) {
switch (a) {
case 0:
b.x = saturate(b.x);
break;
case 1:
b.x = fract(b.x);
break;
case 2:
{
float c = b.x - 1.0;
b.x = (c - 2.0 * floor(c * 0.5)) - 1.0;
if (false) b.x = clamp(b.x, -1.0, 1.0);
b.x = abs(b.x);
break;
}
case 3:
if (b.x < 0.0 || b.x > 1.0) return float2(0.0, -1.0);
break;
}
return b;
}
half4 w_Qh4f4f4f2(array<float4, 4> a, float4 b, float2 c) {
if (c.y < 0.0) return half4(0.0h); else if (c.x <= b.x) return half4(a[0]); else if (c.x < b.y) return half4(mix(a[0], a[1], (c.x - b.x) / (b.y - b.x))); else if (c.x < b.z) return half4(mix(a[1], a[2], (c.x - b.y) / (b.z - b.y))); else if (c.x < b.w) return half4(mix(a[2], a[3], (c.x - b.z) / (b.w - b.z))); else return half4(a[3]);
}
half4 sk_csxform_prealpha_h4h4h(half4 a, half b) {
if (b < 0.0h) {
return half4(a.xyz / max(a.w, 0.0001h), a.w);
} else {
half c = max(a.w, b - 1.0h);
half d = max(c, 1.0h - b);
return half4(a.xyz * d, c);
}
}
half4 sk_radial_grad_4_shader_h4f2f4f4iii(float2 a, array<float4, 4> b, float4 c, int d, int e, int f) {
float _33_b = length(a);
float2 g = float2(_33_b, 1.0);
g = v_Qf2if2(d, g);
half4 h = w_Qh4f4f4f2(b, c, g);
return interpolated_to_rgb_unpremul_Qh4h4ii(h, e, f);
}
fragment Outputs fragmentMain(Inputs _in [[stage_in]], const device CombinedUniforms& _anonInterface0 [[buffer(1)]], constant IntrinsicUniforms& _anonInterface1 [[buffer(0)]], bool _frontFacing [[front_facing]], float4 _fragCoord [[position]]) {
Globals _globals{&_anonInterface0, {}, &_anonInterface1};
(void)_globals;
Outputs _out;
(void)_out;
_globals.uniformSsboIndex = _in.ssboIndexVar;
half4 _19_a = sk_csxform_prealpha_h4h4h(sk_radial_grad_4_shader_h4f2f4f4iii(_in.LocalMatrix_3_Var, _globals._anonInterface0->combinedUniformData[_globals.uniformSsboIndex].colors_5, _globals._anonInterface0->combinedUniformData[_globals.uniformSsboIndex].offsets_5, _globals._anonInterface0->combinedUniformData[_globals.uniformSsboIndex].tilemode_5, _globals._anonInterface0->combinedUniformData[_globals.uniformSsboIndex].colorSpace_5, _globals._anonInterface0->combinedUniformData[_globals.uniformSsboIndex].doUnPremul_5), _globals._anonInterface0->combinedUniformData[_globals.uniformSsboIndex].mode_6);
half4 _20_b = sk_csxform_prealpha_h4h4h(sk_radial_grad_4_shader_h4f2f4f4iii(_in.LocalMatrix_7_Var, _globals._anonInterface0->combinedUniformData[_globals.uniformSsboIndex].colors_9, _globals._anonInterface0->combinedUniformData[_globals.uniformSsboIndex].offsets_9, _globals._anonInterface0->combinedUniformData[_globals.uniformSsboIndex].tilemode_9, _globals._anonInterface0->combinedUniformData[_globals.uniformSsboIndex].colorSpace_9, _globals._anonInterface0->combinedUniformData[_globals.uniformSsboIndex].doUnPremul_9), _globals._anonInterface0->combinedUniformData[_globals.uniformSsboIndex].mode_10);
half4 _21_c = _globals._anonInterface0->combinedUniformData[_globals.uniformSsboIndex].coeffs_11;
half2 _22_d = _21_c.xy + _21_c.zw * half2(_20_b.w, _19_a.w);
half4 _23_a = sk_csxform_prealpha_h4h4h(sk_radial_grad_4_shader_h4f2f4f4iii(_in.LocalMatrix_13_Var, _globals._anonInterface0->combinedUniformData[_globals.uniformSsboIndex].colors_15, _globals._anonInterface0->combinedUniformData[_globals.uniformSsboIndex].offsets_15, _globals._anonInterface0->combinedUniformData[_globals.uniformSsboIndex].tilemode_15, _globals._anonInterface0->combinedUniformData[_globals.uniformSsboIndex].colorSpace_15, _globals._anonInterface0->combinedUniformData[_globals.uniformSsboIndex].doUnPremul_15), _globals._anonInterface0->combinedUniformData[_globals.uniformSsboIndex].mode_16);
half4 _24_b = sk_csxform_prealpha_h4h4h(sk_radial_grad_4_shader_h4f2f4f4iii(_in.LocalMatrix_17_Var, _globals._anonInterface0->combinedUniformData[_globals.uniformSsboIndex].colors_19, _globals._anonInterface0->combinedUniformData[_globals.uniformSsboIndex].offsets_19, _globals._anonInterface0->combinedUniformData[_globals.uniformSsboIndex].tilemode_19, _globals._anonInterface0->combinedUniformData[_globals.uniformSsboIndex].colorSpace_19, _globals._anonInterface0->combinedUniformData[_globals.uniformSsboIndex].doUnPremul_19), _globals._anonInterface0->combinedUniformData[_globals.uniformSsboIndex].mode_20);
half4 _25_c = _globals._anonInterface0->combinedUniformData[_globals.uniformSsboIndex].coeffs_21;
half2 _26_d = _25_c.xy + _25_c.zw * half2(_24_b.w, _23_a.w);
half4 _27_a = _19_a * _22_d.x + _20_b * _22_d.y;
half4 _28_b = _23_a * _26_d.x + _24_b * _26_d.y;
half4 _29_c = half4(b_Qhh2h2(_27_a.xw, _28_b.xw), b_Qhh2h2(_27_a.yw, _28_b.yw), b_Qhh2h2(_27_a.zw, _28_b.zw), _27_a.w + (1.0h - _27_a.w) * _28_b.w);
_29_c.xyz = _29_c.xyz + (_28_b.xyz * (1.0h - _27_a.w) + _27_a.xyz * (1.0h - _28_b.w));
half4 outColor_1 = _29_c;
_out.sk_FragColor = outColor_1;
return _out;
}
