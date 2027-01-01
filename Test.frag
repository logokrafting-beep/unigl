#version 330 core
uniform vec2 uResolution;
uniform float uTime;

out vec4 FragColor;

void main() {
  float r = gl_FragCoord.x / uResolution.x;
  float g = gl_FragCoord.y / uResolution.y;
  float b = 1.0 - gl_FragCoord.x / uResolution.x;
  
  float t1 = sin(uTime + 3.141592) * 0.5 + 0.5;
  float t2 = sin(sin(uTime) + cos(uTime)) * 0.5 + 0.5;
  float t3 = sin(uTime) * 0.5 + 0.5;
  
  r *= t1;
  g *= t2;
  b *= t3;
  
  FragColor = vec4(r, g, b, 1.0);
}