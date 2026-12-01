#if defined(__gnu_linux__)
#ifndef __FCGLX_DEFINITION_H__
#define __FCGLX_DEFINITION_H__

#include "../FcWindow/include/FcConfig.h"
#include "../../FcError/include/FcError.h"

FCDEF FcWindow_Error_t FcGLX_vSync_Enable(FcPlatform_GL_t* pPlatform_GL, FcGLX_Context_t* pContext, FcGLX_Context_Options_t* pOptions) {

	if (pOptions->mGLX_EXT_swap_control) {
		glXSwapIntervalEXT(pContext->mDisplay, glXGetCurrentReadDrawable(), 1);
	}
	else if (pOptions->mGLX_MESA_swap_control) {
		glXSwapIntervalMESA(1);
	}
	else if (pOptions->mGLX_SGI_swap_control) {
		glXSwapIntervalSGI(1);
	}
	else {
		return FCWINDOW_ERROR_GLX_EXT_swap_control;
	}
	return FCWINDOW_ERROR_NOERROR;
}

FCDEF FcWindow_Error_t FcGLX_vSync_Disable(FcPlatform_GL_t* pPlatform_GL,
	FcGLX_Context_t* pContext,
	FcGLX_Context_Options_t* pOptions) {
	if (pOptions->mGLX_EXT_swap_control) {
		glXSwapIntervalEXT(pContext->mDisplay, glXGetCurrentReadDrawable(), 0);
	}
	else if (pOptions->mGLX_MESA_swap_control) {
		glXSwapIntervalMESA(0);
	}
	else if (pOptions->mGLX_SGI_swap_control) {
		glXSwapIntervalSGI(0);
	}
	else {
		return FCWINDOW_ERROR_GLX_EXT_swap_control;
	}
	return FCWINDOW_ERROR_NOERROR;
}

FCDEF FcWindow_Error_t FcGLX_vSync_Adaptive(FcPlatform_GL_t* pPlatform_GL,
	FcGLX_Context_t* pContext,
	FcGLX_Context_Options_t* pOptions) {
	if (pOptions->mGLX_EXT_swap_control_tear) {
		glXSwapIntervalEXT(pContext->mDisplay, glXGetCurrentReadDrawable(), -1);
	}
	else {
		return FCWINDOW_ERROR_GLX_EXT_swap_control;
	}
	return FCWINDOW_ERROR_NOERROR;
}

FCDEF FcWindow_Error_t FcGLX_Window_Options(FcPlatform_GL_t* pPlatform_GL,
	FcGLX_Context_Window_Settings_t* pSettings,
	FcGLX_Context_Options_t* pOptions) {
	Display* mDisplay;
	XVisualInfo* mVisual;
	GLXFBConfig* mFBConfigs;
	const FcPlatform_X11_t* pPlatform_X11;
	GLXFBConfig mSelectFBConfig;
	FcWindow_Error_t mError;
	const char* mExtensions, * mCurrentExtension;
	int mCount, mConfigValue, mScreenID, mErrorBase, mEventBase, mMaj, mMin;
	size_t i, j;
	int mFBConfig[36];
	mSelectFBConfig = NULL;
	mFBConfigs = NULL;

	if (!pPlatform_GL ||
		!pPlatform_GL->mGLX.mPlatform ||
		!pSettings ||
		!pOptions) {
		mError = FCWINDOW_ERROR_PARAMETER_0;
		goto gError;
	}
	memset(pOptions, 0, sizeof(*pOptions));
	pPlatform_X11 = pPlatform_GL->mGLX.mPlatform;
	mDisplay = pSettings->mDisplay;
	mScreenID = pSettings->mScreenID;

	if (glXQueryExtension(mDisplay, &mErrorBase, &mEventBase) == False)
		goto gErrorExt;

	mExtensions = glXQueryExtensionsString(mDisplay, mScreenID);

	for (i = 0; i < 68; i++) {
		j = strlen(s_glxExtension[i]);
		mCurrentExtension = mExtensions;
		while (mCurrentExtension) {
			if (!strncmp(mCurrentExtension, s_glxExtension[i], j) &&
				(*(mCurrentExtension + j) == 0 || *(mCurrentExtension + j) == ' ')) {
				switch (i) {
#define FIND_EXT(ext, i) \
                    case i: pOptions->m##ext = True
					FIND_EXT(GLX_3DFX_multisample, 0);
					FIND_EXT(GLX_AMD_gpu_association, 1);
					FIND_EXT(GLX_ARB_context_flush_control, 2);
					FIND_EXT(GLX_ARB_create_context, 3);
					FIND_EXT(GLX_ARB_create_context_no_error, 4);
					FIND_EXT(GLX_ARB_create_context_profile, 5);
					FIND_EXT(GLX_ARB_create_context_robustness, 6);
					FIND_EXT(GLX_ARB_fbconfig_float, 7);
					FIND_EXT(GLX_ARB_framebuffer_sRGB, 8);
					FIND_EXT(GLX_ARB_get_proc_address, 9);
					FIND_EXT(GLX_ARB_multisample, 10);
					FIND_EXT(GLX_ARB_robustness_application_isolation, 11);
					FIND_EXT(GLX_ARB_robustness_share_group_isolation, 12);
					FIND_EXT(GLX_ARB_vertex_buffer_object, 13);
					FIND_EXT(GLX_EXT_buffer_age, 14);
					FIND_EXT(GLX_EXT_context_priority, 15);
					FIND_EXT(GLX_EXT_create_context_es2_profile, 16);
					FIND_EXT(GLX_EXT_create_context_es_profile, 17);
					FIND_EXT(GLX_EXT_fbconfig_packed_float, 18);
					FIND_EXT(GLX_EXT_framebuffer_sRGB, 19);
					FIND_EXT(GLX_EXT_get_drawable_type, 20);
					FIND_EXT(GLX_EXT_import_context, 21);
					FIND_EXT(GLX_EXT_libglvnd, 22);
					FIND_EXT(GLX_EXT_no_config_context, 23);
					FIND_EXT(GLX_EXT_stereo_tree, 24);
					FIND_EXT(GLX_EXT_swap_control, 25);
					FIND_EXT(GLX_EXT_swap_control_tear, 26);
					FIND_EXT(GLX_EXT_texture_from_pixmap, 27);
					FIND_EXT(GLX_EXT_visual_info, 28);
					FIND_EXT(GLX_EXT_visual_rating, 29);
					FIND_EXT(GLX_INTEL_swap_event, 30);
					FIND_EXT(GLX_MESA_agp_offset, 31);
					FIND_EXT(GLX_MESA_copy_sub_buffer, 32);
					FIND_EXT(GLX_MESA_pixmap_colormap, 33);
					FIND_EXT(GLX_MESA_query_renderer, 34);
					FIND_EXT(GLX_MESA_release_buffers, 35);
					FIND_EXT(GLX_MESA_set_3dfx_mode, 36);
					FIND_EXT(GLX_MESA_swap_control, 37);
					FIND_EXT(GLX_NV_copy_buffer, 38);
					FIND_EXT(GLX_NV_copy_image, 39);
					FIND_EXT(GLX_NV_delay_before_swap, 40);
					FIND_EXT(GLX_NV_float_buffer, 41);
					FIND_EXT(GLX_NV_multigpu_context, 42);
					FIND_EXT(GLX_NV_multisample_coverage, 43);
					FIND_EXT(GLX_NV_present_video, 44);
					FIND_EXT(GLX_NV_robustness_video_memory_purge, 45);
					FIND_EXT(GLX_NV_swap_group, 46);
					FIND_EXT(GLX_NV_video_capture, 47);
					FIND_EXT(GLX_NV_video_out, 48);
					FIND_EXT(GLX_OML_swap_method, 49);
					FIND_EXT(GLX_OML_sync_control, 50);
					FIND_EXT(GLX_SGIS_blended_overlay, 51);
					FIND_EXT(GLX_SGIS_multisample, 52);
					FIND_EXT(GLX_SGIS_shared_multisample, 53);
					FIND_EXT(GLX_SGIX_dmbuffer, 54);
					FIND_EXT(GLX_SGIX_fbconfig, 55);
					FIND_EXT(GLX_SGIX_hyperpipe, 56);
					FIND_EXT(GLX_SGIX_pbuffer, 57);
					FIND_EXT(GLX_SGIX_swap_barrier, 58);
					FIND_EXT(GLX_SGIX_swap_group, 59);
					FIND_EXT(GLX_SGIX_video_resize, 60);
					FIND_EXT(GLX_SGIX_video_source, 61);
					FIND_EXT(GLX_SGIX_visual_select_group, 62);
					FIND_EXT(GLX_SGI_cushion, 63);
					FIND_EXT(GLX_SGI_make_current_read, 64);
					FIND_EXT(GLX_SGI_swap_control, 65);
					FIND_EXT(GLX_SGI_video_sync, 66);
					FIND_EXT(GLX_SUN_get_transparent_index, 67);
				default:
					break;
#undef FIND_EXT
				}
			}
			mCurrentExtension = strchr(mCurrentExtension, ' ');
			if (mCurrentExtension)
				mCurrentExtension++;
		}
	}
gErrorExt:

	if (glXQueryVersion(mDisplay, &mMaj, &mMin) == False) {
		FcWindow_Error("FcGLX: Unable to query GLX version!", NULL);
		mError = FCWINDOW_ERROR_GLX;
		goto gError;
	}

#define SET_FBConfig(atr, val, i) \
        mFBConfig[2 * i + 0] = atr, \
        mFBConfig[2 * i + 1] = val
	SET_FBConfig(GLX_RENDER_TYPE, GLX_RGBA_BIT, 0);
	SET_FBConfig(GLX_DRAWABLE_TYPE, GLX_WINDOW_BIT, 1);
	SET_FBConfig(GLX_RED_SIZE, pSettings->mRedBits, 2);
	SET_FBConfig(GLX_GREEN_SIZE, pSettings->mGreenBits, 3);
	SET_FBConfig(GLX_BLUE_SIZE, pSettings->mBlueBits, 4);
	SET_FBConfig(GLX_ALPHA_SIZE, pSettings->mAlphaBits, 5);
	SET_FBConfig(GLX_DEPTH_SIZE, pSettings->mDepthBits, 6);
	SET_FBConfig(GLX_STENCIL_SIZE, pSettings->mStencilBits, 7);
	SET_FBConfig(GLX_ACCUM_RED_SIZE, pSettings->mAccumRedBits, 8);
	SET_FBConfig(GLX_ACCUM_GREEN_SIZE, pSettings->mAccumGreenBits, 9);
	SET_FBConfig(GLX_ACCUM_BLUE_SIZE, pSettings->mAccumBlueBits, 10);
	SET_FBConfig(GLX_ACCUM_ALPHA_SIZE, pSettings->mAccumAlphaBits, 11);
	SET_FBConfig(GLX_AUX_BUFFERS_BIT, pSettings->mAuxBuffers, 12);
	SET_FBConfig(GLX_STEREO, pSettings->mStereo ? True : False, 13);
	SET_FBConfig(GLX_SAMPLE_BUFFERS, pSettings->mSamples ? True : False, 14);
	SET_FBConfig(GLX_SAMPLES, pSettings->mSamples, 15);
	if (pOptions->mGLX_ARB_framebuffer_sRGB)
		SET_FBConfig(GLX_FRAMEBUFFER_SRGB_CAPABLE_ARB, pSettings->sRGB, 16);
	if (!pOptions->mGLX_ARB_framebuffer_sRGB)
		SET_FBConfig(None, None, 16);
	SET_FBConfig(None, None, 17);

#undef SET_FBConfig
	//GLX_RENDER_TYPE : GLX_RGBA_BIT, GLX_COLOR_INDEX_BIT
	//GLX_DRAWABLE_TYPE: GLX_WINDOW_BIT, (GLX_WINDOW_BIT | GLX_PIXMAP_BIT), GLX_PBUFFER_BIT, GLX_PIXMAP_BIT

	mError = FCWINDOW_ERROR_NOERROR;

	if (mMaj * 10 + mMin >= 13)
		goto gInitFB;

	mVisual = glXChooseVisual(mDisplay, mScreenID, mFBConfig);
	if (!mVisual) {
		mError = FCWINDOW_ERROR_GLX;
		FcWindow_Error("GLX: No appropriate visual found", NULL);
		goto gError;
	}
	goto gLegacyInit;
gInitFB:
	mFBConfigs = glXGetFBConfigs(mDisplay, mScreenID, &mCount);
	//mFBConfigs = glXChooseFBConfig(mDisplay, mScreenID, mFBConfig, &mCount);
	if (!mFBConfigs || !mCount) {
		mError = FCWINDOW_ERROR_GLX;
		FcWindow_Error("GLX: No appropriate framebuffer configs found", NULL);
		goto gError;
	}
	for (i = 0; i < mCount; i++) {
		glXGetFBConfigAttrib(mDisplay, mFBConfigs[i], GLX_DOUBLEBUFFER, &mConfigValue);
		if (mConfigValue != pSettings->mDoublebuffer) continue;
		glXGetFBConfigAttrib(mDisplay, mFBConfigs[i], GLX_RENDER_TYPE, &mConfigValue);
		if (mConfigValue != GLX_RGBA_BIT) continue;
		glXGetFBConfigAttrib(mDisplay, mFBConfigs[i], GLX_WINDOW_BIT, &mConfigValue);
		if (!mConfigValue) continue;
		glXGetFBConfigAttrib(mDisplay, mFBConfigs[i], GLX_RED_SIZE, &mConfigValue);
		if ((mConfigValue < pSettings->mRedBits)) continue;
		glXGetFBConfigAttrib(mDisplay, mFBConfigs[i], GLX_GREEN_SIZE, &mConfigValue);
		if ((mConfigValue < pSettings->mGreenBits)) continue;
		glXGetFBConfigAttrib(mDisplay, mFBConfigs[i], GLX_BLUE_SIZE, &mConfigValue);
		if ((mConfigValue < pSettings->mBlueBits)) continue;
		glXGetFBConfigAttrib(mDisplay, mFBConfigs[i], GLX_ALPHA_SIZE, &mConfigValue);
		if ((mConfigValue < pSettings->mAlphaBits)) continue;
		glXGetFBConfigAttrib(mDisplay, mFBConfigs[i], GLX_DEPTH_SIZE, &mConfigValue);
		if (mConfigValue < pSettings->mDepthBits) continue;
		glXGetFBConfigAttrib(mDisplay, mFBConfigs[i], GLX_STENCIL_SIZE, &mConfigValue);
		if (mConfigValue < pSettings->mStencilBits) continue;
		mSelectFBConfig = mFBConfigs[i];
		i = mCount;
	}
	if (!mSelectFBConfig) {
		mError = FCWINDOW_ERROR_GLX;
		FcWindow_Error("GLX: No appropriate framebuffer configs found", NULL);
		goto gError;
	}
	mVisual = glXGetVisualFromFBConfig(mDisplay, mSelectFBConfig);
gLegacyInit:
	pOptions->mDisplay = mDisplay;
	pOptions->mFBConfig = mSelectFBConfig;
	pOptions->mVisual = mVisual;
	pOptions->mWindow = pSettings->mWindow;
	pOptions->sRGB = pSettings->sRGB;
	pOptions->mDebug = pSettings->mDebug;
	pOptions->mMajor = pSettings->mMajor;
	pOptions->mMinor = pSettings->mMinor;
gError:
	if (mFBConfigs)
		XFree(mFBConfigs);
	return mError;
}

FCDEF FcWindow_Error_t FcGLX_Window_Options_free(FcPlatform_GL_t* pPlatformGL,
	FcGLX_Context_Options_t* pOptions) {
	FcWindow_Error_t mError;
	const FcPlatform_X11_t* pPlatform_X11;
	if (!pPlatformGL ||
		!pOptions ||
		!pPlatformGL->mGLX.mPlatform) {
		mError = FCWINDOW_ERROR_PARAMETER_0;
		goto gError;
	}
	pPlatform_X11 = pPlatformGL->mGLX.mPlatform;
	if (pOptions->mVisual)
		XFree(pOptions->mVisual);
	memset(pOptions, 0, sizeof(*pOptions));
gError:
	return mError;
}

FCDEF FcWindow_Error_t
FcGLX_Context(FcPlatform_GL_t* pPlatform_GL, FcGLX_Context_t* pContext, FcGLX_Context_Options_t* pOptions) {
	FcWindow_Error_t mError;
	Display* mDisplay;
	int mMask, i;
	int mAttribs[10];
	if (!pPlatform_GL ||
		!pContext ||
		!pOptions) {
		mError = FCWINDOW_ERROR_PARAMETER_0;
		goto gError;
	}
	mError = FCWINDOW_ERROR_NOERROR;
	mMask = 0;
	mDisplay = pOptions->mDisplay;

#define SET_ATTRIB(atr, val, i) \
        mAttribs[2 * i + 0] = atr; \
        mAttribs[2 * i + 1] = val

	if (pOptions->mGLX_ARB_create_context) {
		i = 0;
		SET_ATTRIB(GLX_CONTEXT_MAJOR_VERSION_ARB, pOptions->mMajor, i);
		i++;
		SET_ATTRIB(GLX_CONTEXT_MINOR_VERSION_ARB, pOptions->mMinor, i);
		i++;
		if (pOptions->mGLX_ARB_create_context_profile) {
			if ((pOptions->mMajor * 10 + pOptions->mMinor) < 32)
				mMask = GLX_CONTEXT_COMPATIBILITY_PROFILE_BIT_ARB;
			else
				mMask = GLX_CONTEXT_CORE_PROFILE_BIT_ARB;
			SET_ATTRIB(GLX_CONTEXT_PROFILE_MASK_ARB, mMask, i);
			i++;
		}
		mMask = 0;
		if ((pOptions->mMajor * 10 + pOptions->mMinor) >= 32)
			mMask |= GLX_CONTEXT_FORWARD_COMPATIBLE_BIT_ARB;
		if (pOptions->mDebug)
			mMask |= GLX_CONTEXT_DEBUG_BIT_ARB;
		if (pOptions->mGLX_ARB_create_context_robustness)
			mMask |= GLX_CONTEXT_ROBUST_ACCESS_BIT_ARB;
		SET_ATTRIB(GLX_CONTEXT_FLAGS_ARB, mMask, i);
		i++;
		SET_ATTRIB(0, 0, i);
		i++;
		pContext->mContext = glXCreateContextAttribsARB(mDisplay, pOptions->mFBConfig, NULL, True, mAttribs);
		if (!pContext->mContext) {
			for (i = 6; i >= 0 && pContext->mContext == NULL; --i) {
				SET_ATTRIB(GLX_CONTEXT_MAJOR_VERSION_ARB, 4, 0);
				SET_ATTRIB(GLX_CONTEXT_MINOR_VERSION_ARB, i, 1);
				pContext->mContext = glXCreateContextAttribsARB(mDisplay, pOptions->mFBConfig, NULL, True, mAttribs);
			}
			for (i = 3; i >= 2 && pContext->mContext == NULL; --i) {
				SET_ATTRIB(GLX_CONTEXT_MAJOR_VERSION_ARB, 3, 0);
				SET_ATTRIB(GLX_CONTEXT_MINOR_VERSION_ARB, i, 1);
				pContext->mContext = glXCreateContextAttribsARB(mDisplay, pOptions->mFBConfig, NULL, True, mAttribs);
			}
			if (!pContext->mContext) {
				pContext->mContext = glXCreateNewContext(mDisplay, pOptions->mFBConfig, GLX_RGBA_TYPE, NULL, True);
			}
		}
	}
	else {
		pContext->mContext = glXCreateNewContext(mDisplay, pOptions->mFBConfig, GLX_RGBA_TYPE, NULL, True);
	}

	pContext->mWindow = glXCreateWindow(mDisplay, pOptions->mFBConfig, *pOptions->mWindow, NULL);
	if (!pContext->mWindow) {
		FcWindow_Error("GLX: Could not make the context current!", NULL);
		mError = FCWINDOW_ERROR_GLX;
		goto gError;
	}
	if (pContext->mContext == NULL) {
		FcWindow_Error("GLX: Can not create context!", NULL);
		mError = FCWINDOW_ERROR_GLX;
		goto gError;
	}
	if (!glXIsDirect(mDisplay, pContext->mContext)) {
		FcWindow_Error("GLX: Indirect GLX rendering context created!", NULL);
	}
	if (!glXMakeContextCurrent(mDisplay, pContext->mWindow, pContext->mWindow, pContext->mContext)) {
		FcWindow_Error("GLX: Could not make the context current!", NULL);
		mError = FCWINDOW_ERROR_GLX;
		goto gError;
	}
	pContext->mDisplay = mDisplay;
	return mError;
gError:
	FcGLX_Context_free(pPlatform_GL, pContext);
	return mError;
#undef SET_ATTRIB
}

FCDEF FcWindow_Error_t FcGLX_Context_free(FcPlatform_GL_t* pPlatform_GL, FcGLX_Context_t* pContext) {
	if (pContext->mDisplay)
		glXMakeContextCurrent(pContext->mDisplay, 0, 0, 0);
	if (pContext->mContext)
		glXDestroyContext(pContext->mDisplay, pContext->mContext);
	if (pContext->mWindow)
		glXDestroyWindow(pContext->mDisplay, pContext->mWindow);
	pContext->mContext = 0;
	pContext->mWindow = 0;
	pContext->mDisplay = 0;
	return FCWINDOW_ERROR_NOERROR;
}

#endif //__FCGLX_DEFINITION_H__
#endif //#if defined(linux) || defined(_linux)
