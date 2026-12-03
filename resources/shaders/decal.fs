#version 330

in vec3 fragPosition;
in vec2 fragTexCoord;
in vec2 fragDecalTexCoord;   //Decal texture coordinates output by the decal.vs shader
in vec3 fragNormal;
in vec4 fragColor;


uniform sampler2D texture0;
uniform vec4 colDiffuse;

uniform sampler2D decalTex;     // My decal texture
uniform vec3 viewPos;
uniform vec3 lightPos;
uniform vec3 lightColor;
uniform float ambientStrength;
uniform float specularStrength;
uniform float shininess;

out vec4 finalColor;

void main() {
    vec4 baseSample = texture(texture0, fragTexCoord);
    vec3 surfaceColor = baseSample.rgb * colDiffuse.rgb * fragColor.rgb;
    float alpha = baseSample.a * colDiffuse.a * fragColor.a;

    // Put decal only if UV coordinate falls within 1.0 and 0.0
    if (fragDecalTexCoord.x >= 0.0 && fragDecalTexCoord.x <= 1.0 &&
        fragDecalTexCoord.y >= 0.0 && fragDecalTexCoord.y <= 1.0) {
        vec4 decalSample = texture(decalTex, fragDecalTexCoord);
        surfaceColor = mix(surfaceColor, decalSample.rgb, decalSample.a);
    }

    vec3 N = normalize(fragNormal);
    vec3 L = normalize(lightPos);
    vec3 V = normalize(viewPos - fragPosition);
    vec3 R = reflect(-L, N);

    // Ambient lighting
    vec3 ambient = ambientStrength * lightColor * surfaceColor;

    // Diffuse lighting
    float diff = max(dot(N, L), 0.0);
    vec3 diffuse = diff * lightColor * surfaceColor;

    // Specular lighting
    float spec = pow(max(dot(V, R), 0.0), max(shininess, 1.0));
    vec3 specular = specularStrength * spec * lightColor;

    // Combine all of them into a final color
    finalColor = vec4(ambient + diffuse + specular, alpha);
}