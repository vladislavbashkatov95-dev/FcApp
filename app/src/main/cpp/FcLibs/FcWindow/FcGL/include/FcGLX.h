#if defined(__gnu_linux__)
#ifndef __FCGLX_H__
#define __FCGLX_H__

typedef struct FcGLX_Context_t {
	Display* mDisplay;
	GLXContext      mContext;
	GLXWindow       mWindow;
} FcGLX_Context_t;

typedef struct FcGLX_Context_Options_t {
	Display* mDisplay;
	Window* mWindow;
	XVisualInfo* mVisual;
	GLXFBConfig         mFBConfig;
	uint32_t            mScreen;
	uint32_t            mMajor;
	uint32_t            mMinor;
	size_t              mDebug : 1;
	size_t              sRGB : 1;

	size_t mGLX_3DFX_multisample : 1;
	size_t mGLX_AMD_gpu_association : 1;
	size_t mGLX_ARB_context_flush_control : 1;
	size_t mGLX_ARB_create_context : 1;
	size_t mGLX_ARB_create_context_no_error : 1;
	size_t mGLX_ARB_create_context_profile : 1;
	size_t mGLX_ARB_create_context_robustness : 1;
	size_t mGLX_ARB_fbconfig_float : 1;
	size_t mGLX_ARB_framebuffer_sRGB : 1;
	size_t mGLX_ARB_get_proc_address : 1;
	size_t mGLX_ARB_multisample : 1;
	size_t mGLX_ARB_robustness_application_isolation : 1;
	size_t mGLX_ARB_robustness_share_group_isolation : 1;
	size_t mGLX_ARB_vertex_buffer_object : 1;
	size_t mGLX_EXT_buffer_age : 1;
	size_t mGLX_EXT_context_priority : 1;
	size_t mGLX_EXT_create_context_es2_profile : 1;
	size_t mGLX_EXT_create_context_es_profile : 1;
	size_t mGLX_EXT_fbconfig_packed_float : 1;
	size_t mGLX_EXT_framebuffer_sRGB : 1;
	size_t mGLX_EXT_get_drawable_type : 1;
	size_t mGLX_EXT_import_context : 1;
	size_t mGLX_EXT_libglvnd : 1;
	size_t mGLX_EXT_no_config_context : 1;
	size_t mGLX_EXT_stereo_tree : 1;
	size_t mGLX_EXT_swap_control : 1;
	size_t mGLX_EXT_swap_control_tear : 1;
	size_t mGLX_EXT_texture_from_pixmap : 1;
	size_t mGLX_EXT_visual_info : 1;
	size_t mGLX_EXT_visual_rating : 1;
	size_t mGLX_INTEL_swap_event : 1;
	size_t mGLX_MESA_agp_offset : 1;
	size_t mGLX_MESA_copy_sub_buffer : 1;
	size_t mGLX_MESA_pixmap_colormap : 1;
	size_t mGLX_MESA_query_renderer : 1;
	size_t mGLX_MESA_release_buffers : 1;
	size_t mGLX_MESA_set_3dfx_mode : 1;
	size_t mGLX_MESA_swap_control : 1;
	size_t mGLX_NV_copy_buffer : 1;
	size_t mGLX_NV_copy_image : 1;
	size_t mGLX_NV_delay_before_swap : 1;
	size_t mGLX_NV_float_buffer : 1;
	size_t mGLX_NV_multigpu_context : 1;
	size_t mGLX_NV_multisample_coverage : 1;
	size_t mGLX_NV_present_video : 1;
	size_t mGLX_NV_robustness_video_memory_purge : 1;
	size_t mGLX_NV_swap_group : 1;
	size_t mGLX_NV_video_capture : 1;
	size_t mGLX_NV_video_out : 1;
	size_t mGLX_OML_swap_method : 1;
	size_t mGLX_OML_sync_control : 1;
	size_t mGLX_SGIS_blended_overlay : 1;
	size_t mGLX_SGIS_multisample : 1;
	size_t mGLX_SGIS_shared_multisample : 1;
	size_t mGLX_SGIX_dmbuffer : 1;
	size_t mGLX_SGIX_fbconfig : 1;
	size_t mGLX_SGIX_hyperpipe : 1;
	size_t mGLX_SGIX_pbuffer : 1;
	size_t mGLX_SGIX_swap_barrier : 1;
	size_t mGLX_SGIX_swap_group : 1;
	size_t mGLX_SGIX_video_resize : 1;
	size_t mGLX_SGIX_video_source : 1;
	size_t mGLX_SGIX_visual_select_group : 1;
	size_t mGLX_SGI_cushion : 1;
	size_t mGLX_SGI_make_current_read : 1;
	size_t mGLX_SGI_swap_control : 1;
	size_t mGLX_SGI_video_sync : 1;
	size_t mGLX_SUN_get_transparent_index : 1;
} FcGLX_Context_Options_t;

typedef struct {
	Display* mDisplay;
	Window* mWindow;
	int32_t         mScreenID;

	uint8_t         mMajor;
	uint8_t         mMinor;
	uint8_t         mRedBits;
	uint8_t         mGreenBits;
	uint8_t         mBlueBits;
	uint8_t         mAlphaBits;
	uint8_t         mDepthBits;
	uint8_t         mStencilBits;
	uint8_t         mAccumRedBits;
	uint8_t         mAccumGreenBits;
	uint8_t         mAccumBlueBits;
	uint8_t         mAccumAlphaBits;
	uint8_t         mAuxBuffers;
	uint8_t         mSamples;
	uint8_t         mStereo : 1;
	uint8_t         mDebug : 1;
	uint8_t         sRGB : 1;
	uint8_t         mDoublebuffer : 1;
	uint8_t         mTransparent : 1;
}FcGLX_Context_Window_Settings_t;

typedef struct FcGLX_PBufferContext_t {
	GLXContext mContext;
	GLXPbuffer mPbuffer;
} FcGLX_Context_PBuffer_t;

FCDEF FcWindow_Error_t FcGLX_Window_Options(FcPlatform_GL_t* pPlatform_GL,
	FcGLX_Context_Window_Settings_t* pSettings,
	FcGLX_Context_Options_t* pOptions);

FCDEF FcWindow_Error_t FcGLX_Window_Options_free(FcPlatform_GL_t* pPlatformGL,
	FcGLX_Context_Options_t* pOptions);

FCDEF FcWindow_Error_t FcGLX_Context(FcPlatform_GL_t* pPlatform_GL,
	FcGLX_Context_t* pContext,
	FcGLX_Context_Options_t* pOptions);

FCDEF FcWindow_Error_t FcGLX_Context_free(FcPlatform_GL_t* pPlatform_GL,
	FcGLX_Context_t* pContext);

#endif //__FCGLX_H__

#endif
