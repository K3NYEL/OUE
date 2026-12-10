#version 330

in vec3 vertexPosition;
in vec2 vertexTexCoord;
in vec3 vertexNormal;
in vec4 vertexColor;

uniform mat4 mvp;
uniform mat4 matModel;

out vec3 fragWorldPosition;
out vec3 fragWorldNormal;
out vec4 fragVertexColor;

void main() {
    vec4 worldPosition = matModel * vec4(vertexPosition, 1.0);
    fragWorldPosition = worldPosition.xyz;
    fragWorldNormal = normalize(mat3(transpose(inverse(matModel))) * vertexNormal);
    fragVertexColor = vertexColor;
    gl_Position = mvp * vec4(vertexPosition, 1.0);
}
