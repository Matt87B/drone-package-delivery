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

// Pass the time in for the animated effect
uniform float uTime;
// 0 = Idle or delivered, 1 = Detected, 2 = Carried
uniform int uOutlineState; 

void main() {
    vec3 N = normalize(fragNormal);
    vec3 L = normalize(lightPos - fragPos);
    vec3 V = normalize(viewPos - fragPos);

    vec4 texColor = texture(texture0, fragTexCoord);
    vec3 baseAlbedo = texColor.rgb * colDiffuse.rgb;

    float diff = max(dot(N, L), 0.0);
    vec3 lighting = (ambientStrength + diff) * baseAlbedo;

    vec3 highlightColor = vec3(0.0);
    float activeMask    = 0.0;

    // Set colour based on if package is detected or being carried
    if (uOutlineState == 1) {
        highlightColor = vec3(1.0, 0.15, 0.15);
        activeMask     = 1.0;
    }
    else if (uOutlineState == 2) {
        highlightColor = vec3(0.15, 1.0, 0.25);
        activeMask     = 1.0;
    }

    // Pulse based on uTime (passed as a float using SetShaderValue)
    float pulse = 0.5 + 0.5 * sin(uTime * 4.0);

    float fresnel        = pow(1.0 - max(dot(N, V), 0.0), 2.5);
    float beaconStrength = fresnel * (0.35 + 0.65 * pulse) * activeMask;
    vec3 rimGlow         = highlightColor * beaconStrength;

    vec3 edgeDist        = abs(localPos);
    float isBorder       = step(0.46, max(max(edgeDist.x, edgeDist.y), edgeDist.z));
    float borderPulse    = mix(0.25, 0.85, pulse);
    vec3 borderAccent    = highlightColor * (borderPulse * isBorder * activeMask);

    vec3 surfacePulse    = highlightColor * (0.1 * pulse * activeMask);

    // Mix final colour by combining all of the values
    finalColor = vec4(lighting + rimGlow + borderAccent + surfacePulse, colDiffuse.a);
}