#version 330

in vec3 fragPos;
in vec3 fragNormal;
in vec3 localPos;

out vec4 finalColor;

uniform vec4 colDiffuse;

uniform vec3 lightPos;
uniform vec3 viewPos;
uniform float ambientStrength;

void main() {
    vec3 N = normalize(fragNormal);
    vec3 L = normalize(lightPos - fragPos);
    vec3 V = normalize(viewPos - fragPos);
    vec3 H = normalize(L + V);

    vec3 baseColor = colDiffuse.rgb;

    float diff    = max(dot(N, L), 0.0);
    float skyFill = 0.5 + 0.5 * N.y;
    vec3 ambient  = mix(vec3(0.76, 0.82, 0.94), vec3(1.0, 0.98, 0.94), skyFill) * ambientStrength;
    vec3 diffuse  = diff * vec3(1.0, 0.96, 0.90);
    float spec    = pow(max(dot(N, H), 0.0), 24.0) * 0.10;

    vec3 litColor = (ambient + diffuse) * baseColor + vec3(spec);

    vec3 edgeDist  = abs(localPos);
    float onEdgeX  = step(0.485, edgeDist.x);
    float onEdgeY  = step(0.485, edgeDist.y);
    float onEdgeZ  = step(0.485, edgeDist.z);
    float isCorner = clamp((onEdgeX + onEdgeY + onEdgeZ) - 1.0, 0.0, 1.0);
    litColor       = mix(litColor, litColor * 0.78, isCorner * 0.65);

    bool isTopFace = N.y > 0.85;
    bool isPadTint = (colDiffuse.g > colDiffuse.r * 1.15) || (colDiffuse.r > 0.7 && colDiffuse.g > 0.6);

    if (isTopFace && isPadTint) {
        float ringDist    = max(edgeDist.x, edgeDist.z);
        float outerBorder = step(0.41, ringDist) * (1.0 - step(0.46, ringDist));
        float innerTarget = step(0.16, ringDist) * (1.0 - step(0.21, ringDist));
        float marking     = clamp(outerBorder + innerTarget, 0.0, 1.0);

        litColor = mix(litColor, vec3(1.0, 1.0, 1.0), marking * 0.8);
    }

    finalColor = vec4(litColor, colDiffuse.a);
}