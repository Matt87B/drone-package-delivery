#version 330

in vec3 fragPos;
in vec3 fragNormal;
in vec2 fragTexCoord;
in vec3 localPos;

out vec4 finalColor;

uniform sampler2D texture0;
uniform vec4 colDiffuse;

uniform vec3 lightPos;
uniform vec3 viewPos;
uniform float ambientStrength;

uniform float uTime;
uniform vec3 uHighlightColor;
uniform float uIsCarried;

void main() {
    vec3 N = normalize(fragNormal);
    vec3 L = normalize(lightPos - fragPos);
    vec3 V = normalize(viewPos - fragPos);

    vec4 texColor = texture(texture0, fragTexCoord);
    vec3 baseAlbedo = texColor.rgb * colDiffuse.rgb;

    float diff = max(dot(N, L), 0.0);
    vec3 lighting = (ambientStrength + diff) * baseAlbedo;

    float fresnel           = pow(1.0 - max(dot(N, V), 0.0), 3.0);
    float pulse             = 0.5 + 0.5 * sin(uTime * 4.0);
    float beaconStrength    = fresnel * mix(0.35 + 0.65 * pulse, 0.0, uIsCarried);
    vec3 rimGlow            = uHighlightColor * beaconStrength;

    vec3 edgeDist           = abs(localPos);
    float isBorder          = step(0.47, max(max(edgeDist.x, edgeDist.y), edgeDist.z));
    vec3 borderAccent       = uHighlightColor * (0.25 * isBorder * (1.0 - uIsCarried));

    finalColor = vec4(lighting + rimGlow + borderAccent, colDiffuse.a);
}