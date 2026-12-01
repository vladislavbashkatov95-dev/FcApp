#version 130
//in vec4 gl_FragCoord;
in vec2 fTexCoord;
in vec4 fColor;
in vec4 fColorU;
in vec2 fMouse;
in float fTime;
uniform sampler2D sTexture;

const float smoothing = 1.0 / 16.0;

#define OUTLINE_MAX_VALUE0 1
#define OUTLINE_MAX_VALUE1 0.5
#define OUTLINE_MIN_VALUE0 0.5
#define OUTLINE_MIN_VALUE1 0.5
#define OUTLINE_COLOR      0.1
#define OUTER_GLOW_COLOR   vec3(0.5, 0.5, 0.5)
#define GLOW_UV_OFFSET     vec2(-0.001, 0.001)

vec4 lerp(vec4 a, vec4 b, float w)
{
  return a + w * (b - a);
}

vec4 fMouseColor()
{
  return vec4(smoothstep(1, 5, length(gl_FragCoord.xy - fMouse)));
}



void main(){

   vec4 mColor0, mColor1, mColor;
   float mAlpha = texture(sTexture, fTexCoord).a;
   float mWidth = fwidth(mAlpha);

   //mColor0 = vec4(fColor.rgb, step(0.5, mAlpha));
    
   mColor0 = vec4(fColor.rgb, smoothstep(0.5 - smoothing, 0.5 + smoothing, mAlpha));
   mColor1 = fColor;

   mColor = 2 * mix(mColor0, mColor1, 0.5);
   //mColor = lerp(mColor, fMouseColor(), 0.5);

   gl_FragColor = mColor * fColorU;

}
