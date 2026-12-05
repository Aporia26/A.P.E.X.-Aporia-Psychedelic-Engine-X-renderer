#version 330 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTexCoord;
layout(location = 3) in vec3 aTangent;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;

out vec3 vWorldPos;
out vec2 vTexCoord;
out mat3 vTBN;

void main()
{
    vec4 worldPos = uModel * vec4(aPos, 1.0);
    vWorldPos = worldPos.xyz;
    vTexCoord = aTexCoord;

    mat3 normalMat = transpose(inverse(mat3(uModel)));
    vec3 N = normalize(normalMat * aNormal);
    vec3 T = normalize(normalMat * aTangent);

    //re-orthogonalize T with respect to N (Gram-Schhimdt)
    T = normalize(T - dot(T,N) * N);
    vec3 B = cross(N,T);
    vTBN = mat3(T, B, N);

    gl_Position  = uProjection * uView * worldPos;
}