#version 430
in vec4 gl_FragCoord;
in vec2 fTexCoord;
in mat4 fMVP;
uniform sampler2D sTexture;
out vec4 FragColor;
void main(){
   FragColor.xyzw = texture(sTexture, fTexCoord).xyzw;
   FragColor.xyzw += vec4(0.0, 0.0, 0.0, 1);
}