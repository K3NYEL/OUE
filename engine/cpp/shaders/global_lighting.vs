#version 330
in vec3 vertexPosition;
in vec2 vertexTexCoord;
in vec3 vertexNormal;
uniform mat4 mvp;
uniform mat4 matModel;
out vec3 fragWorldPosition;
out vec3 fragWorldNormal;
out vec2 fragTexCoord;
void main() {
    vec4 worldPosition = matModel * vec4(vertexPosition, 1.0);
    fragWorldPosition = worldPosition.xyz;
    fragWorldNormal = normalize(mat3(transpose(inverse(matModel))) * vertexNormal);
    fragTexCoord = vertexTexCoord;
    gl_Position = mvp * vec4(vertexPosition, 1.0);
}
