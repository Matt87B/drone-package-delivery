#version 330

in vec3 fragPos;
in vec3 fragNormal;
in vec4 fragColor;

out vec4 finalColor;

uniform vec3 lightPos;
uniform vec3 viewPos;
uniform vec4 colDiffuse;

uniform float ambientStrength;
uniform float specularStrength;
uniform float shininess;

void main() {
    vec3 N = normalize(fragNormal);
    vec3 L = normalize(lightPos - fragPos);
    vec3 V = normalize(viewPos - fragPos);
    vec3 R = reflect(-L, N);

    // Ambient
    vec3 ambient = ambientStrength * colDiffuse.rgb;

    // Diffuse
    float diff = max(dot(N, L), 0.0);
    vec3 diffuse = diff * colDiffuse.rgb;

    // Specular
    float spec = 0.0;
    if (diff > 0.0)
    {
        spec = pow(max(dot(V, R), 0.0), shininess);
    }
    vec3 specular = specularStrength * spec * vec3(1.0, 1.0, 1.0);

    vec3 result = ambient + diffuse + specular;

    finalColor = vec4(result, colDiffuse.a) * fragColor;
}