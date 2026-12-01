
//#include "FcUI.h"
const char* pFcUI_Program_Vertex_Basic =
GLSL(
	precision mediump float;
	precision mediump int;

	in vec4 aPosition;
	in vec4 aColor;
	in vec4 aTexCoord;

	uniform mat4 uMVP;

	out vec2 vTexCoord;
	out vec4 vColor;
	out vec4 vColorU;

	void main() {
		vTexCoord = aTexCoord.xy;
		vColor = aColor;
		vColorU = aColor; 
		gl_Position = uMVP * vec4(aPosition.xy, 0, 1);
	}
);

const char* pFcUI_Program_Fragment_Basic =
GLSL(
	precision mediump float;
	precision mediump int;

	in vec2 vTexCoord;
	in vec4 vColor;
	in vec4 vColorU;

	uniform sampler2D sTexture;
	out vec4 FragColor;

	void main() {
		FragColor = texture(sTexture, vTexCoord) * vColor * vColorU;
	}
);

const char* pFcUI_Program_Vertex_Graphics0 =
GLSL(
	precision mediump float;
	precision mediump int;

	in vec4 aPosition;
	in vec4 aColor;
	in vec4 aTexCoord;

	uniform mat4 uMVP;
	uniform vec2 uMouse;
	uniform vec4 uColor;
	uniform float uTime;
    uniform float uIsPressed;     

	out vec2 fTexCoord;
	out vec2 fMouse;
	out vec4 fColor;
	out vec4 fColorSelectU;
	out float fTime;
	out float isPressed;

	void main() {
        
		fMouse = uMouse;
		fTexCoord = aTexCoord.xy;
		fColor = aColor;
		fColorSelectU = uColor;
		fTime = uTime;
        isPressed = uIsPressed;
		gl_Position = uMVP * vec4(aPosition.xy, 0, 1);
	}
);


const char* pFcUI_Program_Fragment_Graphics0 =
GLSL(
precision mediump float;
precision mediump int;

in vec2 fTexCoord;
in vec4 fColor;
in vec4 fColorSelectU;
in vec2 fMouse;
in float fTime;
in float isPressed;

uniform sampler2D sTexture[2];
//uniform sampler2D sGraphDataTexture;

out vec4 FragColor;

vec4  graphLine(vec4 baseColor) {
	vec2 uv = fTexCoord;
	float targetY = texture(sTexture[1], vec2(uv.x, 0.5)).r;
	float distToGraph = abs(uv.y - targetY);
	float dy = fwidth(uv.y);
	float dx = fwidth(uv.x);
	float thickness = dy * 2.0 + dx * 2.0;
	float graphMask = smoothstep(thickness, thickness - dy, distToGraph);

	float fillMask = smoothstep(targetY + dy, targetY, uv.y) * 0.15;

	vec2 gridVec = abs(fract(uv * 100.0 - 0.5) - 0.5) / (fwidth(uv) * 100.0);
	float gridLine = min(gridVec.x, gridVec.y);
	float gridMask = smoothstep(1.0, 0.0, gridLine) * 0.1;

	vec4 gridColor = vec4(0.4, 0.4, 0.5, 1.0);
	vec4 lineColor = vec4(0.0, 0.7, 1.0, 1.0);
	vec4 fillColor = vec4(0.0, 0.7, 1.0, 1.0);

	vec4 finalColor = baseColor;
	finalColor = mix(finalColor, gridColor, gridMask);
	finalColor = mix(finalColor, fillColor, fillMask);
	finalColor = mix(finalColor, lineColor, graphMask);

	return finalColor;
}

void main() {
	if (fColor.a == 0.0) {
		float dist = texture(sTexture[0], fTexCoord).a;
		float alpha = smoothstep(0.5 - fwidth(dist), 0.5 + fwidth(dist), dist);
		FragColor = vec4(fColor.rgb, alpha);
		return;
	}

	vec4 baseColor = fColor;

	if (fColorSelectU.a != 0.0) {
		baseColor = vec4(fColorSelectU.rgb, fColorSelectU.a * fColor.a);
	}
	if (isPressed > 0.5) {
		baseColor.rgb *= 0.85;
	}
	FragColor = graphLine(baseColor);
}
);


const char* pFcUI_Program_Fragment_Graphics_msdf0 =
GLSL(
	precision mediump float;
precision mediump int;

in vec2 fTexCoord;
in vec4 fColor;
in vec4 fColorSelectU;
in vec2 fMouse;
in float fTime;
in float isPressed;

uniform sampler2D sTexture;
out vec4 FragColor;

float median(float r, float g, float b) {
	return max(min(r, g), min(max(r, g), b));
}

void main() {
	vec3 msdfSample = texture(sTexture, fTexCoord).rgb;

	float dist = median(msdfSample.r, msdfSample.g, msdfSample.b);

	float mWidth = max(fwidth(dist), 0.001 + 0.0001 * sin(fTime));
	float alpha = smoothstep(0.5 - mWidth, 0.5 + mWidth, dist);

	if (fColor.a == 0.0) {
		vec3 textColor = fColor.rgb;

		FragColor = vec4(textColor, alpha);
		return;
	}

	vec4 baseColor = fColor;

	if (fColorSelectU.a != 0.0) {
		baseColor = vec4(fColorSelectU.rgb, fColorSelectU.a * fColor.a);
	}

	if (isPressed > 0.5) {
		baseColor.rgb *= 0.85;
	}
	FragColor = vec4(baseColor.rgb, baseColor.a * alpha);
}
);



const char* pFcUI_Program_Vertex[] = {
	pFcUI_Program_Vertex_Basic,
	pFcUI_Program_Vertex_Graphics0,
	NULL
};

const char* pFcUI_Program_Fragment[] = {
	pFcUI_Program_Fragment_Basic,
	pFcUI_Program_Fragment_Graphics0,
	NULL
};