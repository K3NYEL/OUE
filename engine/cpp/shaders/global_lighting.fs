#version 330

in vec3 fragWorldPosition;
in vec3 fragWorldNormal;
in vec4 fragVertexColor;

uniform vec3 lightDirection;
uniform vec4 ambientColor;
uniform vec4 lightColor;
uniform vec4 baseColor;

out vec4 finalColor;

void main() {
    vec3 normal = normalize(fragWorldNormal);
    float diffuse = max(dot(normal, normalize(-lightDirection)), 0.0);

    // Ambient + single directional diffuse light.
    // Deliberately no specular term: surfaces stay matte.
    vec3 illumination = ambientColor.rgb + lightColor.rgb * diffuse;
    vec3 albedo = baseColor.rgb * fragVertexColor.rgb;

    finalColor = vec4(albedo * illumination, baseColor.a * fragVertexColor.a);
}
