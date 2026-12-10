#version 330

in vec3 fragWorldPosition;
in vec3 fragWorldNormal;
in vec4 fragVertexColor;

uniform vec3 lightDirection;
uniform vec4 ambientColor;
uniform vec4 lightColor;
uniform vec4 baseColor;
uniform vec4 colDiffuse;

out vec4 finalColor;

void main() {
    // Derivative-based geometric normals make each triangle read as a flat face,
    // even when the source mesh contains smoothed vertex normals.
    vec3 geometricNormal = normalize(cross(dFdx(fragWorldPosition), dFdy(fragWorldPosition)));
    vec3 referenceNormal = normalize(fragWorldNormal);
    if (dot(geometricNormal, referenceNormal) < 0.0) {
        geometricNormal = -geometricNormal;
    }

    float diffuse = max(dot(geometricNormal, normalize(-lightDirection)), 0.0);

    // One shared ambient + directional diffuse model.
    // No specular term, metallic response, or environment reflections.
    vec3 illumination = ambientColor.rgb + lightColor.rgb * diffuse;
    vec3 albedo = baseColor.rgb * colDiffuse.rgb * fragVertexColor.rgb;

    finalColor = vec4(albedo * illumination, baseColor.a * colDiffuse.a * fragVertexColor.a);
}
