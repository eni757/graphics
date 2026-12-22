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

layout (location = 12) uniform float numOfLights;

layout (location = 13) uniform vec3 lightColor[6];
layout (location = 19) uniform vec3 lightPosition[6];

layout (binding = 0) uniform sampler2D uTexture;





void main()
{ 

    vec3 normal = normalize(v2fNormal);
    vec3 view = normalize( camera - v2fPosition);
    vec3 L = normalize(uLightDir);
    vec3 H = normalize(L + view);
    
    float nDotL = max(0.0, dot(normal, L));
    float hdotn = max(0.0, dot(H, normal));
    float hdotnpow = 0;
    
    if (shininess > 0 && hdotn > 00) {
        hdotnpow = pow(hdotn, shininess);
    }


    vec3 am = uSceneAmbient * materialAmbient;
    vec3 dif = uSunColor * materialDiffuse / pi * nDotL;
    vec3 specular = ((shininess + 2.0) / (8.0)) * materialSpecular * uSunColor * hdotnpow;
   
    vec3 result = (((am + dif ) * texture(uTexture, v2fTexCoord).rgb) + specular);

    for (int i = 0; i < numOfLights; i++) {
        L = normalize(lightPosition[i] - v2fPosition);
        nDotL = max(0.0, dot(normal, L));
        H = normalize(L + view);
        hdotn = max(0.0, dot(H, normal));
        hdotnpow = 0;
        if (shininess > 0 && hdotn > 00) {
            hdotnpow = pow(hdotn, shininess);
        }

        float distance = length(lightPosition[i] - v2fPosition);

        if (distance <= 0) {
            distance = 1;
        }
        float inverse = 1/ (distance * distance);

       
        am = uSceneAmbient * materialAmbient;
        dif = lightColor[i] * materialDiffuse / pi * nDotL ;
        specular = ((shininess + 2.0) / (8.0)) * materialSpecular * lightColor[i] * hdotnpow ;

        result += (((dif) * texture(uTexture, v2fTexCoord).rgb) + specular) * inverse;
    }



    oColor = result;

}