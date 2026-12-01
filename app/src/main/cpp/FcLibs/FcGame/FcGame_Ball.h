#ifndef _FCGAME_BALL_H_
#define _FCGAME_BALL_H_

typedef struct _FcGame_Ball2d_t {
	FcGame_Mesh_t* mBall;
	FcMatrix4x4f_t			mModelMatrix;
	FcMath_Circle_t			mCircle;
	GLint					mModel;
	FcGL_Program_t* mProgram;
	FcGame_GravityBody2d_t	mGravity;
}FcGame_Ball2d_t;

typedef struct _FcGame_Ball2d_collision_t {
	FcMath_Circle_t mCircle;
	FcVec2f_t mVel;
}FcGame_Ball2d_collision_t;

typedef struct _FcGame_Ball2d_worldSize_t {
	float mHeightBorder0;
	float mHeightBorder1;
	float mWidthBorder0;
	float mWidthBorder1;
}FcGame_Ball2d_worldSize_t;

FCDEF FcError_t FcGame_Ball2d(const FcPlatform_GL_t* pPlatform_GL, FcGame_Ball2d_t* pBall, FcGL_Program_t* pProgram, float radius, ptrdiff_t iStacks, ptrdiff_t iSlaces, FcVec2f_t position, float mass);
FCDEF void FcGame_Ball2d_collision(FcGame_Ball2d_t* pBall0, FcGame_Ball2d_t* pBall1);
FCDEF void FcGame_Ball2d_draw(GLint modelUniform, FcGame_Ball2d_t* pBall);
FCDEF void FcGame_Ball2d_GL_free(FcGame_Ball2d_t* pBall);

FCDEF FcError_t FcGame_Ball2d(const FcPlatform_GL_t* pPlatform_GL,
	FcGame_Ball2d_t* pBall,
	FcGL_Program_t* pProgram,
	float radius,
	ptrdiff_t iStacks,
	ptrdiff_t iSlaces,
	FcVec2f_t position,
	float mass
) {
	FcError_t mError = FCERROR_NOERROR;
	FCLIBSSAFECALL(mError, (pPlatform_GL && pBall && pProgram), FCERROR_INVALID_ARGUMENT);

	FCLIBSSAFECALLF(mError, FcGame_Mesh_sphere(&pBall->mBall, radius, iStacks, iSlaces));
	FCLIBSSAFECALLF(mError, FcGame_Mesh_GL(pPlatform_GL, pProgram, &pBall->mBall));
	pBall->mModelMatrix = FcMatrix4x4f_identity();
	pBall->mModelMatrix = FcMatrix4x4f_gl_translate(&pBall->mModelMatrix, FcVec4f(position.m[0], position.m[1], 10, 0));
	pBall->mCircle.mPosition = position;
	pBall->mCircle.mRadius = radius;
	pBall->mModel = FcGL_Program_getUniformLocation(pPlatform_GL, pProgram, "uModel");
	pBall->mProgram = pProgram;
	pBall->mGravity = FcGame_GravityBody2d(position, FcVec2f(0, 0), FcVec2f(0, 0), mass);
gError:
	return mError;
}

FCDEF void FcGame_Ball2d_draw(const FcPlatform_GL_t* pPlatform_GL, FcGame_Ball2d_t* pBall) {
	FcGL_Program_Uniform_bind_m4(pPlatform_GL, pBall->mProgram, pBall->mModel, &pBall->mModelMatrix.ml);
	FcGame_Mesh_draw_GL(&pBall->mBall);
}

FCDEF void FcGame_Ball2d_gravity(FcGame_Ball2d_t* pBall, FcGame_Ball2d_t* pBall1, float dt) {
	FcGame_GravityBody2d_t body = FcGame_GravityBody2d_gravity(pBall->mGravity, pBall1->mGravity, dt);
	pBall->mGravity = body;
}

//FCDEF void FcGame_Ball2d_update(FcGame_Ball2d_t* pBall, float dt) {
//	FcGame_GravityBody2d_update(&pBall->mGravity, dt);
//	pBall->mModelMatrix = FcMatrix4x4f_identity();
//	pBall->mModelMatrix = FcMatrix4x4f_gl_translate(&pBall->mModelMatrix, FcVec4f(pBall->mGravity.mPosition.m[0], pBall->mGravity.mPosition.m[1], 10, 0));
//}

FCDEF void FcGame_Ball2d_plane_collision(FcGame_Ball2d_t* pBall0, FcGame_Ball2d_t* pBall1) {
	FcVec4f_t mTMP;
	FcError_t mError = FCERROR_NOERROR;
	if (!pBall0 && !pBall1) goto gError;

	mTMP = FcMath_Collision_Circle_collideCoord_vec2x2(&pBall0->mCircle, &pBall1->mCircle);

gError:
	return;
}

FCDEF void FcGame_Ball2d_handleWallCollision(FcGame_Ball2d_worldSize_t pBorder, FcGame_Ball2d_collision_t* pBall) {
	 if (!pBall) return;

    float x = pBall->mCircle.mPosition.m[0];
    float y = pBall->mCircle.mPosition.m[1];
    float r = pBall->mCircle.mRadius;

    FcVec2f_t* vel = &pBall->mVel;
    bool collided = false;

    const float RESTITUTION = 0.7f;
    const float FRICTION = 0.3f;

    if (x - r < pBorder.mWidthBorder0) {
        float penetration = pBorder.mWidthBorder0 - (x - r);
        x = pBorder.mWidthBorder0 + r;  

        float dot = vel->m[0];  
        if (dot < 0) {  
            vel->m[0] = -RESTITUTION * vel->m[0];
            vel->m[1] *= (1.0f - FRICTION);
        }
        collided = true;
    }
    else if (x + r > pBorder.mWidthBorder1) {
        float penetration = (x + r) - pBorder.mWidthBorder1;
        x = pBorder.mWidthBorder1 - r;

        float dot = -vel->m[0]; 
        if (dot < 0) {
            vel->m[0] = -RESTITUTION * vel->m[0];
            vel->m[1] *= (1.0f - FRICTION);
        }
        collided = true;
    }
    if (y - r < pBorder.mHeightBorder0) {
        float penetration = pBorder.mHeightBorder0 - (y - r);
        y = pBorder.mHeightBorder0 + r;

        float dot = vel->m[1];
        if (dot < 0) {
            vel->m[1] = -RESTITUTION * vel->m[1];
            vel->m[0] *= (1.0f - FRICTION);  // трение по X
        }
        collided = true;
    }
    else if (y + r > pBorder.mHeightBorder1) {
        float penetration = (y + r) - pBorder.mHeightBorder1;
        y = pBorder.mHeightBorder1 - r;
        float dot = -vel->m[1];
        if (dot < 0) {
            vel->m[1] = -RESTITUTION * vel->m[1];
            vel->m[0] *= (1.0f - FRICTION);
        }
        collided = true;
    }

    pBall->mCircle.mPosition.m[0] = x;
    pBall->mCircle.mPosition.m[1] = y;

	 if (!collided && fabs(vel->m[0]) < 0.01f && fabs(vel->m[1]) < 0.01f) {
        if (x < (pBorder.mWidthBorder0 + pBorder.mWidthBorder1) * 0.5f) {
            vel->m[0] += 0.5f;
        } else {
            vel->m[0] -= 0.5f;
        }
    }
}

FCDEF void FcGame_Ball2d_updateCircle(FcGame_Ball2d_collision_t* pBall, float mDeltaTime) {

	float gravity = 9.81;
	float mu = 0.4;
	double speed = sqrt(pBall->mVel.m[0] * pBall->mVel.m[0] + pBall->mVel.m[1] * pBall->mVel.m[1]);
	if (speed) {
		FcVec2f_t normalForce = FcVec2f(pBall->mCircle.mMass * gravity, pBall->mCircle.mMass * gravity);
		FcVec2f_t frictionForce = FcVec2f(mu * normalForce.m[0], mu * normalForce.m[1]);
		FcVec2f_t deceleration = FcVec2f_div(frictionForce, FcVec2f(pBall->mCircle.mMass, pBall->mCircle.mMass));
		FcVec2f_t mDeceleration0 = FcVec2f(deceleration.m[0] * mDeltaTime, deceleration.m[0] * mDeltaTime);
		FcVec2f_t forceDir0 = FcVec2f(-pBall->mVel.m[0] / speed, -pBall->mVel.m[1] / speed);
		pBall->mVel = FcVec2f_add(pBall->mVel, FcVec2f_mul(forceDir0, mDeceleration0));

	}

	pBall->mCircle.mPosition.m[0] += pBall->mVel.m[0] * mDeltaTime;
	pBall->mCircle.mPosition.m[1] += pBall->mVel.m[1] * mDeltaTime;
}

FCDEF void FcGame_Ball2d_resolveCollision(FcGame_Ball2d_collision_t* pBall0, FcGame_Ball2d_collision_t* pBall1) {
	FcVec2f_t mNorm = FcVec2f_norm(FcVec2f_sub(pBall0->mCircle.mPosition, pBall1->mCircle.mPosition));
	FcVec2f_t mRelVel = FcVec2f_sub(pBall0->mVel, pBall1->mVel);
	float mVAN = FcVec2f_dot(mRelVel, mNorm);
	if (mVAN <= 0)
	{
		float e = 0.5;
		float j = -(1 + e) * mVAN;
		j /= (1 / pBall0->mCircle.mMass + 1 / pBall1->mCircle.mMass);
		FcVec2f_t mImpulse = FcVec2f_mul(FcVec2f(j, j), mNorm);
		FcVec2f_t mMass0 = FcVec2f(1 / pBall0->mCircle.mMass, 1 / pBall0->mCircle.mMass);
		FcVec2f_t mMass1 = FcVec2f(1 / pBall1->mCircle.mMass, 1 / pBall1->mCircle.mMass);
		pBall0->mVel = FcVec2f_add(pBall0->mVel, FcVec2f_mul(mMass0, mImpulse));
		pBall1->mVel = FcVec2f_sub(pBall1->mVel, FcVec2f_mul(mMass1, mImpulse));

		FcVec2f_t rv = FcVec2f_sub(pBall0->mVel, pBall1->mVel);
		FcVec2f_t mDot = FcVec2f(FcVec2f_dot(rv, mNorm), FcVec2f_dot(rv, mNorm));
		FcVec2f_t tangent = FcVec2f_sub(rv, FcVec2f_mul(mDot, mNorm));
		tangent = FcVec2f_norm(tangent);
		float mVAT = FcVec2f_dot(rv, tangent);
		float jt = -mVAT;
		jt /= (1 / pBall0->mCircle.mMass + 1 / pBall1->mCircle.mMass);
		float frictionCoeff = 0.6;
		float frictionImpulse;
		if (abs(jt) < j * frictionCoeff)
			frictionImpulse = jt;
		else
			frictionImpulse = -j * frictionCoeff;
		FcVec2f_t mFrictionVec = FcVec2f_mul(FcVec2f(frictionImpulse, frictionImpulse), tangent);
		pBall0->mVel = FcVec2f_add(pBall0->mVel, FcVec2f_mul(mMass0, mFrictionVec));
		pBall1->mVel = FcVec2f_sub(pBall1->mVel, FcVec2f_mul(mMass1, mFrictionVec));
	}
}

FCDEF void FcGame_Ball2d_mouseBallBoost(FcGame_Ball2d_collision_t* pBall, float sensitivity, float mMouseX, float mMouseY, float deltaTime) {

	FcVec2f_t direction = FcVec2f_sub(FcVec2f(mMouseX, mMouseY), pBall->mCircle.mPosition);
	float distance = sqrt(direction.m[0] * direction.m[0] + direction.m[1] * direction.m[1]);
	if (distance > 0) {
		direction = FcVec2f_div(direction, FcVec2f(distance, distance));
		direction.m[0] *= sensitivity;
		direction.m[1] *= sensitivity;
		pBall->mVel = FcVec2f_add(pBall->mVel, FcVec2f_mul(direction, FcVec2f(deltaTime, deltaTime)));
	}
}

FCDEF void FcGame_Ball2d_mouseBall(FcGame_Ball2d_collision_t* pBalls, size_t mCurrentBall, size_t mNumberBalls, float mMouseX, float mMouseY, float impulseStrength) {
	size_t j;
	float mX, mY, r, r_Curr, mX_Curr, mY_Curr;
	mCurrentBall = min(mCurrentBall, mNumberBalls);


	pBalls[mCurrentBall].mCircle.mPosition.m[0] = mMouseX;
	pBalls[mCurrentBall].mCircle.mPosition.m[1] = mMouseY;
	pBalls[mCurrentBall].mVel = FcVec2f(0, 0);

	for (j = 0; j < mNumberBalls; ++j) {
		if (j == mCurrentBall) continue;
		if (FcMath_Collision_Circle_collide(&pBalls[mCurrentBall].mCircle, &pBalls[j].mCircle)) {
			mX_Curr = pBalls[mCurrentBall].mCircle.mPosition.m[0];
			mY_Curr = pBalls[mCurrentBall].mCircle.mPosition.m[1];
			mX = pBalls[j].mCircle.mPosition.m[0];
			mY = pBalls[j].mCircle.mPosition.m[1];
			pBalls[mCurrentBall].mCircle.mPosition.m[0] = mX;
			pBalls[mCurrentBall].mCircle.mPosition.m[1] = mY;

			float mDiff_X = mX - mX_Curr;
			float mDiff_Y = mY - mY_Curr;
			float mDist = sqrt(mDiff_X * mDiff_X + mDiff_Y * mDiff_Y);

			r_Curr = pBalls[mCurrentBall].mCircle.mRadius;
			r = pBalls[j].mCircle.mRadius;

			if (mDist > 0) {
				float mNormal_X = mDiff_X / mDist;
				float mNormal_Y = mDiff_Y / mDist;
				float overlap = (r_Curr + r) - mDist;

				if (overlap > 0) {
					float correction = (overlap + 2.0f) * 0.5f;
					pBalls[mCurrentBall].mCircle.mPosition.m[0] -= mNormal_X * correction;
					pBalls[mCurrentBall].mCircle.mPosition.m[1] -= mNormal_Y * correction;
					pBalls[j].mCircle.mPosition.m[0] += mNormal_X * correction;
					pBalls[j].mCircle.mPosition.m[1] += mNormal_Y * correction;

					float mImpulse_X = mNormal_X * impulseStrength / pBalls[mCurrentBall].mCircle.mMass;
					float mImpulse_Y = mNormal_Y * impulseStrength / pBalls[mCurrentBall].mCircle.mMass;
					pBalls[mCurrentBall].mVel.m[0] += mImpulse_X;
					pBalls[mCurrentBall].mVel.m[1] += mImpulse_Y;
				}
			}

		}
	}

}


FCDEF void FcGame_Ball2d_update(FcGame_Ball2d_worldSize_t mWorld, FcGame_Ball2d_collision_t* pBalls, size_t mNumberBalls, float mDeltaTime) {
	size_t i, j;
	for (i = 0; i < mNumberBalls; i++) {
		FcGame_Ball2d_updateCircle(&pBalls[i], mDeltaTime);
		FcGame_Ball2d_handleWallCollision(mWorld, &pBalls[i]);
	}

	for (i = 0; i < mNumberBalls; ++i) {
		for (j = i + 1; j < mNumberBalls; ++j) {
			if (FcMath_Collision_Circle_collide(&pBalls[i].mCircle, &pBalls[j].mCircle)) {
				FcGame_Ball2d_resolveCollision(&pBalls[i], &pBalls[j]);
			}
		}
	}
}


FCDEF void FcGame_Ball2d_GL_free(FcGame_Ball2d_t* pBall) {
	FcGame_Mesh_GL_free(NULL, &pBall->mBall);
}

#endif //_FCGAME_BALL_H_
