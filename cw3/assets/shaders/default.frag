#version 430

in vec3 v2fColor;
in vec3 v2fNormal;
in vec2 v2fTexCoord;
in vec3 v2fPosition;


layout (location = 0) out vec3 oColor;
layout (location = 2) uniform vec3 uLightDir;
layout (location = 3) uniform vec3 uSunColor;
layout (location = 4) uniform vec3 uSceneAmbient;

layout (location = 5) uniform vec3 materialAmbient;
layout (location = 6) uniform vec3 materialDiffuse;

layout(location = 7) uniform float pi;

layout (location = 8) uniform vec3 camera;
layout (location = 9) uniform vec3 materialSpecular;
layout (location = 10) uniform float shininess;


layout (binding = 0) uniform sampler2D uTexture;

void main()
{ 
    vec3 normal = normalize(v2fNormal);

    float nDotL = max(0.0, dot(normal, uLightDir));
    
    vec3 view = normalize( camera - v2fPosition);

    vec3 am = uSceneAmbient * materialAmbient;
    vec3 dif = uSunColor * materialDiffuse / pi;
    vec3 H = uLightDir + view / normalize(uLightDir + view);
    

    float hdotn = max(0.0, dot(H, normal));
    float hdotnpow = pow(hdotn, shininess);

    vec3 specular = ((shininess + 2) / 8) * materialSpecular * uSunColor * hdotnpow;

    oColor =  (am + dif * nDotL + specular  ) * v2fColor * texture(uTexture, v2fTexCoord).rgb;

}