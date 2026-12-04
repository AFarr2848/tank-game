#version 300 es
precision highp float;
out vec4 FragColor;
in vec2 TexCoords;

uniform sampler2D screenTex;
uniform sampler2D lightingTex;
uniform float resolution;

const int baseInterval = 2;


void main() {
  ivec2 size = textureSize(lightingTex, 0);
  ivec2 P = size / baseInterval;

  vec2 screenSize = vec2(textureSize(screenTex, 0));
  vec2 p = TexCoords * screenSize;
  vec2 f = clamp(p * resolution / float(baseInterval) - 0.5,
                 vec2(0.0), vec2(P - 1));

  vec3 light = vec3(0.0);
  for (int y = 0; y < baseInterval; y++)
    for (int x = 0; x < baseInterval; x++) {
      vec2 t = vec2(ivec2(x, y) * P) + f + 0.5;
      light += texture(lightingTex, t / vec2(size)).rgb;
    }
  light /= float(baseInterval * baseInterval);

  ivec2 px = clamp(ivec2(floor(p)), ivec2(0), ivec2(screenSize) - 1);
  FragColor = vec4(texelFetch(screenTex, px, 0).rgb * light, 1.0);
}

