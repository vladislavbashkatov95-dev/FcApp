#ifndef _FCGAME_WATER_H_
#define _FCGAME_WATER_H_

static const char* FcGame_Water_vertex = GLSL(
    in vec3 aPosition;
    in vec2 aTexCoord;
    in vec3 aNormCoord;
    uniform mat4 mMVP;
    uniform float iTime;
    out vec3 fPosition;
    out vec2 fTexCoord;
    out vec3 fNormal;

    const vec2 waveDirections[3] = vec2[](
        vec2(1.0, 0.0),
        vec2(0.707, 0.707),
        vec2(-0.707, 0.707)
    );

    const vec3 waveParams[3] = vec3[](
        vec3(0.08, 0.3, 1.0),
        vec3(0.12, 0.2, 1.3),
        vec3(0.06, 0.15, 0.8)
    );

    const float cosFactor = 0.3;

    vec3 calculateDisplacement(vec3 position, float time) {
        vec3 totalDisplacement = vec3(0.0);
        float timeFactor = time * 0.05;

        for(int i = 0; i < 3; i++) {
            vec2 dir = waveDirections[i];
            vec3 params = waveParams[i];

            float wavePos = position.x * dir.x + position.z * dir.y;
            float phase = params.x * wavePos + params.z * timeFactor;

            float wave = params.y * sin(phase);
            totalDisplacement.y += wave;
            totalDisplacement.x += params.y * dir.x * cos(phase) * cosFactor;
            totalDisplacement.z += params.y * dir.y * cos(phase) * cosFactor;
        }
        return totalDisplacement;
    }

    vec3 calculateNormal(vec3 position, float time) {
        float eps = 0.01;
        vec3 disp = calculateDisplacement(position, time);

        vec3 posX = position + vec3(eps, 0.0, 0.0);
        vec3 dispX = calculateDisplacement(posX, time);
        float dx = (dispX.y - disp.y) / eps;

        vec3 posZ = position + vec3(0.0, 0.0, eps);
        vec3 dispZ = calculateDisplacement(posZ, time);
        float dz = (dispZ.y - disp.y) / eps;

        return vec3(-dx, 1.0, -dz); // Нормализация перенесена в фрагментный шейдер
    }

    void main() {
        vec3 displacement = calculateDisplacement(aPosition, iTime);
        vec3 displacedPos = aPosition + displacement;

        fPosition = displacedPos;
        fTexCoord = aTexCoord;
        fNormal = calculateNormal(aPosition, iTime); // Без нормализации здесь

        gl_Position = mMVP * vec4(displacedPos, 1.0);
    }
);
static const char* FcGame_Water_fragment = GLSL(
    out vec4 FragColor;

    in vec3 fPosition;
    in vec2 fTexCoord;
    in vec3 fNormal;

    uniform sampler2D mTexture;
    uniform vec3 mCameraPosition;

    const vec3 waterColor = vec3(0.0, 0.3, 0.6);
    const vec3 shallowColorBase = vec3(0.2, 0.6, 0.8);
    const vec3 skyColor = vec3(0.4, 0.7, 1.0);
    const vec3 sunDir = normalize(vec3(1.0, 0.7, 0.3));

    float fresnelReflectance(vec3 viewDir, vec3 normal, float fresnelPower) {
        return pow(1.0 - max(dot(viewDir, normal), 0.0), fresnelPower);
    }

    void main() {
        vec3 normal = normalize(fNormal);
        vec3 viewDir = normalize(mCameraPosition - fPosition);

        float fresnel = fresnelReflectance(viewDir, normal, 5.0);

        float depth = 1.0 - clamp(fPosition.y * 0.05 + 0.5, 0.0, 1.0);
        vec3 shallowColor = mix(shallowColorBase, waterColor, depth);

        float diffuse = max(dot(normal, sunDir), 0.0);
        vec3 reflectDir = reflect(-sunDir, normal);
        float specular = pow(max(dot(viewDir, reflectDir), 0.0), 32.0) * 0.5;

        vec3 reflection = mix(skyColor, vec3(1.0), fresnel);
        vec3 refraction = shallowColor * (1.0 - fresnel * 0.7);

        vec3 finalColor = refraction + reflection * fresnel + vec3(diffuse * 0.3) + vec3(specular);

        FragColor = vec4(finalColor, 0.8);
    }
);


typedef struct _FcGame_Water_t {

	const FcPlatform_GL_t*	mPlatform;
	FcGame_Program_t        mProgram;
	FcGame_Mesh_t*			mTerrain;
	GLint					mMVP_ID;
	GLint					mTime_ID;
	GLint					mCameraPosition_ID;


}FcGame_Water_t;


FCDEF FcError_t FcGame_Water(const FcPlatform_GL_t* pPlatform, FcGame_Water_t* pWater);
FCDEF void FcGame_Water_draw(FcGame_Water_t* pWater, FcUI_Camera_t* pCamera);
FCDEF FcError_t FcGame_Water_free(FcGame_Water_t* pWater);

FCDEF FcError_t FcGame_Water(const FcPlatform_GL_t* pPlatform, FcGame_Water_t* pWater) {
	FcError_t mError = FCERROR_NOERROR;
	FCLIBSSAFECALL(mError, pWater, FCERROR_INVALID_ARGUMENT);
	FCLIBSSAFECALLF(mError, FcGame_Program(pPlatform, &pWater->mProgram, FcGame_Water_vertex, NULL, NULL, FcGame_Water_fragment, NULL));
	FCLIBSSAFECALLF(mError, FcGame_Mesh_plane(&pWater->mTerrain, 50, 50, 10, 10));
	FCLIBSSAFECALLF(mError, FcGame_Mesh_GL(pPlatform, &pWater->mProgram.mProgram, &pWater->mTerrain));


	pWater->mMVP_ID = FcGame_Program_getUniformLocation(&pWater->mProgram, "mMVP");
	pWater->mTime_ID = FcGame_Program_getUniformLocation(&pWater->mProgram, "iTime");
	pWater->mCameraPosition_ID = FcGame_Program_getUniformLocation(&pWater->mProgram, "mCameraPosition");

	pWater->mPlatform = pPlatform;
gError:
	return mError;
}

FCDEF void FcGame_Water_draw(FcGame_Water_t* pWater, FcUI_Camera_t* pCamera) {
	const FcPlatform_GL_t* pPlatform_GL = pWater->mPlatform;
	FcGame_Program_bind(&pWater->mProgram);
	glUniformMatrix4fv(pWater->mMVP_ID, 1, GL_FALSE, FcUI_Camera_GetMVP(pCamera).ml);
	{
		//time_t rawtime;
		//time(&rawtime);
		//struct tm* timeinfo = localtime(&rawtime);
		//double secondsOfDay = (timeinfo->tm_hour * 3600.0 + timeinfo->tm_min * 60.0 + timeinfo->tm_sec);
		//float iTime = (float)(secondsOfDay / (24 * 3600) * 2.0 * M_PI);

		float iTime = 8 * (float)clock() / CLOCKS_PER_SEC;
		glUniform1fv(pWater->mTime_ID, 1, &iTime);
	}
	glUniform3fv(pWater->mCameraPosition_ID, 1, (GLfloat*)&pCamera->mPosition);
	FcGame_Program_draw(&pWater->mProgram, pWater->mTerrain);

}

FCDEF FcError_t FcGame_Water_free(FcGame_Water_t* pWater) {
	FcError_t mError = FCERROR_NOERROR;
	FCLIBSSAFECALL(mError, pWater, FCERROR_INVALID_ARGUMENT);
	FcGame_Program_free(&pWater->mProgram);
	FCLIBSSAFECALLF(mError, FcGame_Mesh_GL_free_pM(&pWater->mTerrain));

gError:
	return mError;
}


#endif //_FCGAME_WATER_H_