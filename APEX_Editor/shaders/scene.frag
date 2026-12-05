#version 330 core

in vec3 vWorldPos;
in vec2 vTexCoord;
in mat3 vTBN;

out vec4 FragColor;

// Material maps & fallbacks
uniform sampler2D uAlbedoMap;
uniform sampler2D uNormalMap;
uniform sampler2D uRoughnessMap;
uniform sampler2D uMetallicMap;

uniform bool uHasAlbedoMap;
uniform bool uHasNormalMap;
uniform bool uHasRoughnessMap;
uniform bool uHasMetallicMap;

uniform vec3  uBaseColor;
uniform float uNormalStrength;
uniform float uRoughness;
uniform float uMetallic;

// Lighting & camera
uniform vec3 uViewPos;
uniform vec3 uLightDir;
uniform vec3 uLightColor;
uniform float uLightIntensity;

// 0: Lit, 1: Albedo Only, 2: Normals Only, 3: Roughness Only, 4: Metallic Only
uniform int uDebugMode;

const float PI = 3.14159265359;

vec3 SampleAlbedo() {
    vec3 texCol = uHasAlbedoMap ? texture(uAlbedoMap, vTexCoord).rgb : vec3(1.0);
    return texCol * uBaseColor;
}

vec3 SampleWorldNormal() {
    vec3 n = normalize(vTBN[2]); // Vertex normal fallback
    if (uHasNormalMap) {
        vec3 mapN = texture(uNormalMap, vTexCoord).xyz * 2.0 - 1.0;
        mapN.xy *= uNormalStrength;
        n = normalize(vTBN * normalize(mapN));
    }
    return n;
}

float SampleRoughness() {
    float r = uRoughness;
    if (uHasRoughnessMap) {
        r = texture(uRoughnessMap, vTexCoord).r * uRoughness;
    }
    return clamp(r, 0.04, 1.0);
}

float SampleMetallic() {
    float m = uMetallic;
    if (uHasMetallicMap) {
        m = texture(uMetallicMap, vTexCoord).r * uMetallic;
    }
    return clamp(m, 0.0, 1.0);
}

// Cook-Torrance PBR helpers
float DistributionGGX(vec3 N, vec3 H, float roughness) {
    float a = roughness * roughness;
    float a2 = a * a;
    float NdotH = max(dot(N, H), 0.0);
    float NdotH2 = NdotH * NdotH;
    float denom = (NdotH2 * (a2 - 1.0) + 1.0);
    return a2 / max(PI * denom * denom, 0.0001);
}

float GeometrySchlickGGX(float NdotV, float roughness) {
    float r = roughness + 1.0;
    float k = (r * r) / 8.0;
    return NdotV / max(NdotV * (1.0 - k) + k, 0.0001);
}

float GeometrySmith(vec3 N, vec3 V, vec3 L, float roughness) {
    return GeometrySchlickGGX(max(dot(N, V), 0.0), roughness) *
           GeometrySchlickGGX(max(dot(N, L), 0.0), roughness);
}

vec3 FresnelSchlick(float cosTheta, vec3 F0) {
    return F0 + (1.0 - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
}

void main() {
    vec3 albedo    = SampleAlbedo();
    vec3 N         = SampleWorldNormal();
    float roughness = SampleRoughness();
    float metallic  = SampleMetallic();

    if (uDebugMode == 1) {
        FragColor = vec4(albedo, 1.0);
        return;
    }
    if (uDebugMode == 2) {
        FragColor = vec4(N * 0.5 + 0.5, 1.0);
        return;
    }
    if (uDebugMode == 3) {
        FragColor = vec4(vec3(roughness), 1.0);
        return;
    }
    if (uDebugMode == 4) {
        FragColor = vec4(vec3(metallic), 1.0);
        return;
    }

    // Mode 0: PBR directional + ambient lighting
    vec3 V = normalize(uViewPos - vWorldPos);
    vec3 L = normalize(-normalize(uLightDir)); 
    vec3 H = normalize(V + L);

    vec3 F0 = mix(vec3(0.04), albedo, metallic);
    float NDF = DistributionGGX(N, H, roughness);
    float G   = GeometrySmith(N, V, L, roughness);
    vec3  F   = FresnelSchlick(max(dot(H, V), 0.0), F0);

    vec3 numerator = NDF * G * F;
    float denominator = 4.0 * max(dot(N, V), 0.0) * max(dot(N, L), 0.0) + 0.0001;
    vec3 specular = numerator / denominator;

    vec3 kS = F;
    vec3 kD = (vec3(1.0) - kS) * (1.0 - metallic);
    float NdotL = max(dot(N, L), 0.0);

    vec3 radiance = uLightColor * uLightIntensity;
    vec3 Lo = (kD * albedo / PI + specular) * radiance * NdotL;
    vec3 ambient = vec3(0.06) * albedo;

    FragColor = vec4(ambient + Lo, 1.0);
}