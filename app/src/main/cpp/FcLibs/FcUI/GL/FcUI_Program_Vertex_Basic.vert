#version 430
in vec2 aPosition;
in vec2 aTexCoord;
uniform mat4 uMVP;
out mat4 fMVP;
out vec2 fTexCoord;
void main(){
 fMVP = uMVP;
 fTexCoord = aTexCoord;
 gl_Position = vec4(aPosition, 0, 1);
}