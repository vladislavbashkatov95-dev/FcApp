#version 130
in vec4 aPosition;
in vec4 aColor;
in vec4 aTexCoord;

uniform mat4 uMVP;
uniform vec2 uMouse;
uniform vec4 uColor;
uniform float uTime;

out vec2 fTexCoord;
out vec2 fMouse;
out vec4 fColor;
out vec4 fColorU;
out float fTime;

void main(){
 fMouse = uMouse;
 fTexCoord = aTexCoord.xy;
 fColor = aColor;
 fColorU = uColor;
 fTime = uTime;
 gl_Position = uMVP * vec4( aPosition.xy, 0, 1);
}