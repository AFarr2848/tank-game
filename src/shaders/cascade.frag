#version 300 es
precision highp float;
#define PI 3.14159265359

struct PointLight {
  vec2 pos;
  float radius;
  vec3 color;
};

struct CascadeInfo {
  int cascadeLevel;
  float linearInterval;
  float rayInterval;
  int mazeSize;
  vec2 screenSize;
  int numLights;
  float resolution;
};

uniform sampler2D mazeDistTex;
uniform CascadeInfo cascadeInfo;
layout(std140) uniform LightBlock {
  PointLight lights[64];
};

out vec4 FragColor;

vec4 castRay(vec2 startPos, float angle, float minLength, float maxLength, float mazeDist, bool hitWall);
float castMaze(vec2 start, vec2 dir, float maxLen);
vec4 intersectCircleLight(vec2 startPos, float rayAngle, float halfWidth,
                          float minLength, float maxLength, float wallDist,
                          float bandIn, float bandOut, PointLight light);
vec2 toUV(vec2 coord);
void decodeTexel(ivec2 texel, ivec2 texSize, int Li,
                 out ivec2 probe, out int rayNum);

void main() {

  ivec2 texel = ivec2(gl_FragCoord.xy);
  int linearInterval = int(cascadeInfo.linearInterval);

  ivec2 probe; int rayNum;
  decodeTexel(texel, textureSize(mazeDistTex, 0), linearInterval, probe, rayNum);

  float rayAngle   = (float(rayNum) + 0.5) * cascadeInfo.rayInterval;
  vec2 probeCenter = (vec2(probe) + 0.5) * cascadeInfo.linearInterval / cascadeInfo.resolution;
  int intervalInt = int(linearInterval);

  float minLength = (cascadeInfo.cascadeLevel == 0) ? 0.0 : pow(4.0, float(cascadeInfo.cascadeLevel)) * (1.0 / cascadeInfo.resolution);
  float maxLength = pow(4.0, float(cascadeInfo.cascadeLevel + 1)) * (1.0 / cascadeInfo.resolution);

  float mazeT = texelFetch(mazeDistTex, texel, 0).r;
  bool hitWall = mazeT < 0.999;
  float mazeDist = hitWall ? mazeT * maxLength : maxLength;


  //FragColor = vec4(vec3(mazeDist / maxLength), 1.0);
  FragColor = vec4(castRay(probeCenter, rayAngle, minLength, maxLength, mazeDist, hitWall).rgba);
  return;
}


vec4 intersectCircleLight(vec2 startPos, float rayAngle, float halfWidth,
                          float minLength, float maxLength, float wallDist,
                          float bandIn, float bandOut, PointLight light) {
  vec4 none = vec4(0.0, 0.0, 0.0, 1.0);
  vec2 lightPos = (light.pos * 0.5 + 0.5) * cascadeInfo.screenSize;
  float R = light.radius * cascadeInfo.screenSize.x * 0.5;
  vec2 toC = lightPos - startPos;
  float d = length(toC);

  bool c0 = (minLength == 0.0);
  if (!c0 && d <= R) return none;

  float s = cascadeInfo.linearInterval / cascadeInfo.resolution;
  vec4 inside = vec4(light.color, 0.0);
  if (c0 && d <= R - s) return inside;

  float dOut = max(d, R + 1e-3);
  float nearDist = dOut - R;
  float lo = c0 ? 0.0 : minLength - bandIn;
  if (nearDist < lo || nearDist >= maxLength || nearDist >= wallDist)
    return none;

  float w = 1.0;
  if (!c0) w *= smoothstep(minLength - bandIn, minLength, nearDist);
  w *= 1.0 - smoothstep(maxLength - bandOut, maxLength, nearDist);

  vec2 dir = d > 1e-4 ? toC : vec2(1.0, 0.0);
  float halfAng = asin(R / dOut);
  float delta = abs(mod(atan(dir.y, dir.x) - rayAngle + PI, 2.0 * PI) - PI);
  float overlap = max(0.0, min(halfWidth, delta + halfAng) - max(-halfWidth, delta - halfAng));
  float coverage = clamp(overlap / (2.0 * halfWidth), 0.0, 1.0) * w;
  vec4 outside = vec4(light.color * coverage, 1.0 - coverage);

  return c0 ? mix(inside, outside, smoothstep(R - s, R + s, d)) : outside;
}

vec4 castRay(vec2 startPos, float angle, float minLength, float maxLength, float mazeDist, bool hitWall) {
  vec2 rayDir = vec2(cos(angle), sin(angle));

  vec3 raySum = vec3(0.0);
  float transmittance = 1.0;
  float bandIn  = cascadeInfo.linearInterval / cascadeInfo.resolution * 2.0;       
  //float bandIn = 0.7 * minLength;
  //float bandOut = 0.7 * maxLength;
  float bandOut = 2.0 * cascadeInfo.linearInterval / cascadeInfo.resolution * 2.0;
  for (int i = 0; i < 64; i++) {
    if (i >= cascadeInfo.numLights) break;

    vec4 hit = intersectCircleLight(startPos, angle, cascadeInfo.rayInterval * 0.5,
                                minLength, maxLength, mazeDist,
                                bandIn, bandOut, lights[i]);
    raySum += transmittance * hit.rgb;
    transmittance *= hit.a;
  }
  if (hitWall)
    transmittance = 0.0;
  return vec4(raySum, transmittance);
}

vec2 toUV(vec2 coord) {
  return coord / cascadeInfo.screenSize;
}


void decodeTexel(ivec2 texel, ivec2 texSize, int Li,
                 out ivec2 probe, out int rayNum) {
  ivec2 P   = texSize / Li;     
  ivec2 dir = texel / P;         
  probe     = texel - dir * P;  
  rayNum    = dir.x + Li * dir.y;
}

