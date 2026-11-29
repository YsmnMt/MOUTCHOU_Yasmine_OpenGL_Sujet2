#version 330 core

in vec2 UV;
in vec3 normal;
in vec3 lightDirection;
in vec3 camDirection;

uniform sampler2D myTextureSampler;
uniform vec3 lightColor;
uniform float lightPower;
uniform vec3 ambiantLight;
uniform vec3 objectColor;

uniform sampler2D textureNuit;
uniform float intensiteNuit;

uniform vec3 couleurBrouillard;

out vec3 color;

void main(){
  vec3 MaterialDiffuseColor = texture(myTextureSampler,UV).rgb * objectColor;
  float distance = length( lightDirection );
  vec3 n = normalize( normal );
  vec3 l = normalize( lightDirection );
  float cosTheta = clamp(dot(n,l),0.0,1.0);

  vec3 E = normalize(camDirection);
  vec3 R = reflect(-l,n);

  float cosAlpha = clamp( dot( E,R ), 0.0,1.0);

  color = MaterialDiffuseColor *(ambiantLight + lightColor * lightPower * (cosTheta + pow(cosAlpha,60.0)) / (distance*distance));

  vec3 lumieres = max(texture(textureNuit, UV).rgb - 0.1, 0.0); //on retire le fond de la carte en gardant seulement les villes
  color += lumieres * 2.0 * vec3(1.0, 0.85, 0.6) * intensiteNuit; //lumières plus fortes

  float distanceCamera = length(camDirection); //distance entre ce point et la caméra de la scène
  float brouillard = clamp((distanceCamera - 150.0) / (600.0 - 150.0), 0.0, 1.0); //pas de brouillard avant 150, total à partir de 600
  color = mix(color, couleurBrouillard, brouillard);
}
