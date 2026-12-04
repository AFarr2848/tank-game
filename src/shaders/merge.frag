#version 300 es
precision highp float;
#define PI 3.14159265359

struct MergeInfo {
  int cascadeLevel;
  float linearInterval;
  float rayInterval;
  vec2 screenSize;
  float resolution;
};

struct RayEndpointInfo {
  vec2 endpoint;
  int rayNum;
};

uniform sampler2D highCascade;
uniform sampler2D lowCascade;
uniform MergeInfo mergeInfo;

out vec4 FragColor;

RayEndpointInfo getLowerEndpoint();

vec4 sampleHigher(ivec2 dirH, vec2 f, ivec2 Ph, vec2 texSize) {
  f = clamp(f, vec2(0.0), vec2(Ph - 1));     
  vec2 t = vec2(dirH * Ph) + f + 0.5;       
  return texture(highCascade, t / texSize);
}

void main() {
  ivec2 frag = ivec2(gl_FragCoord.xy);
  vec4 low = texelFetch(lowCascade, frag, 0);
  if (low.a == 0.0) { FragColor = low; return; }

  ivec2 size = textureSize(lowCascade, 0);
  int Li = int(mergeInfo.linearInterval);
  int Hi = Li * 2;
  ivec2 Pl = size / Li;
  ivec2 Ph = size / Hi;

  ivec2 dirL  = frag / Pl;
  ivec2 probe = frag - dirL * Pl;
  int rayNum  = dirL.x + Li * dirL.y;

  vec2 f = (vec2(probe) + 0.5) * 0.5 - 0.5;

  vec4 high = vec4(0.0);
  for (int k = 0; k < 4; k++) {
    int r = rayNum * 4 + k;
    high += sampleHigher(ivec2(r % Hi, r / Hi), f, Ph, vec2(size));
  }
  high *= 0.25;

  FragColor = vec4(low.rgb + low.a * high.rgb, low.a * high.a);
}

