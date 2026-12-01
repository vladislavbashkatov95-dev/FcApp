#ifndef _FCGAME_SKYBOX_H_
#define _FCGAME_SKYBOX_H_

static const char* FcGame_Skybox_vertex = GLSL(
    precision highp float;
precision mediump int;

in vec3 aPosition;

uniform mat4 mMVP;
uniform float iTime;

out vec3 fFragPosition;
out vec3 fSun;

void main() {
    fFragPosition = aPosition;
    gl_Position = mMVP * vec4(aPosition, 1.0);
    fSun = vec3(0.0, sin(iTime * 0.05), cos(iTime * 0.05));
}
);
static const char* FcGame_Skybox_fragment = GLSL(
    precision highp float;
precision mediump int;

out vec4 FragColor;

in vec3 fFragPosition;
in vec3 fSun;

uniform float iTime;
uniform float uStarDensity;

const float TWINKLE_STRENGTH = 0.7;
const float MOON_BRIGHTNESS = 5.0;
const float SUN_BRIGHTNESS = 1.0;

float hash(float n) {
    return fract(sin(n * 43758.5453123) * 27491.321);
}

vec2 hash2d(vec2 p) {
    p = vec2(dot(p, vec2(127.1, 311.7)), dot(p, vec2(269.5, 183.3)));
    return fract(sin(p) * 43758.5453123);
}

void main() {
    vec3 worldPos = normalize(fFragPosition);
    vec3 sunDir = normalize(fSun);
    float sunElev = sunDir.y;
    float viewDotSun = dot(worldPos, sunDir);
    float up = max(worldPos.y, 0.0);

    vec3 skyColor;

    if (sunElev < -0.1) {
        skyColor = mix(vec3(0.005, 0.008, 0.02), vec3(0.01, 0.02, 0.05), pow(up, 0.5));
    }
    else if (sunElev < 0.1) {
        float t = smoothstep(-0.1, 0.1, sunElev);
        vec3 horizon = mix(vec3(0.005, 0.008, 0.02), vec3(0.8, 0.35, 0.15), t);
        skyColor = mix(horizon, vec3(0.4, 0.6, 0.8), pow(up, 0.5));
    }
    else {
        skyColor = mix(vec3(0.6, 0.8, 1.0), vec3(0.2, 0.4, 0.8), pow(up, 0.5));
    }

    float scatter = pow(1.0 - up, 4.0);
    skyColor += vec3(0.1, 0.2, 0.4) * scatter * max(sunElev + 0.2, 0.0);

    vec3 sunCol = mix(vec3(1.0, 0.5, 0.2), vec3(1.0, 1.0, 0.9), smoothstep(-0.1, 0.2, sunElev));
    float sunDisk = smoothstep(0.992, 0.995, viewDotSun);
    float sunGlow = smoothstep(0.88, 0.995, viewDotSun);
    vec3 sun = sunCol * SUN_BRIGHTNESS * (sunDisk + 0.4 * sunGlow);

    vec3 starResult = vec3(0.0);

    if (sunElev < 0.0 && worldPos.y > 0.001) {
        float angle = iTime * 0.005; 
        mat2 rot = mat2(cos(angle), -sin(angle), sin(angle), cos(angle));

        vec2 sphereCoords = vec2(atan(worldPos.x, worldPos.z), acos(worldPos.y));
        sphereCoords.x = sphereCoords.x / 3.14159;

        sphereCoords = rot * sphereCoords;

        for (int layer = 0; layer < 2; layer++) {
            float scale = (layer == 0) ? 60.0 : 35.0;
            vec2 p = sphereCoords * scale;
            vec2 i = floor(p);
            vec2 f = fract(p);

            for (int y = -1; y <= 1; y++) {
                for (int x = -1; x <= 1; x++) {
                    vec2 neighbor = vec2(float(x), float(y));
                    vec2 cell = i + neighbor;
                    vec2 randVec = hash2d(cell);

                    vec2 starOffset = 0.1 + 0.8 * randVec;
                    vec2 r = neighbor + starOffset - f;

                    float dist = length(r);

                    float starRand = hash(cell.x * 13.0 + cell.y * 37.0);

                    float baseSize = (layer == 0) ? 0.008 : 0.025;
                    float starSize = baseSize * pow(starRand, 4.0) * clamp(uStarDensity, 0.1, 5.0);

                    if (dist < starSize) {
                        float intensity = smoothstep(starSize, 0.0, dist);
                        intensity = pow(intensity, 2.0);

                        float atmosphericTurbulence = mix(3.0, 1.0, up);
                        float twinkleSpeed = iTime * (1.5 + starRand * 2.0);
                        float twinkle = sin(twinkleSpeed + cell.x * 11.5 + cell.y * 7.3);
                        twinkle = mix(1.0 - TWINKLE_STRENGTH, 1.0 + TWINKLE_STRENGTH, 0.5 + 0.5 * twinkle * atmosphericTurbulence);

                        vec3 starColor = vec3(1.0);
                        if (starRand < 0.25) {
                            starColor = vec3(0.75, 0.85, 1.0);
                        }
                        else if (starRand < 0.5) {
                            starColor = vec3(1.0, 0.95, 0.8);  
                        }
                        else if (starRand < 0.65) {
                            starColor = vec3(1.0, 0.75, 0.7); 
                        }

                        float dawnFade = smoothstep(0.0, -0.2, sunElev);
                        float horizonFade = smoothstep(0.0, 0.15, worldPos.y);

                        starResult += starColor * intensity * twinkle * dawnFade * horizonFade;
                    }
                }
            }
        }
    }

    vec3 finalMoonColor = vec3(0.0);
    vec3 moonDir = -sunDir;
    float moonDot = dot(worldPos, moonDir);
    float moonDisk = smoothstep(0.995, 0.997, moonDot);

    if (moonDisk > 0.0) {
        vec3 moonBaseColor = vec3(0.8, 0.82, 0.85);

        vec3 localNormal = normalize(worldPos - moonDir * moonDot + moonDir * 0.1);
        float lighting = max(dot(localNormal, -sunDir), 0.0);

        float phase = smoothstep(0.0, 0.1, lighting);
        vec3 litColor = moonBaseColor * (lighting * 0.9 + 0.1);
        vec3 darkColor = moonBaseColor * 0.05;
        vec3 surfaceColor = mix(darkColor, litColor, phase);

        float flicker = 1.0 + 0.02 * sin(iTime * 4.0 + worldPos.x * 50.0);
        float dayFade = mix(0.4, 1.0, smoothstep(-0.2, 0.2, -sunElev));

        finalMoonColor = surfaceColor * MOON_BRIGHTNESS * moonDisk * flicker * dayFade;
        finalMoonColor = clamp(finalMoonColor, 0.0, 1.0);
    }

    float moonGlow = smoothstep(0.95, 0.998, moonDot);
    float glowDayFade = mix(0.1, 0.3, smoothstep(-0.1, 0.2, -sunElev));
    finalMoonColor += vec3(0.2, 0.25, 0.3) * moonGlow * glowDayFade;

    vec3 color = skyColor + sun + finalMoonColor + starResult;

    color = pow(color, vec3(0.8));
    color = clamp(color, 0.0, 1.0);

    FragColor = vec4(color, 1.0);
}
);



typedef struct FcGame_Skybox_t {
    FcWindow_t		*mWindow;
	FcGL_Program_t          mProgram;
	FcGame_Mesh_t			*mSphere;
	GLint					mMVP_ID;
	GLint					mTime_ID;
	GLint                   mStarDensity_ID;
	GLint					mCameraPosition_ID;
}FcGame_Skybox_t;

FCDEF FcError_t FcGame_Skybox(FcWindow_t		*mWindow, FcGame_Skybox_t* pSkybox);
FCDEF void FcGame_Skybox_draw(FcGame_Skybox_t* pSkybox, FcUI_Camera_t* pCamera, float starDensity);
FCDEF FcError_t FcGame_Skybox_free(FcGame_Skybox_t* pSkybox);



FCDEF FcError_t FcGame_Skybox(FcWindow_t		*mWindow, FcGame_Skybox_t* pSkybox) {
    const FcPlatform_GL_t *pPlatform;
	FcError_t mError = FCERROR_NOERROR;
	FCLIBSSAFECALL(mError, pSkybox, FCERROR_INVALID_ARGUMENT);
    pPlatform = FcWindow_getPlatform_GL(mWindow);
	FCLIBSSAFECALLF(mError, FcGL_Program(pPlatform, FcGame_Skybox_vertex, NULL, NULL, FcGame_Skybox_fragment, NULL, &pSkybox->mProgram));
	FCLIBSSAFECALLF(mError, FcGame_Mesh_sphere(&pSkybox->mSphere, 500, 10, 10));
	FCLIBSSAFECALLF(mError, FcGame_Mesh_GL(pPlatform, &pSkybox->mProgram, &pSkybox->mSphere));


	pSkybox->mMVP_ID = FcGL_Program_getUniformLocation(pPlatform , &pSkybox->mProgram, "mMVP");
	pSkybox->mCameraPosition_ID = FcGL_Program_getUniformLocation(pPlatform, &pSkybox->mProgram, "mCameraPosition");
	pSkybox->mTime_ID = FcGL_Program_getUniformLocation(pPlatform, &pSkybox->mProgram, "iTime");
    pSkybox->mStarDensity_ID = FcGL_Program_getUniformLocation(pPlatform, &pSkybox->mProgram, "uStarDensity");

	pSkybox->mWindow = mWindow;
gError:
	return mError;
}

FCDEF void FcGame_Skybox_draw(FcGame_Skybox_t* pSkybox, FcUI_Camera_t* pCamera, float starDensity) {
	GLfloat mTmp;
	const FcPlatform_GL_t* pPlatform_GL = FcWindow_getPlatform_GL(pSkybox->mWindow);
	FcVec3f_t mTMP = pCamera->mPosition;
	pCamera->mPosition.m[0] = 0;
	pCamera->mPosition.m[1] = 0;
	pCamera->mPosition.m[2] = 0;
	FcGL_Program_bind(pPlatform_GL, &pSkybox->mProgram);
	glUniformMatrix4fv(pSkybox->mMVP_ID, 1, GL_FALSE, FcUI_Camera_GetMVP(pCamera).ml);
	{
		float iTime = (float)(FcWindow_getTimeSec(pSkybox->mWindow) / (24 * 3600) * 2.0 * M_PI);
		glUniform1fv(pSkybox->mTime_ID, 1, &iTime);
	}   
    glUniform1f(pSkybox->mStarDensity_ID, starDensity);
	glUniform3fv(pSkybox->mCameraPosition_ID, 1, &mTMP.m[0]);
	//FcGame_Program_setMVP(&pSkybox->mProgram, pCamera);

    FcGL_Buffer_Array_bind_v3(pPlatform_GL, &pSkybox->mSphere->mBuffer);
	glDrawArrays(pSkybox->mSphere->mDrawMode, 0, pSkybox->mSphere->mLength);

	pCamera->mPosition = mTMP;
}

FCDEF FcError_t FcGame_Skybox_free(FcGame_Skybox_t* pSkybox) {
    const FcPlatform_GL_t* pPlatform_GL;
	FcError_t mError = FCERROR_NOERROR;
	FCLIBSSAFECALL(mError, pSkybox, FCERROR_INVALID_ARGUMENT);
    pPlatform_GL = FcWindow_getPlatform_GL(pSkybox->mWindow);
	FcGL_Program_free(pPlatform_GL, &pSkybox->mProgram);
	FCLIBSSAFECALLF(mError, FcGame_Mesh_GL_free_pM(&pSkybox->mSphere));

gError:
	return mError;
}

#endif //_FCGAME_SKYBOX_H_