#version 330 core

in vec2 vTexCoord;
out vec4 FragColor;

uniform sampler2D uSceneTex;
uniform vec2 uTexelSize;        // vec2(1.0 / width, 1.0 / height)

uniform float uExposure;
uniform float uContrast;
uniform float uSaturation;
uniform float uChromaticAberration;
uniform float uVignetteIntensity;
uniform float uFisheyeStrength;
uniform bool  uEdgeDetection;
uniform vec3  uColorTint;

vec2 ApplyFisheye(vec2 uv, float strength) 
{
    if (abs(strength) < 0.0001) return uv;
    vec2 centered = uv * 2.0 - 1.0;
    float r2 = dot(centered, centered);
    vec2 warped = centered * (1.0 + strength * r2);
    return warped * 0.5 + 0.5;
}

// ACES Filmic approximation (Narkowicz)
vec3 ACESFilm(vec3 x) 
{
    float a = 2.51;
    float b = 0.03;
    float c = 2.43;
    float d = 0.59;
    float e = 0.14;
    return clamp((x * (a * x + b)) / (x * (c * x + d) + e), 0.0, 1.0);
}

float Luma(vec3 c) 
{
    return dot(c, vec3(0.2126, 0.7152, 0.0722));
}

float SobelEdge(vec2 uv) 
{
    float tl = Luma(texture(uSceneTex, uv + vec2(-uTexelSize.x,  uTexelSize.y)).rgb);
    float tc = Luma(texture(uSceneTex, uv + vec2( 0.0,           uTexelSize.y)).rgb);
    float tr = Luma(texture(uSceneTex, uv + vec2( uTexelSize.x,  uTexelSize.y)).rgb);
    float ml = Luma(texture(uSceneTex, uv + vec2(-uTexelSize.x,  0.0)).rgb);
    float mr = Luma(texture(uSceneTex, uv + vec2( uTexelSize.x,  0.0)).rgb);
    float bl = Luma(texture(uSceneTex, uv + vec2(-uTexelSize.x, -uTexelSize.y)).rgb);
    float bc = Luma(texture(uSceneTex, uv + vec2( 0.0,          -uTexelSize.y)).rgb);
    float br = Luma(texture(uSceneTex, uv + vec2( uTexelSize.x, -uTexelSize.y)).rgb);

    float gx = -tl - 2.0 * ml - bl + tr + 2.0 * mr + br;
    float gy = -tl - 2.0 * tc - tr + bl + 2.0 * bc + br;
    return clamp(length(vec2(gx, gy)), 0.0, 1.0);
}



void main() {
    vec2 uv = ApplyFisheye(vTexCoord, uFisheyeStrength);
    if (uv.x < 0.0 || uv.x > 1.0 || uv.y < 0.0 || uv.y > 1.0) {
        FragColor = vec4(0.0, 0.0, 0.0, 1.0);
        return;
    }

    // Chromatic aberration radially from screen center
    vec2 offsetDir = uv - vec2(0.5);
    float dist = length(offsetDir);
    vec2 caOffset = (dist > 0.0001) ? (offsetDir / dist) * uChromaticAberration * dist : vec2(0.0);

    float r = texture(uSceneTex, clamp(uv + caOffset, 0.0, 1.0)).r;
    float g = texture(uSceneTex, clamp(uv,            0.0, 1.0)).g;
    float b = texture(uSceneTex, clamp(uv - caOffset, 0.0, 1.0)).b;
    vec3 hdrColor = vec3(r, g, b);

    // Optional Sobel edge overlay in linear space
    if (uEdgeDetection) {
        float edge = SobelEdge(uv);
        hdrColor = mix(hdrColor, vec3(1.0), edge);
    }

    // Exposure + ACES tone mapping
    vec3 mapped = ACESFilm(hdrColor * uExposure);

    // Color tint, contrast, and saturation
    mapped *= uColorTint;
    mapped = (mapped - 0.5) * uContrast + 0.5;
    float lum = Luma(mapped);
    mapped = mix(vec3(lum), mapped, uSaturation);

    // Vignette
    vec2 centered = uv * 2.0 - 1.0;
    float vig = 1.0 - smoothstep(0.35, 1.25, length(centered) * uVignetteIntensity * 1.4);
    mapped *= clamp(vig, 0.0, 1.0);

    FragColor = vec4(clamp(mapped, 0.0, 1.0), 1.0);
}