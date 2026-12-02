#version 330

in vec3 fragPos;
in vec3 fragNormal;
in vec2 fragTexCoord;

out vec4 finalColor;

uniform sampler2D texture0;
uniform vec4 colDiffuse;

uniform vec3 lightPos;
uniform vec3 viewPos;
uniform float ambientStrength;

uniform float uTileScale;
uniform vec3 uFogColor;
uniform float uFogStart;
uniform float uFogEnd;

void main() {
    vec3 N = normalize(fragNormal);
    vec3 L = normalize(lightPos - fragPos);
    vec3 V = normalize(viewPos - fragPos);

    vec2 tiledUV = fragPos.xz * uTileScale;
    vec3 surfaceAlbedo = texture(texture0, tiledUV).rgb * colDiffuse.rgb;

    float diff = max(dot(N, L), 0.0);
    vec3 H = normalize(L + V);
    float spec = pow(max(dot(N, H), 0.0), 16.0) * 0.08 * diff;

    vec3 litColor = (ambientStrength + diff) * surfaceAlbedo + vec3(spec);

    float viewDist = length(viewPos - fragPos);
    float fogFactor = clamp((viewDist - uFogStart) / (uFogEnd - uFogStart), 0.0, 1.0);
    vec3 finalRgb = mix(litColor, uFogColor, fogFactor);

    finalColor = vec4(finalRgb, colDiffuse.a);
}