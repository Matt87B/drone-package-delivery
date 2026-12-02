#version 330

in vec3 vertexPosition;
in vec2 vertexTexCoord;
in vec3 vertexNormal;
in vec4 vertexColor;

uniform mat4 mvp;

// Output vertex attributes (passed to the fragment shader)
out vec2 fragTexCoord;
out vec4 fragColor;

void main()
{
    // Pass texture coordinates and vertex color to the fragment shader
    fragTexCoord = vertexTexCoord;
    fragColor = vertexColor;

    // Calculate final screen position
    gl_Position = mvp * vec4(vertexPosition, 1.0);
}
