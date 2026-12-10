#version 330
in vec3 fragWorldPosition;
in vec3 fragWorldNormal;
uniform vec3 lightDirection;
uniform vec4 ambientColor;
uniform vec4 lightColor;
uniform vec4 baseColor;
uniform vec4 colDiffuse;
out vec4 finalColor;
void main() {
    vec3 geometricNormal = normalize(cross(dFdx(fragWorldPosition), dFdy(fragWorldPosition)));
    vec3 referenceNormal = normalize(fragWorldNormal);
    if (dot(geometricNormal, referenceNormal) < 0.0) geometricNormal = -geometricNormal;
    float diffuse = max(dot(geometricNormal, normalize(-lightDirection)), 0.0);
    vec3 illumination = ambientColor.rgb + lightColor.rgb * diffuse;
    vec3 albedo = baseColor.rgb * colDiffuse.rgb;
    // Matte diffuse only: no specular, metallic or environment reflection.
    finalColor = vec4(albedo * illumination, baseColor.a * colDiffuse.a);
}
