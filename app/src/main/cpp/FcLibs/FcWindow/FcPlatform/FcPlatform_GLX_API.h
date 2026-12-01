#if defined(__gnu_linux__)
#ifndef __FCPLATFORM_GLX_API_H__
#define __FCPLATFORM_GLX_API_H__

#include <X11/Xutil.h>
#include "KHR/khrplatform.h"

#ifndef APIENTRY
#define APIENTRY
#endif
#ifndef APIENTRYP
#define APIENTRYP APIENTRY *
#endif

extern const char* s_glxFunctions[];
extern const char* s_glxExtension[];

typedef void GLvoid;
typedef unsigned int GLenum;
typedef khronos_float_t GLfloat;
typedef int GLint;
typedef int GLsizei;
typedef unsigned int GLbitfield;
typedef double GLdouble;
typedef unsigned int GLuint;
typedef unsigned char GLboolean;
typedef khronos_uint8_t GLubyte;

#define FC_GLX_3DFX_multisample                     s_glxExtension[0]
#define FC_GLX_AMD_gpu_association                  s_glxExtension[1]
#define FC_GLX_ARB_context_flush_control            s_glxExtension[2]
#define FC_GLX_ARB_create_context                   s_glxExtension[3]
#define FC_GLX_ARB_create_context_no_error          s_glxExtension[4]
#define FC_GLX_ARB_create_context_profile           s_glxExtension[5]
#define FC_GLX_ARB_create_context_robustness        s_glxExtension[6]
#define FC_GLX_ARB_fbconfig_float                   s_glxExtension[7]
#define FC_GLX_ARB_framebuffer_sRGB                 s_glxExtension[8]
#define FC_GLX_ARB_get_proc_address                 s_glxExtension[9]
#define FC_GLX_ARB_multisample                      s_glxExtension[10]
#define FC_GLX_ARB_robustness_application_isolation s_glxExtension[11]
#define FC_GLX_ARB_robustness_share_group_isolation s_glxExtension[12]
#define FC_GLX_ARB_vertex_buffer_object             s_glxExtension[13]
#define FC_GLX_EXT_buffer_age                       s_glxExtension[14]
#define FC_GLX_EXT_context_priority                 s_glxExtension[15]
#define FC_GLX_EXT_create_context_es2_profile       s_glxExtension[16]
#define FC_GLX_EXT_create_context_es_profile        s_glxExtension[17]
#define FC_GLX_EXT_fbconfig_packed_float            s_glxExtension[18]
#define FC_GLX_EXT_framebuffer_sRGB                 s_glxExtension[19]
#define FC_GLX_EXT_get_drawable_type                s_glxExtension[20]
#define FC_GLX_EXT_import_context                   s_glxExtension[21]
#define FC_GLX_EXT_libglvnd                         s_glxExtension[22]
#define FC_GLX_EXT_no_config_context                s_glxExtension[23]
#define FC_GLX_EXT_stereo_tree                      s_glxExtension[24]
#define FC_GLX_EXT_swap_control                     s_glxExtension[25]
#define FC_GLX_EXT_swap_control_tear                s_glxExtension[26]
#define FC_GLX_EXT_texture_from_pixmap              s_glxExtension[27]
#define FC_GLX_EXT_visual_info                      s_glxExtension[28]
#define FC_GLX_EXT_visual_rating                    s_glxExtension[29]
#define FC_GLX_INTEL_swap_event                     s_glxExtension[30]
#define FC_GLX_MESA_agp_offset                      s_glxExtension[31]
#define FC_GLX_MESA_copy_sub_buffer                 s_glxExtension[32]
#define FC_GLX_MESA_pixmap_colormap                 s_glxExtension[33]
#define FC_GLX_MESA_query_renderer                  s_glxExtension[34]
#define FC_GLX_MESA_release_buffers                 s_glxExtension[35]
#define FC_GLX_MESA_set_3dfx_mode                   s_glxExtension[36]
#define FC_GLX_MESA_swap_control                    s_glxExtension[37]
#define FC_GLX_NV_copy_buffer                       s_glxExtension[38]
#define FC_GLX_NV_copy_image                        s_glxExtension[39]
#define FC_GLX_NV_delay_before_swap                 s_glxExtension[40]
#define FC_GLX_NV_float_buffer                      s_glxExtension[41]
#define FC_GLX_NV_multigpu_context                  s_glxExtension[42]
#define FC_GLX_NV_multisample_coverage              s_glxExtension[43]
#define FC_GLX_NV_present_video                     s_glxExtension[44]
#define FC_GLX_NV_robustness_video_memory_purge     s_glxExtension[45]
#define FC_GLX_NV_swap_group                        s_glxExtension[46]
#define FC_GLX_NV_video_capture                     s_glxExtension[47]
#define FC_GLX_NV_video_out                         s_glxExtension[48]
#define FC_GLX_OML_swap_method                      s_glxExtension[49]
#define FC_GLX_OML_sync_control                     s_glxExtension[50]
#define FC_GLX_SGIS_blended_overlay                 s_glxExtension[51]
#define FC_GLX_SGIS_multisample                     s_glxExtension[52]
#define FC_GLX_SGIS_shared_multisample              s_glxExtension[53]
#define FC_GLX_SGIX_dmbuffer                        s_glxExtension[54]
#define FC_GLX_SGIX_fbconfig                        s_glxExtension[55]
#define FC_GLX_SGIX_hyperpipe                       s_glxExtension[56]
#define FC_GLX_SGIX_pbuffer                         s_glxExtension[57]
#define FC_GLX_SGIX_swap_barrier                    s_glxExtension[58]
#define FC_GLX_SGIX_swap_group                      s_glxExtension[59]
#define FC_GLX_SGIX_video_resize                    s_glxExtension[60]
#define FC_GLX_SGIX_video_source                    s_glxExtension[61]
#define FC_GLX_SGIX_visual_select_group             s_glxExtension[62]
#define FC_GLX_SGI_cushion                          s_glxExtension[63]
#define FC_GLX_SGI_make_current_read                s_glxExtension[64]
#define FC_GLX_SGI_swap_control                     s_glxExtension[65]
#define FC_GLX_SGI_video_sync                       s_glxExtension[66]
#define FC_GLX_SUN_get_transparent_index            s_glxExtension[67]

#define FC_GLX_ChooseVisual                         s_glxFunctions[0]
#define FC_GLX_CreateContext                        s_glxFunctions[1]
#define FC_GLX_DestroyContext                       s_glxFunctions[2]
#define FC_GLX_MakeCurrent                          s_glxFunctions[3]
#define FC_GLX_CopyContext                          s_glxFunctions[4]
#define FC_GLX_SwapBuffers                          s_glxFunctions[5]
#define FC_GLX_CreateGLXPixmap                      s_glxFunctions[6]
#define FC_GLX_DestroyGLXPixmap                     s_glxFunctions[7]
#define FC_GLX_QueryExtension                       s_glxFunctions[8]
#define FC_GLX_QueryVersion                         s_glxFunctions[9]
#define FC_GLX_IsDirect                             s_glxFunctions[10]
#define FC_GLX_GetConfig                            s_glxFunctions[11]
#define FC_GLX_GetCurrentContext                    s_glxFunctions[12]
#define FC_GLX_GetCurrentDrawable                   s_glxFunctions[13]
#define FC_GLX_WaitGL                               s_glxFunctions[14]
#define FC_GLX_WaitX                                s_glxFunctions[15]
#define FC_GLX_UseXFont                             s_glxFunctions[16]
//1.1
#define FC_GLX_QueryExtensionsString                s_glxFunctions[17]
#define FC_GLX_QueryServerString                    s_glxFunctions[18]
#define FC_GLX_GetClientString                      s_glxFunctions[19]
//1.2
#define FC_GLX_GetCurrentDisplay                    s_glxFunctions[20]
//1.3
#define FC_GLX_ChooseFBConfig                       s_glxFunctions[21]
#define FC_GLX_GetFBConfigAttrib                    s_glxFunctions[22]
#define FC_GLX_GetFBConfigs                         s_glxFunctions[23]
#define FC_GLX_GetVisualFromFBConfig                s_glxFunctions[24]
#define FC_GLX_CreateWindow                         s_glxFunctions[25]
#define FC_GLX_DestroyWindow                        s_glxFunctions[26]
#define FC_GLX_CreatePixmap                         s_glxFunctions[27]
#define FC_GLX_DestroyPixmap                        s_glxFunctions[28]
#define FC_GLX_CreatePbuffer                        s_glxFunctions[29]
#define FC_GLX_DestroyPbuffer                       s_glxFunctions[30]
#define FC_GLX_QueryDrawable                        s_glxFunctions[31]
#define FC_GLX_CreateNewContext                     s_glxFunctions[32]
#define FC_GLX_MakeContextCurrent                   s_glxFunctions[33]
#define FC_GLX_GetCurrentReadDrawable               s_glxFunctions[34]
#define FC_GLX_QueryContext                         s_glxFunctions[35]
#define FC_GLX_SelectEvent                          s_glxFunctions[36]
#define FC_GLX_GetSelectedEvent                     s_glxFunctions[37]
//1.4
#define FC_GLX_GetProcAddress                       s_glxFunctions[38]
//ARB
#define FC_GLX_GetGPUIDsAMD                         s_glxFunctions[39]
#define FC_GLX_GetGPUInfoAMD                        s_glxFunctions[40]
#define FC_GLX_GetContextGPUIDAMD                   s_glxFunctions[41]
#define FC_GLX_CreateAssociatedContextAMD           s_glxFunctions[42]
#define FC_GLX_CreateAssociatedContextAttribsAMD    s_glxFunctions[43]
#define FC_GLX_DeleteAssociatedContextAMD           s_glxFunctions[44]
#define FC_GLX_MakeAssociatedContextCurrentAMD      s_glxFunctions[45]
#define FC_GLX_GetCurrentAssociatedContextAMD       s_glxFunctions[46]
#define FC_GLX_BlitContextFramebufferAMD            s_glxFunctions[47]
#define FC_GLX_CreateContextAttribsARB              s_glxFunctions[48]
#define FC_GLX_GetProcAddressARB                    s_glxFunctions[49]
#define FC_GLX_GetCurrentDisplayEXT                 s_glxFunctions[50]
#define FC_GLX_QueryContextInfoEXT                  s_glxFunctions[51]
#define FC_GLX_GetContextIDEXT                      s_glxFunctions[52]
#define FC_GLX_ImportContextEXT                     s_glxFunctions[53]
#define FC_GLX_FreeContextEXT                       s_glxFunctions[54]
#define FC_GLX_SwapIntervalEXT                      s_glxFunctions[55]
#define FC_GLX_BindTexImageEXT                      s_glxFunctions[56]
#define FC_GLX_ReleaseTexImageEXT                   s_glxFunctions[57]
#define FC_GLX_GetAGPOffsetMESA                     s_glxFunctions[58]
#define FC_GLX_CopySubBufferMESA                    s_glxFunctions[59]
#define FC_GLX_CreateGLXPixmapMESA                  s_glxFunctions[60]
#define FC_GLX_QueryCurrentRendererIntegerMESA      s_glxFunctions[61]
#define FC_GLX_QueryCurrentRendererStringMESA       s_glxFunctions[62]
#define FC_GLX_QueryRendererIntegerMESA             s_glxFunctions[63]
#define FC_GLX_QueryRendererStringMESA              s_glxFunctions[64]
#define FC_GLX_ReleaseBuffersMESA                   s_glxFunctions[65]
#define FC_GLX_Set3DfxModeMESA                      s_glxFunctions[66]
#define FC_GLX_GetSwapIntervalMESA                  s_glxFunctions[67]
#define FC_GLX_SwapIntervalMESA                     s_glxFunctions[68]
#define FC_GLX_EnumerateVideoDevicesNV              s_glxFunctions[69]
#define FC_GLX_BindVideoDeviceNV                    s_glxFunctions[70]
#define FC_GLX_JoinSwapGroupNV                      s_glxFunctions[71]
#define FC_GLX_BindSwapBarrierNV                    s_glxFunctions[72]
#define FC_GLX_QuerySwapGroupNV                     s_glxFunctions[73]
#define FC_GLX_QueryMaxSwapGroupsNV                 s_glxFunctions[74]
#define FC_GLX_QueryFrameCountNV                    s_glxFunctions[75]
#define FC_GLX_ResetFrameCountNV                    s_glxFunctions[76]
#define FC_GLX_BindVideoCaptureDeviceNV             s_glxFunctions[77]
#define FC_GLX_EnumerateVideoCaptureDevicesNV       s_glxFunctions[78]
#define FC_GLX_LockVideoCaptureDeviceNV             s_glxFunctions[79]
#define FC_GLX_QueryVideoCaptureDeviceNV            s_glxFunctions[80]
#define FC_GLX_ReleaseVideoCaptureDeviceNV          s_glxFunctions[81]
#define FC_GLX_GetVideoDeviceNV                     s_glxFunctions[82]
#define FC_GLX_ReleaseVideoDeviceNV                 s_glxFunctions[83]
#define FC_GLX_BindVideoImageNV                     s_glxFunctions[84]
#define FC_GLX_ReleaseVideoImageNV                  s_glxFunctions[85]
#define FC_GLX_SendPbufferToVideoNV                 s_glxFunctions[86]
#define FC_GLX_GetVideoInfoNV                       s_glxFunctions[87]
#define FC_GLX_GetSyncValuesOML                     s_glxFunctions[88]
#define FC_GLX_GetMscRateOML                        s_glxFunctions[89]
#define FC_GLX_SwapBuffersMscOML                    s_glxFunctions[90]
#define FC_GLX_WaitForMscOML                        s_glxFunctions[91]
#define FC_GLX_WaitForSbcOML                        s_glxFunctions[92]
#define FC_GLX_GetFBConfigAttribSGIX                s_glxFunctions[93]
#define FC_GLX_ChooseFBConfigSGIX                   s_glxFunctions[94]
#define FC_GLX_CreateGLXPixmapWithConfigSGIX        s_glxFunctions[95]
#define FC_GLX_CreateContextWithConfigSGIX          s_glxFunctions[96]
#define FC_GLX_GetVisualFromFBConfigSGIX            s_glxFunctions[97]
#define FC_GLX_GetFBConfigFromVisualSGIX            s_glxFunctions[98]
#define FC_GLX_QueryHyperpipeNetworkSGIX            s_glxFunctions[99]
#define FC_GLX_HyperpipeConfigSGIX                  s_glxFunctions[100]
#define FC_GLX_QueryHyperpipeConfigSGIX             s_glxFunctions[101]
#define FC_GLX_DestroyHyperpipeConfigSGIX           s_glxFunctions[102]
#define FC_GLX_BindHyperpipeSGIX                    s_glxFunctions[103]
#define FC_GLX_QueryHyperpipeBestAttribSGIX         s_glxFunctions[104]
#define FC_GLX_HyperpipeAttribSGIX                  s_glxFunctions[105]
#define FC_GLX_QueryHyperpipeAttribSGIX             s_glxFunctions[106]
#define FC_GLX_CreateGLXPbufferSGIX                 s_glxFunctions[107]
#define FC_GLX_DestroyGLXPbufferSGIX                s_glxFunctions[108]
#define FC_GLX_QueryGLXPbufferSGIX                  s_glxFunctions[109]
#define FC_GLX_SelectEventSGIX                      s_glxFunctions[110]
#define FC_GLX_GetSelectedEventSGIX                 s_glxFunctions[111]
#define FC_GLX_BindSwapBarrierSGIX                  s_glxFunctions[112]
#define FC_GLX_QueryMaxSwapBarriersSGIX             s_glxFunctions[113]
#define FC_GLX_JoinSwapGroupSGIX                    s_glxFunctions[114]
#define FC_GLX_BindChannelToWindowSGIX              s_glxFunctions[115]
#define FC_GLX_ChannelRectSGIX                      s_glxFunctions[116]
#define FC_GLX_QueryChannelRectSGIX                 s_glxFunctions[117]
#define FC_GLX_QueryChannelDeltasSGIX               s_glxFunctions[118]
#define FC_GLX_ChannelRectSyncSGIX                  s_glxFunctions[119]
#define FC_GLX_CushionSGI                           s_glxFunctions[120]
#define FC_GLX_MakeCurrentReadSGI                   s_glxFunctions[121]
#define FC_GLX_GetCurrentReadDrawableSGI            s_glxFunctions[122]
#define FC_GLX_SwapIntervalSGI                      s_glxFunctions[123]
#define FC_GLX_GetVideoSyncSGI                      s_glxFunctions[124]
#define FC_GLX_WaitVideoSyncSGI                     s_glxFunctions[125]
#define FC_GLX_GetTransparentIndexSUN               s_glxFunctions[126]
#define FC_GLX_CopyBufferSubDataNV                  s_glxFunctions[127]
#define FC_GLX_NamedCopyBufferSubDataNV             s_glxFunctions[128]
#define FC_GLX_CopyImageSubDataNV                   s_glxFunctions[129]
#define FC_GLX_DelayBeforeSwapNV                    s_glxFunctions[130]

#ifndef GLX_GLXEXT_PROTOTYPES
#define  glXChooseVisual pPlatform_GL->mGLX.mglXChooseVisual
#define  glXCreateContext pPlatform_GL->mGLX.mglXCreateContext
#define  glXDestroyContext pPlatform_GL->mGLX.mglXDestroyContext
#define  glXMakeCurrent pPlatform_GL->mGLX.mglXMakeCurrent
#define  glXCopyContext pPlatform_GL->mGLX.mglXCopyContext
#define  glXSwapBuffers pPlatform_GL->mGLX.mglXSwapBuffers
#define  glXCreateGLXPixmap pPlatform_GL->mGLX.mglXCreateGLXPixmap
#define  glXDestroyGLXPixmap pPlatform_GL->mGLX.mglXDestroyGLXPixmap
#define  glXQueryExtension pPlatform_GL->mGLX.mglXQueryExtension
#define  glXQueryVersion pPlatform_GL->mGLX.mglXQueryVersion
#define  glXIsDirect pPlatform_GL->mGLX.mglXIsDirect
#define  glXGetConfig pPlatform_GL->mGLX.mglXGetConfig
#define  glXGetCurrentContext pPlatform_GL->mGLX.mglXGetCurrentContext
#define  glXGetCurrentDrawable pPlatform_GL->mGLX.mglXGetCurrentDrawable
#define  glXWaitGL pPlatform_GL->mGLX.mglXWaitGL
#define  glXWaitX pPlatform_GL->mGLX.mglXWaitX
#define  glXUseXFont pPlatform_GL->mGLX.mglXUseXFont
// 1.1
#define  glXQueryExtensionsString pPlatform_GL->mGLX.mglXQueryExtensionsString
#define  glXQueryServerString pPlatform_GL->mGLX.mglXQueryServerString
#define  glXGetClientString pPlatform_GL->mGLX.mglXGetClientString
// 1.2
#define  glXGetCurrentDisplay pPlatform_GL->mGLX.mglXGetCurrentDisplay
// 1.3
#define  glXChooseFBConfig pPlatform_GL->mGLX.mglXChooseFBConfig
#define  glXGetFBConfigAttrib pPlatform_GL->mGLX.mglXGetFBConfigAttrib
#define  glXGetFBConfigs pPlatform_GL->mGLX.mglXGetFBConfigs
#define  glXGetVisualFromFBConfig pPlatform_GL->mGLX.mglXGetVisualFromFBConfig
#define  glXCreateWindow pPlatform_GL->mGLX.mglXCreateWindow
#define  glXDestroyWindow pPlatform_GL->mGLX.mglXDestroyWindow
#define  glXCreatePixmap pPlatform_GL->mGLX.mglXCreatePixmap
#define  glXDestroyPixmap pPlatform_GL->mGLX.mglXDestroyPixmap
#define  glXCreatePbuffer pPlatform_GL->mGLX.mglXCreatePbuffer
#define  glXDestroyPbuffer pPlatform_GL->mGLX.mglXDestroyPbuffer
#define  glXQueryDrawable pPlatform_GL->mGLX.mglXQueryDrawable
#define  glXCreateNewContext pPlatform_GL->mGLX.mglXCreateNewContext
#define  glXMakeContextCurrent pPlatform_GL->mGLX.mglXMakeContextCurrent
#define  glXGetCurrentReadDrawable pPlatform_GL->mGLX.mglXGetCurrentReadDrawable
#define  glXQueryContext pPlatform_GL->mGLX.mglXQueryContext
#define  glXSelectEvent pPlatform_GL->mGLX.mglXSelectEvent
#define  glXGetSelectedEvent pPlatform_GL->mGLX.mglXGetSelectedEvent
// 1.4
#define  glXGetProcAddress pPlatform_GL->mGLX.mglXGetProcAddress
#endif //GLX_GLXEXT_PROTOTYPES

//EXT
#define glXGetProcAddressARB pPlatform_GL->mGLX.mglXGetProcAddressARB
#define glXCreateContextAttribsARB pPlatform_GL->mGLX.mglXCreateContextAttribsARB
#define glXSwapIntervalEXT pPlatform_GL->mGLX.mglXSwapIntervalEXT
#define glXSwapIntervalEXT pPlatform_GL->mGLX.mglXSwapIntervalEXT
#define glXSwapIntervalMESA pPlatform_GL->mGLX.mglXSwapIntervalMESA
#define glXSwapIntervalSGI pPlatform_GL->mGLX.mglXSwapIntervalSGI

/*
 * Tokens for glXChooseVisual and glXGetConfig:
 */
#define GLX_USE_GL		1
#define GLX_BUFFER_SIZE		2
#define GLX_LEVEL		3
#define GLX_RGBA		4
#define GLX_DOUBLEBUFFER	5
#define GLX_STEREO		6
#define GLX_AUX_BUFFERS		7
#define GLX_RED_SIZE		8
#define GLX_GREEN_SIZE		9
#define GLX_BLUE_SIZE		10
#define GLX_ALPHA_SIZE		11
#define GLX_DEPTH_SIZE		12
#define GLX_STENCIL_SIZE	13
#define GLX_ACCUM_RED_SIZE	14
#define GLX_ACCUM_GREEN_SIZE	15
#define GLX_ACCUM_BLUE_SIZE	16
#define GLX_ACCUM_ALPHA_SIZE	17

 /*
  * Error codes returned by glXGetConfig:
  */
#define GLX_BAD_SCREEN		1
#define GLX_BAD_ATTRIBUTE	2
#define GLX_NO_EXTENSION	3
#define GLX_BAD_VISUAL		4
#define GLX_BAD_CONTEXT		5
#define GLX_BAD_VALUE       	6
#define GLX_BAD_ENUM		7

  /*
   * GLX 1.1 and later:
   */
#define GLX_VENDOR		1
#define GLX_VERSION		2
#define GLX_EXTENSIONS 		3

   /*
	* GLX 1.3 and later:
	*/
#define GLX_CONFIG_CAVEAT		0x20
#define GLX_DONT_CARE			0xFFFFFFFF
#define GLX_X_VISUAL_TYPE		0x22
#define GLX_TRANSPARENT_TYPE		0x23
#define GLX_TRANSPARENT_INDEX_VALUE	0x24
#define GLX_TRANSPARENT_RED_VALUE	0x25
#define GLX_TRANSPARENT_GREEN_VALUE	0x26
#define GLX_TRANSPARENT_BLUE_VALUE	0x27
#define GLX_TRANSPARENT_ALPHA_VALUE	0x28
#define GLX_WINDOW_BIT			0x00000001
#define GLX_PIXMAP_BIT			0x00000002
#define GLX_PBUFFER_BIT			0x00000004
#define GLX_AUX_BUFFERS_BIT		0x00000010
#define GLX_FRONT_LEFT_BUFFER_BIT	0x00000001
#define GLX_FRONT_RIGHT_BUFFER_BIT	0x00000002
#define GLX_BACK_LEFT_BUFFER_BIT	0x00000004
#define GLX_BACK_RIGHT_BUFFER_BIT	0x00000008
#define GLX_DEPTH_BUFFER_BIT		0x00000020
#define GLX_STENCIL_BUFFER_BIT		0x00000040
#define GLX_ACCUM_BUFFER_BIT		0x00000080
#define GLX_NONE			0x8000
#define GLX_SLOW_CONFIG			0x8001
#define GLX_TRUE_COLOR			0x8002
#define GLX_DIRECT_COLOR		0x8003
#define GLX_PSEUDO_COLOR		0x8004
#define GLX_STATIC_COLOR		0x8005
#define GLX_GRAY_SCALE			0x8006
#define GLX_STATIC_GRAY			0x8007
#define GLX_TRANSPARENT_RGB		0x8008
#define GLX_TRANSPARENT_INDEX		0x8009
#define GLX_VISUAL_ID			0x800B
#define GLX_SCREEN			0x800C
#define GLX_NON_CONFORMANT_CONFIG	0x800D
#define GLX_DRAWABLE_TYPE		0x8010
#define GLX_RENDER_TYPE			0x8011
#define GLX_X_RENDERABLE		0x8012
#define GLX_FBCONFIG_ID			0x8013
#define GLX_RGBA_TYPE			0x8014
#define GLX_COLOR_INDEX_TYPE		0x8015
#define GLX_MAX_PBUFFER_WIDTH		0x8016
#define GLX_MAX_PBUFFER_HEIGHT		0x8017
#define GLX_MAX_PBUFFER_PIXELS		0x8018
#define GLX_PRESERVED_CONTENTS		0x801B
#define GLX_LARGEST_PBUFFER		0x801C
#define GLX_WIDTH			0x801D
#define GLX_HEIGHT			0x801E
#define GLX_EVENT_MASK			0x801F
#define GLX_DAMAGED			0x8020
#define GLX_SAVED			0x8021
#define GLX_WINDOW			0x8022
#define GLX_PBUFFER			0x8023
#define GLX_PBUFFER_HEIGHT              0x8040
#define GLX_PBUFFER_WIDTH               0x8041
#define GLX_RGBA_BIT			0x00000001
#define GLX_COLOR_INDEX_BIT		0x00000002
#define GLX_PBUFFER_CLOBBER_MASK	0x08000000

	/*
	 * GLX 1.4 and later:
	 */
#define GLX_SAMPLE_BUFFERS              0x186a0 /*100000*/
#define GLX_SAMPLES                     0x186a1 /*100001*/

typedef XID GLXFBConfigID;
typedef struct __GLXFBConfigRec* GLXFBConfig;
typedef XID GLXContextID;
typedef struct __GLXcontextRec* GLXContext;
typedef XID GLXPixmap;
typedef XID GLXDrawable;
typedef XID GLXWindow;
typedef XID GLXPbuffer;
typedef void (APIENTRY* __GLXextFuncPtr)(void);
typedef XID GLXVideoCaptureDeviceNV;
typedef unsigned int GLXVideoDeviceNV;
typedef XID GLXVideoSourceSGIX;
typedef XID GLXFBConfigIDSGIX;
typedef struct __GLXFBConfigRec* GLXFBConfigSGIX;
typedef XID GLXPbufferSGIX;

typedef struct {
	int event_type;      /* GLX_DAMAGED or GLX_SAVED */
	int draw_type;       /* GLX_WINDOW or GLX_PBUFFER */
	unsigned long serial;       /* # of last request processed by server */
	Bool send_event;     /* true if this came for SendEvent request */
	Display* display;    /* display the event was read from */
	GLXDrawable drawable;       /* XID of Drawable */
	unsigned int buffer_mask;   /* mask indicating which buffers are affected */
	unsigned int aux_buffer;    /* which aux buffer was affected */
	int x, y;
	int width, height;
	int count;    /* if nonzero, at least this many more */
} GLXPbufferClobberEvent;
typedef struct {
	int type;
	unsigned long serial;       /* # of last request processed by server */
	Bool send_event;     /* true if this came from a SendEvent request */
	Display* display;    /* Display the event was read from */
	GLXDrawable drawable;       /* drawable on which event was requested in event mask */
	int event_type;
	int64_t ust;
	int64_t msc;
	int64_t sbc;
} GLXBufferSwapComplete;
typedef union __GLXEvent {
	GLXPbufferClobberEvent glxpbufferclobber;
	GLXBufferSwapComplete glxbufferswapcomplete;
	long pad[24];
} GLXEvent;
typedef struct {
	int type;
	unsigned long serial;
	Bool send_event;
	Display* display;
	int extension;
	int evtype;
	GLXDrawable window;
	Bool stereo_tree;
} GLXStereoNotifyEventEXT;
typedef struct {
	int type;
	unsigned long serial;   /* # of last request processed by server */
	Bool send_event; /* true if this came for SendEvent request */
	Display* display;       /* display the event was read from */
	GLXDrawable drawable;   /* i.d. of Drawable */
	int event_type;  /* GLX_DAMAGED_SGIX or GLX_SAVED_SGIX */
	int draw_type;   /* GLX_WINDOW_SGIX or GLX_PBUFFER_SGIX */
	unsigned int mask;      /* mask indicating which buffers are affected*/
	int x, y;
	int width, height;
	int count;       /* if nonzero, at least this many more */
} GLXBufferClobberEventSGIX;
typedef struct {
	char    pipeName[80]; /* Should be [GLX_HYPERPIPE_PIPE_NAME_LENGTH_SGIX] */
	int     networkId;
} GLXHyperpipeNetworkSGIX;
typedef struct {
	char    pipeName[80]; /* Should be [GLX_HYPERPIPE_PIPE_NAME_LENGTH_SGIX] */
	int     channel;
	unsigned int participationType;
	int     timeSlice;
} GLXHyperpipeConfigSGIX;
typedef struct {
	char pipeName[80]; /* Should be [GLX_HYPERPIPE_PIPE_NAME_LENGTH_SGIX] */
	int srcXOrigin, srcYOrigin, srcWidth, srcHeight;
	int destXOrigin, destYOrigin, destWidth, destHeight;
} GLXPipeRect;
typedef struct {
	char pipeName[80]; /* Should be [GLX_HYPERPIPE_PIPE_NAME_LENGTH_SGIX] */
	int XOrigin, YOrigin, maxHeight, maxWidth;
} GLXPipeRectLimits;

#ifndef GLX_VERSION_1_0
#define GLX_VERSION_1_0 1
typedef XVisualInfo* (APIENTRYP PFNGLXCHOOSEVISUALPROC)(Display* dpy, int screen, int* attribList);
typedef GLXContext(APIENTRYP PFNGLXCREATECONTEXTPROC)(Display* dpy, XVisualInfo* vis, GLXContext shareList, Bool direct);
typedef void (APIENTRYP PFNGLXDESTROYCONTEXTPROC)(Display* dpy, GLXContext ctx);
typedef Bool(APIENTRYP PFNGLXMAKECURRENTPROC)(Display* dpy, GLXDrawable drawable, GLXContext ctx);
typedef void (APIENTRYP PFNGLXCOPYCONTEXTPROC)(Display* dpy, GLXContext src, GLXContext dst, unsigned long mask);
typedef void (APIENTRYP PFNGLXSWAPBUFFERSPROC)(Display* dpy, GLXDrawable drawable);
typedef GLXPixmap(APIENTRYP PFNGLXCREATEGLXPIXMAPPROC)(Display* dpy, XVisualInfo* visual, Pixmap pixmap);
typedef void (APIENTRYP PFNGLXDESTROYGLXPIXMAPPROC)(Display* dpy, GLXPixmap pixmap);
typedef Bool(APIENTRYP PFNGLXQUERYEXTENSIONPROC)(Display* dpy, int* errorb, int* event);
typedef Bool(APIENTRYP PFNGLXQUERYVERSIONPROC)(Display* dpy, int* maj, int* min);
typedef Bool(APIENTRYP PFNGLXISDIRECTPROC)(Display* dpy, GLXContext ctx);
typedef int (APIENTRYP PFNGLXGETCONFIGPROC)(Display* dpy, XVisualInfo* visual, int attrib, int* value);
typedef GLXContext(APIENTRYP PFNGLXGETCURRENTCONTEXTPROC)(void);
typedef GLXDrawable(APIENTRYP PFNGLXGETCURRENTDRAWABLEPROC)(void);
typedef void (APIENTRYP PFNGLXWAITGLPROC)(void);
typedef void (APIENTRYP PFNGLXWAITXPROC)(void);
typedef void (APIENTRYP PFNGLXUSEXFONTPROC)(Font font, int first, int count, int list);
#endif
#ifndef GLX_VERSION_1_1
#define GLX_VERSION_1_1 1
typedef const char* (APIENTRYP PFNGLXQUERYEXTENSIONSSTRINGPROC)(Display* dpy, int screen);
typedef const char* (APIENTRYP PFNGLXQUERYSERVERSTRINGPROC)(Display* dpy, int screen, int name);
typedef const char* (APIENTRYP PFNGLXGETCLIENTSTRINGPROC)(Display* dpy, int name);
#endif
#ifndef GLX_VERSION_1_2
#define GLX_VERSION_1_2 1
typedef Display* (APIENTRYP PFNGLXGETCURRENTDISPLAYPROC)(void);
#endif
#ifndef GLX_VERSION_1_3
#define GLX_VERSION_1_3 1
typedef GLXFBConfig* (APIENTRYP PFNGLXGETFBCONFIGSPROC)(Display* dpy, int screen, int* nelements);
typedef GLXFBConfig* (APIENTRYP PFNGLXCHOOSEFBCONFIGPROC)(Display* dpy, int screen, const int* attrib_list, int* nelements);
typedef int (APIENTRYP PFNGLXGETFBCONFIGATTRIBPROC)(Display* dpy, GLXFBConfig config, int attribute, int* value);
typedef XVisualInfo* (APIENTRYP PFNGLXGETVISUALFROMFBCONFIGPROC)(Display* dpy, GLXFBConfig config);
typedef GLXWindow(APIENTRYP PFNGLXCREATEWINDOWPROC)(Display* dpy, GLXFBConfig config, Window win, const int* attrib_list);
typedef void (APIENTRYP PFNGLXDESTROYWINDOWPROC)(Display* dpy, GLXWindow win);
typedef GLXPixmap(APIENTRYP PFNGLXCREATEPIXMAPPROC)(Display* dpy, GLXFBConfig config, Pixmap pixmap, const int* attrib_list);
typedef void (APIENTRYP PFNGLXDESTROYPIXMAPPROC)(Display* dpy, GLXPixmap pixmap);
typedef GLXPbuffer(APIENTRYP PFNGLXCREATEPBUFFERPROC)(Display* dpy, GLXFBConfig config, const int* attrib_list);
typedef void (APIENTRYP PFNGLXDESTROYPBUFFERPROC)(Display* dpy, GLXPbuffer pbuf);
typedef void (APIENTRYP PFNGLXQUERYDRAWABLEPROC)(Display* dpy, GLXDrawable draw, int attribute, unsigned int* value);
typedef GLXContext(APIENTRYP PFNGLXCREATENEWCONTEXTPROC)(Display* dpy, GLXFBConfig config, int render_type, GLXContext share_list, Bool direct);
typedef Bool(APIENTRYP PFNGLXMAKECONTEXTCURRENTPROC)(Display* dpy, GLXDrawable draw, GLXDrawable read, GLXContext ctx);
typedef GLXDrawable(APIENTRYP PFNGLXGETCURRENTREADDRAWABLEPROC)(void);
typedef int (APIENTRYP PFNGLXQUERYCONTEXTPROC)(Display* dpy, GLXContext ctx, int attribute, int* value);
typedef void (APIENTRYP PFNGLXSELECTEVENTPROC)(Display* dpy, GLXDrawable draw, unsigned long event_mask);
typedef void (APIENTRYP PFNGLXGETSELECTEDEVENTPROC)(Display* dpy, GLXDrawable draw, unsigned long* event_mask);
#endif
#ifndef GLX_VERSION_1_4
#define GLX_VERSION_1_4 1
typedef __GLXextFuncPtr(APIENTRYP PFNGLXGETPROCADDRESSPROC)(const GLubyte* procName);
#endif

#define GLX_SAMPLE_BUFFERS_3DFX 0x8050
#define GLX_SAMPLES_3DFX 0x8051
#define GLX_GPU_VENDOR_AMD 0x1F00
#define GLX_GPU_RENDERER_STRING_AMD 0x1F01
#define GLX_GPU_OPENGL_VERSION_STRING_AMD 0x1F02
#define GLX_GPU_FASTEST_TARGET_GPUS_AMD 0x21A2
#define GLX_GPU_RAM_AMD 0x21A3
#define GLX_GPU_CLOCK_AMD 0x21A4
#define GLX_GPU_NUM_PIPES_AMD 0x21A5
#define GLX_GPU_NUM_SIMD_AMD 0x21A6
#define GLX_GPU_NUM_RB_AMD 0x21A7
#define GLX_GPU_NUM_SPI_AMD 0x21A8
#define GLX_CONTEXT_RELEASE_BEHAVIOR_ARB 0x2097
#define GLX_CONTEXT_RELEASE_BEHAVIOR_NONE_ARB 0
#define GLX_CONTEXT_RELEASE_BEHAVIOR_FLUSH_ARB 0x2098
#define GLX_CONTEXT_DEBUG_BIT_ARB 0x00000001
#define GLX_CONTEXT_FORWARD_COMPATIBLE_BIT_ARB 0x00000002
#define GLX_CONTEXT_MAJOR_VERSION_ARB 0x2091
#define GLX_CONTEXT_MINOR_VERSION_ARB 0x2092
#define GLX_CONTEXT_FLAGS_ARB 0x2094
#define GLX_CONTEXT_OPENGL_NO_ERROR_ARB 0x31B3
#define GLX_CONTEXT_CORE_PROFILE_BIT_ARB 0x00000001
#define GLX_CONTEXT_COMPATIBILITY_PROFILE_BIT_ARB 0x00000002
#define GLX_CONTEXT_PROFILE_MASK_ARB 0x9126
#define GLX_CONTEXT_ROBUST_ACCESS_BIT_ARB 0x00000004
#define GLX_LOSE_CONTEXT_ON_RESET_ARB 0x8252
#define GLX_CONTEXT_RESET_NOTIFICATION_STRATEGY_ARB 0x8256
#define GLX_NO_RESET_NOTIFICATION_ARB 0x8261
#define GLX_RGBA_FLOAT_TYPE_ARB 0x20B9
#define GLX_RGBA_FLOAT_BIT_ARB 0x00000004
#define GLX_FRAMEBUFFER_SRGB_CAPABLE_ARB 0x20B2
#define GLX_SAMPLE_BUFFERS_ARB 100000
#define GLX_SAMPLES_ARB 100001
#define GLX_CONTEXT_RESET_ISOLATION_BIT_ARB 0x00000008
#define GLX_CONTEXT_ALLOW_BUFFER_BYTE_ORDER_MISMATCH_ARB 0x2095
#define GLX_BACK_BUFFER_AGE_EXT 0x20F4
#define GLX_CONTEXT_PRIORITY_LEVEL_EXT 0x3100
#define GLX_CONTEXT_PRIORITY_HIGH_EXT 0x3101
#define GLX_CONTEXT_PRIORITY_MEDIUM_EXT 0x3102
#define GLX_CONTEXT_PRIORITY_LOW_EXT 0x3103
#define GLX_CONTEXT_ES2_PROFILE_BIT_EXT 0x00000004
#define GLX_CONTEXT_ES_PROFILE_BIT_EXT 0x00000004
#define GLX_RGBA_UNSIGNED_FLOAT_TYPE_EXT 0x20B1
#define GLX_RGBA_UNSIGNED_FLOAT_BIT_EXT 0x00000008
#define GLX_FRAMEBUFFER_SRGB_CAPABLE_EXT 0x20B2
#define GLX_SHARE_CONTEXT_EXT 0x800A
#define GLX_VISUAL_ID_EXT 0x800B
#define GLX_SCREEN_EXT 0x800C
#define GLX_VENDOR_NAMES_EXT 0x20F6
#define GLX_STEREO_TREE_EXT 0x20F5
#define GLX_STEREO_NOTIFY_MASK_EXT 0x00000001
#define GLX_STEREO_NOTIFY_EXT 0x00000000
#define GLX_SWAP_INTERVAL_EXT 0x20F1
#define GLX_MAX_SWAP_INTERVAL_EXT 0x20F2
#define GLX_LATE_SWAPS_TEAR_EXT 0x20F3
#define GLX_TEXTURE_1D_BIT_EXT 0x00000001
#define GLX_TEXTURE_2D_BIT_EXT 0x00000002
#define GLX_TEXTURE_RECTANGLE_BIT_EXT 0x00000004
#define GLX_BIND_TO_TEXTURE_RGB_EXT 0x20D0
#define GLX_BIND_TO_TEXTURE_RGBA_EXT 0x20D1
#define GLX_BIND_TO_MIPMAP_TEXTURE_EXT 0x20D2
#define GLX_BIND_TO_TEXTURE_TARGETS_EXT 0x20D3
#define GLX_Y_INVERTED_EXT 0x20D4
#define GLX_TEXTURE_FORMAT_EXT 0x20D5
#define GLX_TEXTURE_TARGET_EXT 0x20D6
#define GLX_MIPMAP_TEXTURE_EXT 0x20D7
#define GLX_TEXTURE_FORMAT_NONE_EXT 0x20D8
#define GLX_TEXTURE_FORMAT_RGB_EXT 0x20D9
#define GLX_TEXTURE_FORMAT_RGBA_EXT 0x20DA
#define GLX_TEXTURE_1D_EXT 0x20DB
#define GLX_TEXTURE_2D_EXT 0x20DC
#define GLX_TEXTURE_RECTANGLE_EXT 0x20DD
#define GLX_FRONT_LEFT_EXT 0x20DE
#define GLX_FRONT_RIGHT_EXT 0x20DF
#define GLX_BACK_LEFT_EXT 0x20E0
#define GLX_BACK_RIGHT_EXT 0x20E1
#define GLX_FRONT_EXT 0x20DE
#define GLX_BACK_EXT 0x20E0
#define GLX_AUX0_EXT 0x20E2
#define GLX_AUX1_EXT 0x20E3
#define GLX_AUX2_EXT 0x20E4
#define GLX_AUX3_EXT 0x20E5
#define GLX_AUX4_EXT 0x20E6
#define GLX_AUX5_EXT 0x20E7
#define GLX_AUX6_EXT 0x20E8
#define GLX_AUX7_EXT 0x20E9
#define GLX_AUX8_EXT 0x20EA
#define GLX_AUX9_EXT 0x20EB
#define GLX_X_VISUAL_TYPE_EXT 0x22
#define GLX_TRANSPARENT_TYPE_EXT 0x23
#define GLX_TRANSPARENT_INDEX_VALUE_EXT 0x24
#define GLX_TRANSPARENT_RED_VALUE_EXT 0x25
#define GLX_TRANSPARENT_GREEN_VALUE_EXT 0x26
#define GLX_TRANSPARENT_BLUE_VALUE_EXT 0x27
#define GLX_TRANSPARENT_ALPHA_VALUE_EXT 0x28
#define GLX_NONE_EXT 0x8000
#define GLX_TRUE_COLOR_EXT 0x8002
#define GLX_DIRECT_COLOR_EXT 0x8003
#define GLX_PSEUDO_COLOR_EXT 0x8004
#define GLX_STATIC_COLOR_EXT 0x8005
#define GLX_GRAY_SCALE_EXT 0x8006
#define GLX_STATIC_GRAY_EXT 0x8007
#define GLX_TRANSPARENT_RGB_EXT 0x8008
#define GLX_TRANSPARENT_INDEX_EXT 0x8009
#define GLX_VISUAL_CAVEAT_EXT 0x20
#define GLX_SLOW_VISUAL_EXT 0x8001
#define GLX_NON_CONFORMANT_VISUAL_EXT 0x800D
#define GLX_BUFFER_SWAP_COMPLETE_INTEL_MASK 0x04000000
#define GLX_EXCHANGE_COMPLETE_INTEL 0x8180
#define GLX_COPY_COMPLETE_INTEL 0x8181
#define GLX_FLIP_COMPLETE_INTEL 0x8182
#define GLX_RENDERER_VENDOR_ID_MESA 0x8183
#define GLX_RENDERER_DEVICE_ID_MESA 0x8184
#define GLX_RENDERER_VERSION_MESA 0x8185
#define GLX_RENDERER_ACCELERATED_MESA 0x8186
#define GLX_RENDERER_VIDEO_MEMORY_MESA 0x8187
#define GLX_RENDERER_UNIFIED_MEMORY_ARCHITECTURE_MESA 0x8188
#define GLX_RENDERER_PREFERRED_PROFILE_MESA 0x8189
#define GLX_RENDERER_OPENGL_CORE_PROFILE_VERSION_MESA 0x818A
#define GLX_RENDERER_OPENGL_COMPATIBILITY_PROFILE_VERSION_MESA 0x818B
#define GLX_RENDERER_OPENGL_ES_PROFILE_VERSION_MESA 0x818C
#define GLX_RENDERER_OPENGL_ES2_PROFILE_VERSION_MESA 0x818D
#define GLX_3DFX_WINDOW_MODE_MESA 0x1
#define GLX_3DFX_FULLSCREEN_MODE_MESA 0x2
#define GLX_FLOAT_COMPONENTS_NV 0x20B0
#define GLX_CONTEXT_MULTIGPU_ATTRIB_NV 0x20AA
#define GLX_CONTEXT_MULTIGPU_ATTRIB_SINGLE_NV 0x20AB
#define GLX_CONTEXT_MULTIGPU_ATTRIB_AFR_NV 0x20AC
#define GLX_CONTEXT_MULTIGPU_ATTRIB_MULTICAST_NV 0x20AD
#define GLX_CONTEXT_MULTIGPU_ATTRIB_MULTI_DISPLAY_MULTICAST_NV 0x20AE
#define GLX_COVERAGE_SAMPLES_NV 100001
#define GLX_COLOR_SAMPLES_NV 0x20B3
#define GLX_NUM_VIDEO_SLOTS_NV 0x20F0
#define GLX_GENERATE_RESET_ON_VIDEO_MEMORY_PURGE_NV 0x20F7
#define GLX_DEVICE_ID_NV 0x20CD
#define GLX_UNIQUE_ID_NV 0x20CE
#define GLX_NUM_VIDEO_CAPTURE_SLOTS_NV 0x20CF
#define GLX_VIDEO_OUT_COLOR_NV 0x20C3
#define GLX_VIDEO_OUT_ALPHA_NV 0x20C4
#define GLX_VIDEO_OUT_DEPTH_NV 0x20C5
#define GLX_VIDEO_OUT_COLOR_AND_ALPHA_NV 0x20C6
#define GLX_VIDEO_OUT_COLOR_AND_DEPTH_NV 0x20C7
#define GLX_VIDEO_OUT_FRAME_NV 0x20C8
#define GLX_VIDEO_OUT_FIELD_1_NV 0x20C9
#define GLX_VIDEO_OUT_FIELD_2_NV 0x20CA
#define GLX_VIDEO_OUT_STACKED_FIELDS_1_2_NV 0x20CB
#define GLX_VIDEO_OUT_STACKED_FIELDS_2_1_NV 0x20CC
#define GLX_SWAP_METHOD_OML 0x8060
#define GLX_SWAP_EXCHANGE_OML 0x8061
#define GLX_SWAP_COPY_OML 0x8062
#define GLX_SWAP_UNDEFINED_OML 0x8063
#define GLX_BLENDED_RGBA_SGIS 0x8025
#define GLX_SAMPLE_BUFFERS_SGIS 100000
#define GLX_SAMPLES_SGIS 100001
#define GLX_MULTISAMPLE_SUB_RECT_WIDTH_SGIS 0x8026
#define GLX_MULTISAMPLE_SUB_RECT_HEIGHT_SGIS 0x8027
#define GLX_DIGITAL_MEDIA_PBUFFER_SGIX 0x8024
#define GLX_WINDOW_BIT_SGIX 0x00000001
#define GLX_PIXMAP_BIT_SGIX 0x00000002
#define GLX_RGBA_BIT_SGIX 0x00000001
#define GLX_COLOR_INDEX_BIT_SGIX 0x00000002
#define GLX_DRAWABLE_TYPE_SGIX 0x8010
#define GLX_RENDER_TYPE_SGIX 0x8011
#define GLX_X_RENDERABLE_SGIX 0x8012
#define GLX_FBCONFIG_ID_SGIX 0x8013
#define GLX_RGBA_TYPE_SGIX 0x8014
#define GLX_COLOR_INDEX_TYPE_SGIX 0x8015
#define GLX_HYPERPIPE_PIPE_NAME_LENGTH_SGIX 80
#define GLX_BAD_HYPERPIPE_CONFIG_SGIX 91
#define GLX_BAD_HYPERPIPE_SGIX 92
#define GLX_HYPERPIPE_DISPLAY_PIPE_SGIX 0x00000001
#define GLX_HYPERPIPE_RENDER_PIPE_SGIX 0x00000002
#define GLX_PIPE_RECT_SGIX 0x00000001
#define GLX_PIPE_RECT_LIMITS_SGIX 0x00000002
#define GLX_HYPERPIPE_STEREO_SGIX 0x00000003
#define GLX_HYPERPIPE_PIXEL_AVERAGE_SGIX 0x00000004
#define GLX_HYPERPIPE_ID_SGIX 0x8030
#define GLX_PBUFFER_BIT_SGIX 0x00000004
#define GLX_BUFFER_CLOBBER_MASK_SGIX 0x08000000
#define GLX_FRONT_LEFT_BUFFER_BIT_SGIX 0x00000001
#define GLX_FRONT_RIGHT_BUFFER_BIT_SGIX 0x00000002
#define GLX_BACK_LEFT_BUFFER_BIT_SGIX 0x00000004
#define GLX_BACK_RIGHT_BUFFER_BIT_SGIX 0x00000008
#define GLX_AUX_BUFFERS_BIT_SGIX 0x00000010
#define GLX_DEPTH_BUFFER_BIT_SGIX 0x00000020
#define GLX_STENCIL_BUFFER_BIT_SGIX 0x00000040
#define GLX_ACCUM_BUFFER_BIT_SGIX 0x00000080
#define GLX_SAMPLE_BUFFERS_BIT_SGIX 0x00000100
#define GLX_MAX_PBUFFER_WIDTH_SGIX 0x8016
#define GLX_MAX_PBUFFER_HEIGHT_SGIX 0x8017
#define GLX_MAX_PBUFFER_PIXELS_SGIX 0x8018
#define GLX_OPTIMAL_PBUFFER_WIDTH_SGIX 0x8019
#define GLX_OPTIMAL_PBUFFER_HEIGHT_SGIX 0x801A
#define GLX_PRESERVED_CONTENTS_SGIX 0x801B
#define GLX_LARGEST_PBUFFER_SGIX 0x801C
#define GLX_WIDTH_SGIX 0x801D
#define GLX_HEIGHT_SGIX 0x801E
#define GLX_EVENT_MASK_SGIX 0x801F
#define GLX_DAMAGED_SGIX 0x8020
#define GLX_SAVED_SGIX 0x8021
#define GLX_WINDOW_SGIX 0x8022
#define GLX_PBUFFER_SGIX 0x8023
#define GLX_SYNC_FRAME_SGIX 0x00000000
#define GLX_SYNC_SWAP_SGIX 0x00000001
#define GLX_VISUAL_SELECT_GROUP_SGIX 0x8028
#ifndef GLX_3DFX_multisample
#define GLX_3DFX_multisample 1
#endif
#ifndef GLX_AMD_gpu_association
#define GLX_AMD_gpu_association 1
typedef unsigned int (APIENTRYP PFNGLXGETGPUIDSAMDPROC)(unsigned int maxCount, unsigned int* ids);
typedef int (APIENTRYP PFNGLXGETGPUINFOAMDPROC)(unsigned int id, int property, GLenum dataType, unsigned int mSize, void* data);
typedef unsigned int (APIENTRYP PFNGLXGETCONTEXTGPUIDAMDPROC)(GLXContext ctx);
typedef GLXContext(APIENTRYP PFNGLXCREATEASSOCIATEDCONTEXTAMDPROC)(unsigned int id, GLXContext share_list);
typedef GLXContext(APIENTRYP PFNGLXCREATEASSOCIATEDCONTEXTATTRIBSAMDPROC)(unsigned int id, GLXContext share_context, const int* attribList);
typedef Bool(APIENTRYP PFNGLXDELETEASSOCIATEDCONTEXTAMDPROC)(GLXContext ctx);
typedef Bool(APIENTRYP PFNGLXMAKEASSOCIATEDCONTEXTCURRENTAMDPROC)(GLXContext ctx);
typedef GLXContext(APIENTRYP PFNGLXGETCURRENTASSOCIATEDCONTEXTAMDPROC)(void);
typedef void (APIENTRYP PFNGLXBLITCONTEXTFRAMEBUFFERAMDPROC)(GLXContext dstCtx, GLint srcX0, GLint srcY0, GLint srcX1, GLint srcY1, GLint dstX0, GLint dstY0, GLint dstX1, GLint dstY1, GLbitfield mask, GLenum filter);
#endif
#ifndef GLX_ARB_context_flush_control
#define GLX_ARB_context_flush_control 1
#endif
#ifndef GLX_ARB_create_context
#define GLX_ARB_create_context 1
typedef GLXContext(APIENTRYP PFNGLXCREATECONTEXTATTRIBSARBPROC)(Display* dpy, GLXFBConfig config, GLXContext share_context, Bool direct, const int* attrib_list);
#endif
#ifndef GLX_ARB_create_context_no_error
#define GLX_ARB_create_context_no_error 1
#endif
#ifndef GLX_ARB_create_context_profile
#define GLX_ARB_create_context_profile 1
#endif
#ifndef GLX_ARB_create_context_robustness
#define GLX_ARB_create_context_robustness 1
#endif
#ifndef GLX_ARB_fbconfig_float
#define GLX_ARB_fbconfig_float 1
#endif
#ifndef GLX_ARB_framebuffer_sRGB
#define GLX_ARB_framebuffer_sRGB 1
#endif
#ifndef GLX_ARB_get_proc_address
#define GLX_ARB_get_proc_address 1
typedef __GLXextFuncPtr(APIENTRYP PFNGLXGETPROCADDRESSARBPROC)(const GLubyte* procName);
#endif
#ifndef GLX_ARB_multisample
#define GLX_ARB_multisample 1
#endif
#ifndef GLX_ARB_robustness_application_isolation
#define GLX_ARB_robustness_application_isolation 1
#endif
#ifndef GLX_ARB_robustness_share_group_isolation
#define GLX_ARB_robustness_share_group_isolation 1
#endif
#ifndef GLX_ARB_vertex_buffer_object
#define GLX_ARB_vertex_buffer_object 1
#endif
#ifndef GLX_EXT_buffer_age
#define GLX_EXT_buffer_age 1
#endif
#ifndef GLX_EXT_context_priority
#define GLX_EXT_context_priority 1
#endif
#ifndef GLX_EXT_create_context_es2_profile
#define GLX_EXT_create_context_es2_profile 1
#endif
#ifndef GLX_EXT_create_context_es_profile
#define GLX_EXT_create_context_es_profile 1
#endif
#ifndef GLX_EXT_fbconfig_packed_float
#define GLX_EXT_fbconfig_packed_float 1
#endif
#ifndef GLX_EXT_framebuffer_sRGB
#define GLX_EXT_framebuffer_sRGB 1
#endif
#ifndef GLX_EXT_get_drawable_type
#define GLX_EXT_get_drawable_type 1
#endif
#ifndef GLX_EXT_import_context
#define GLX_EXT_import_context 1
typedef Display* (APIENTRYP PFNGLXGETCURRENTDISPLAYEXTPROC)(void);
typedef int (APIENTRYP PFNGLXQUERYCONTEXTINFOEXTPROC)(Display* dpy, GLXContext context, int attribute, int* value);
typedef GLXContextID(APIENTRYP PFNGLXGETCONTEXTIDEXTPROC)(const GLXContext context);
typedef GLXContext(APIENTRYP PFNGLXIMPORTCONTEXTEXTPROC)(Display* dpy, GLXContextID contextID);
typedef void (APIENTRYP PFNGLXFREECONTEXTEXTPROC)(Display* dpy, GLXContext context);
#endif
#ifndef GLX_EXT_libglvnd
#define GLX_EXT_libglvnd 1
#endif
#ifndef GLX_EXT_no_config_context
#define GLX_EXT_no_config_context 1
#endif
#ifndef GLX_EXT_stereo_tree
#define GLX_EXT_stereo_tree 1
#endif
#ifndef GLX_EXT_swap_control
#define GLX_EXT_swap_control 1
typedef void (APIENTRYP PFNGLXSWAPINTERVALEXTPROC)(Display* dpy, GLXDrawable drawable, int interval);
#endif
#ifndef GLX_EXT_swap_control_tear
#define GLX_EXT_swap_control_tear 1
#endif
#ifndef GLX_EXT_texture_from_pixmap
#define GLX_EXT_texture_from_pixmap 1
typedef void (APIENTRYP PFNGLXBINDTEXIMAGEEXTPROC)(Display* dpy, GLXDrawable drawable, int buffer, const int* attrib_list);
typedef void (APIENTRYP PFNGLXRELEASETEXIMAGEEXTPROC)(Display* dpy, GLXDrawable drawable, int buffer);
#endif
#ifndef GLX_EXT_visual_info
#define GLX_EXT_visual_info 1
#endif
#ifndef GLX_EXT_visual_rating
#define GLX_EXT_visual_rating 1
#endif
#ifndef GLX_INTEL_swap_event
#define GLX_INTEL_swap_event 1
#endif
#ifndef GLX_MESA_agp_offset
#define GLX_MESA_agp_offset 1
typedef unsigned int (APIENTRYP PFNGLXGETAGPOFFSETMESAPROC)(const void* pointer);
#endif
#ifndef GLX_MESA_copy_sub_buffer
#define GLX_MESA_copy_sub_buffer 1
typedef void (APIENTRYP PFNGLXCOPYSUBBUFFERMESAPROC)(Display* dpy, GLXDrawable drawable, int x, int y, int width, int height);
#endif
#ifndef GLX_MESA_pixmap_colormap
#define GLX_MESA_pixmap_colormap 1
typedef GLXPixmap(APIENTRYP PFNGLXCREATEGLXPIXMAPMESAPROC)(Display* dpy, XVisualInfo* visual, Pixmap pixmap, Colormap cmap);
#endif
#ifndef GLX_MESA_query_renderer
#define GLX_MESA_query_renderer 1
typedef Bool(APIENTRYP PFNGLXQUERYCURRENTRENDERERINTEGERMESAPROC)(int attribute, unsigned int* value);
typedef const char* (APIENTRYP PFNGLXQUERYCURRENTRENDERERSTRINGMESAPROC)(int attribute);
typedef Bool(APIENTRYP PFNGLXQUERYRENDERERINTEGERMESAPROC)(Display* dpy, int screen, int renderer, int attribute, unsigned int* value);
typedef const char* (APIENTRYP PFNGLXQUERYRENDERERSTRINGMESAPROC)(Display* dpy, int screen, int renderer, int attribute);
#endif
#ifndef GLX_MESA_release_buffers
#define GLX_MESA_release_buffers 1
typedef Bool(APIENTRYP PFNGLXRELEASEBUFFERSMESAPROC)(Display* dpy, GLXDrawable drawable);
#endif
#ifndef GLX_MESA_set_3dfx_mode
#define GLX_MESA_set_3dfx_mode 1
typedef GLboolean(APIENTRYP PFNGLXSET3DFXMODEMESAPROC)(GLint mode);
#endif
#ifndef GLX_MESA_swap_control
#define GLX_MESA_swap_control 1
typedef int (APIENTRYP PFNGLXGETSWAPINTERVALMESAPROC)(void);
typedef int (APIENTRYP PFNGLXSWAPINTERVALMESAPROC)(unsigned int interval);
#endif
#ifndef GLX_NV_copy_buffer
#define GLX_NV_copy_buffer 1
typedef void (APIENTRYP PFNGLXCOPYBUFFERSUBDATANVPROC)(Display* dpy, GLXContext readCtx, GLXContext writeCtx, GLenum readTarget, GLenum writeTarget, GLintptr readOffset, GLintptr writeOffset, GLsizeiptr mSize);
typedef void (APIENTRYP PFNGLXNAMEDCOPYBUFFERSUBDATANVPROC)(Display* dpy, GLXContext readCtx, GLXContext writeCtx, GLuint readBuffer, GLuint writeBuffer, GLintptr readOffset, GLintptr writeOffset, GLsizeiptr mSize);

#endif
#ifndef GLX_NV_copy_image
#define GLX_NV_copy_image 1
typedef void (APIENTRYP PFNGLXCOPYIMAGESUBDATANVPROC)(Display* dpy, GLXContext srcCtx, GLuint srcName, GLenum srcTarget, GLint srcLevel, GLint srcX, GLint srcY, GLint srcZ, GLXContext dstCtx, GLuint dstName, GLenum dstTarget, GLint dstLevel, GLint dstX, GLint dstY, GLint dstZ, GLsizei width, GLsizei height, GLsizei depth);
#endif
#ifndef GLX_NV_delay_before_swap
#define GLX_NV_delay_before_swap 1
typedef Bool(APIENTRYP PFNGLXDELAYBEFORESWAPNVPROC)(Display* dpy, GLXDrawable drawable, GLfloat seconds);
#endif
#ifndef GLX_NV_float_buffer
#define GLX_NV_float_buffer 1
#endif
#ifndef GLX_NV_multigpu_context
#define GLX_NV_multigpu_context 1
#endif
#ifndef GLX_NV_multisample_coverage
#define GLX_NV_multisample_coverage 1
#endif
#ifndef GLX_NV_present_video
#define GLX_NV_present_video 1
typedef unsigned int* (APIENTRYP PFNGLXENUMERATEVIDEODEVICESNVPROC)(Display* dpy, int screen, int* nelements);
typedef int (APIENTRYP PFNGLXBINDVIDEODEVICENVPROC)(Display* dpy, unsigned int video_slot, unsigned int video_device, const int* attrib_list);
#endif
#ifndef GLX_NV_robustness_video_memory_purge
#define GLX_NV_robustness_video_memory_purge 1
#endif
#ifndef GLX_NV_swap_group
#define GLX_NV_swap_group 1
typedef Bool(APIENTRYP PFNGLXJOINSWAPGROUPNVPROC)(Display* dpy, GLXDrawable drawable, GLuint group);
typedef Bool(APIENTRYP PFNGLXBINDSWAPBARRIERNVPROC)(Display* dpy, GLuint group, GLuint barrier);
typedef Bool(APIENTRYP PFNGLXQUERYSWAPGROUPNVPROC)(Display* dpy, GLXDrawable drawable, GLuint* group, GLuint* barrier);
typedef Bool(APIENTRYP PFNGLXQUERYMAXSWAPGROUPSNVPROC)(Display* dpy, int screen, GLuint* maxGroups, GLuint* maxBarriers);
typedef Bool(APIENTRYP PFNGLXQUERYFRAMECOUNTNVPROC)(Display* dpy, int screen, GLuint* count);
typedef Bool(APIENTRYP PFNGLXRESETFRAMECOUNTNVPROC)(Display* dpy, int screen);
#endif
#ifndef GLX_NV_video_capture
#define GLX_NV_video_capture 1
typedef int (APIENTRYP PFNGLXBINDVIDEOCAPTUREDEVICENVPROC)(Display* dpy, unsigned int video_capture_slot, GLXVideoCaptureDeviceNV device);
typedef GLXVideoCaptureDeviceNV* (APIENTRYP PFNGLXENUMERATEVIDEOCAPTUREDEVICESNVPROC)(Display* dpy, int screen, int* nelements);
typedef void (APIENTRYP PFNGLXLOCKVIDEOCAPTUREDEVICENVPROC)(Display* dpy, GLXVideoCaptureDeviceNV device);
typedef int (APIENTRYP PFNGLXQUERYVIDEOCAPTUREDEVICENVPROC)(Display* dpy, GLXVideoCaptureDeviceNV device, int attribute, int* value);
typedef void (APIENTRYP PFNGLXRELEASEVIDEOCAPTUREDEVICENVPROC)(Display* dpy, GLXVideoCaptureDeviceNV device);
#endif
#ifndef GLX_NV_video_out
#define GLX_NV_video_out 1
typedef int (APIENTRYP PFNGLXGETVIDEODEVICENVPROC)(Display* dpy, int screen, int numVideoDevices, GLXVideoDeviceNV* pVideoDevice);
typedef int (APIENTRYP PFNGLXRELEASEVIDEODEVICENVPROC)(Display* dpy, int screen, GLXVideoDeviceNV VideoDevice);
typedef int (APIENTRYP PFNGLXBINDVIDEOIMAGENVPROC)(Display* dpy, GLXVideoDeviceNV VideoDevice, GLXPbuffer pbuf, int iVideoBuffer);
typedef int (APIENTRYP PFNGLXRELEASEVIDEOIMAGENVPROC)(Display* dpy, GLXPbuffer pbuf);
typedef int (APIENTRYP PFNGLXSENDPBUFFERTOVIDEONVPROC)(Display* dpy, GLXPbuffer pbuf, int iBufferType, unsigned long* pulCounterPbuffer, GLboolean bBlock);
typedef int (APIENTRYP PFNGLXGETVIDEOINFONVPROC)(Display* dpy, int screen, GLXVideoDeviceNV VideoDevice, unsigned long* pulCounterOutputPbuffer, unsigned long* pulCounterOutputVideo);
#endif
#ifndef GLX_OML_swap_method
#define GLX_OML_swap_method 1
#endif
#ifndef GLX_OML_sync_control
#define GLX_OML_sync_control 1
typedef Bool(APIENTRYP PFNGLXGETSYNCVALUESOMLPROC)(Display* dpy, GLXDrawable drawable, int64_t* ust, int64_t* msc, int64_t* sbc);
typedef Bool(APIENTRYP PFNGLXGETMSCRATEOMLPROC)(Display* dpy, GLXDrawable drawable, int32_t* numerator, int32_t* denominator);
typedef int64_t(APIENTRYP PFNGLXSWAPBUFFERSMSCOMLPROC)(Display* dpy, GLXDrawable drawable, int64_t target_msc, int64_t divisor, int64_t remainder);
typedef Bool(APIENTRYP PFNGLXWAITFORMSCOMLPROC)(Display* dpy, GLXDrawable drawable, int64_t target_msc, int64_t divisor, int64_t remainder, int64_t* ust, int64_t* msc, int64_t* sbc);
typedef Bool(APIENTRYP PFNGLXWAITFORSBCOMLPROC)(Display* dpy, GLXDrawable drawable, int64_t target_sbc, int64_t* ust, int64_t* msc, int64_t* sbc);
#endif
#ifndef GLX_SGIS_blended_overlay
#define GLX_SGIS_blended_overlay 1
#endif
#ifndef GLX_SGIS_multisample
#define GLX_SGIS_multisample 1
#endif
#ifndef GLX_SGIS_shared_multisample
#define GLX_SGIS_shared_multisample 1
#endif
#ifndef GLX_SGIX_dmbuffer
#define GLX_SGIX_dmbuffer 1
#ifdef _DM_BUFFER_H_
typedef Bool(APIENTRYP PFNGLXASSOCIATEDMPBUFFERSGIXPROC)(Display* dpy, GLXPbufferSGIX pbuffer, DMparams* params, DMbuffer dmbuffer);
#ifdef GL_GLEXT_PROTOTYPES
GLAPI PFNGLXASSOCIATEDMPBUFFERSGIXPROC glXAssociateDMPbufferSGIX;
#endif
#endif
#endif
#ifndef GLX_SGIX_fbconfig
#define GLX_SGIX_fbconfig 1
typedef int (APIENTRYP PFNGLXGETFBCONFIGATTRIBSGIXPROC)(Display* dpy, GLXFBConfigSGIX config, int attribute, int* value);
typedef GLXFBConfigSGIX* (APIENTRYP PFNGLXCHOOSEFBCONFIGSGIXPROC)(Display* dpy, int screen, int* attrib_list, int* nelements);
typedef GLXPixmap(APIENTRYP PFNGLXCREATEGLXPIXMAPWITHCONFIGSGIXPROC)(Display* dpy, GLXFBConfigSGIX config, Pixmap pixmap);
typedef GLXContext(APIENTRYP PFNGLXCREATECONTEXTWITHCONFIGSGIXPROC)(Display* dpy, GLXFBConfigSGIX config, int render_type, GLXContext share_list, Bool direct);
typedef XVisualInfo* (APIENTRYP PFNGLXGETVISUALFROMFBCONFIGSGIXPROC)(Display* dpy, GLXFBConfigSGIX config);
typedef GLXFBConfigSGIX(APIENTRYP PFNGLXGETFBCONFIGFROMVISUALSGIXPROC)(Display* dpy, XVisualInfo* vis);
#endif
#ifndef GLX_SGIX_hyperpipe
#define GLX_SGIX_hyperpipe 1
typedef GLXHyperpipeNetworkSGIX* (APIENTRYP PFNGLXQUERYHYPERPIPENETWORKSGIXPROC)(Display* dpy, int* npipes);
typedef int (APIENTRYP PFNGLXHYPERPIPECONFIGSGIXPROC)(Display* dpy, int networkId, int npipes, GLXHyperpipeConfigSGIX* cfg, int* hpId);
typedef GLXHyperpipeConfigSGIX* (APIENTRYP PFNGLXQUERYHYPERPIPECONFIGSGIXPROC)(Display* dpy, int hpId, int* npipes);
typedef int (APIENTRYP PFNGLXDESTROYHYPERPIPECONFIGSGIXPROC)(Display* dpy, int hpId);
typedef int (APIENTRYP PFNGLXBINDHYPERPIPESGIXPROC)(Display* dpy, int hpId);
typedef int (APIENTRYP PFNGLXQUERYHYPERPIPEBESTATTRIBSGIXPROC)(Display* dpy, int timeSlice, int attrib, int mSize, void* attribList, void* returnAttribList);
typedef int (APIENTRYP PFNGLXHYPERPIPEATTRIBSGIXPROC)(Display* dpy, int timeSlice, int attrib, int mSize, void* attribList);
typedef int (APIENTRYP PFNGLXQUERYHYPERPIPEATTRIBSGIXPROC)(Display* dpy, int timeSlice, int attrib, int mSize, void* returnAttribList);
#endif
#ifndef GLX_SGIX_pbuffer
#define GLX_SGIX_pbuffer 1
typedef GLXPbufferSGIX(APIENTRYP PFNGLXCREATEGLXPBUFFERSGIXPROC)(Display* dpy, GLXFBConfigSGIX config, unsigned int width, unsigned int height, int* attrib_list);
typedef void (APIENTRYP PFNGLXDESTROYGLXPBUFFERSGIXPROC)(Display* dpy, GLXPbufferSGIX pbuf);
typedef void (APIENTRYP PFNGLXQUERYGLXPBUFFERSGIXPROC)(Display* dpy, GLXPbufferSGIX pbuf, int attribute, unsigned int* value);
typedef void (APIENTRYP PFNGLXSELECTEVENTSGIXPROC)(Display* dpy, GLXDrawable drawable, unsigned long mask);
typedef void (APIENTRYP PFNGLXGETSELECTEDEVENTSGIXPROC)(Display* dpy, GLXDrawable drawable, unsigned long* mask);
#endif
#ifndef GLX_SGIX_swap_barrier
#define GLX_SGIX_swap_barrier 1
typedef void (APIENTRYP PFNGLXBINDSWAPBARRIERSGIXPROC)(Display* dpy, GLXDrawable drawable, int barrier);
typedef Bool(APIENTRYP PFNGLXQUERYMAXSWAPBARRIERSSGIXPROC)(Display* dpy, int screen, int* max);
#endif
#ifndef GLX_SGIX_swap_group
#define GLX_SGIX_swap_group 1
typedef void (APIENTRYP PFNGLXJOINSWAPGROUPSGIXPROC)(Display* dpy, GLXDrawable drawable, GLXDrawable member);
#endif
#ifndef GLX_SGIX_video_resize
#define GLX_SGIX_video_resize 1
typedef int (APIENTRYP PFNGLXBINDCHANNELTOWINDOWSGIXPROC)(Display* display, int screen, int channel, Window window);
typedef int (APIENTRYP PFNGLXCHANNELRECTSGIXPROC)(Display* display, int screen, int channel, int x, int y, int w, int h);
typedef int (APIENTRYP PFNGLXQUERYCHANNELRECTSGIXPROC)(Display* display, int screen, int channel, int* dx, int* dy, int* dw, int* dh);
typedef int (APIENTRYP PFNGLXQUERYCHANNELDELTASSGIXPROC)(Display* display, int screen, int channel, int* x, int* y, int* w, int* h);
typedef int (APIENTRYP PFNGLXCHANNELRECTSYNCSGIXPROC)(Display* display, int screen, int channel, GLenum synctype);
#endif
#ifndef GLX_SGIX_video_source
#define GLX_SGIX_video_source 1
#ifdef _VL_H_
typedef GLXVideoSourceSGIX(APIENTRYP PFNGLXCREATEGLXVIDEOSOURCESGIXPROC)(Display* display, int screen, VLServer server, VLPath path, int nodeClass, VLNode drainNode);
typedef void (APIENTRYP PFNGLXDESTROYGLXVIDEOSOURCESGIXPROC)(Display* dpy, GLXVideoSourceSGIX glxvideosource);
#ifdef GL_GLEXT_PROTOTYPES
GLAPI PFNGLXCREATEGLXVIDEOSOURCESGIXPROC glXCreateGLXVideoSourceSGIX;
GLAPI PFNGLXDESTROYGLXVIDEOSOURCESGIXPROC glXDestroyGLXVideoSourceSGIX;
#endif
#endif
#endif
#ifndef GLX_SGIX_visual_select_group
#define GLX_SGIX_visual_select_group 1
#endif
#ifndef GLX_SGI_cushion
#define GLX_SGI_cushion 1
typedef void (APIENTRYP PFNGLXCUSHIONSGIPROC)(Display* dpy, Window window, float cushion);
#endif
#ifndef GLX_SGI_make_current_read
#define GLX_SGI_make_current_read 1
typedef Bool(APIENTRYP PFNGLXMAKECURRENTREADSGIPROC)(Display* dpy, GLXDrawable draw, GLXDrawable read, GLXContext ctx);
typedef GLXDrawable(APIENTRYP PFNGLXGETCURRENTREADDRAWABLESGIPROC)(void);
#endif
#ifndef GLX_SGI_swap_control
#define GLX_SGI_swap_control 1
typedef int (APIENTRYP PFNGLXSWAPINTERVALSGIPROC)(int interval);
#endif

#ifndef GLX_SGI_video_sync
#define GLX_SGI_video_sync 1
typedef int (APIENTRYP PFNGLXGETVIDEOSYNCSGIPROC)(unsigned int* count);
typedef int (APIENTRYP PFNGLXWAITVIDEOSYNCSGIPROC)(int divisor, int remainder, unsigned int* count);
#endif

#ifndef GLX_SUN_get_transparent_index
#define GLX_SUN_get_transparent_index 1
typedef Status(APIENTRYP PFNGLXGETTRANSPARENTINDEXSUNPROC)(Display* dpy, Window overlay, Window underlay, unsigned long* pTransparentIndex);
#endif

#ifdef GLX_GLXEXT_PROTOTYPES
GLAPI PFNGLXCHOOSEVISUALPROC glXChooseVisual;
GLAPI PFNGLXCREATECONTEXTPROC glXCreateContext;
GLAPI PFNGLXDESTROYCONTEXTPROC glXDestroyContext;
GLAPI PFNGLXMAKECURRENTPROC glXMakeCurrent;
GLAPI PFNGLXCOPYCONTEXTPROC glXCopyContext;
GLAPI PFNGLXSWAPBUFFERSPROC glXSwapBuffers;
GLAPI PFNGLXCREATEGLXPIXMAPPROC glXCreateGLXPixmap;
GLAPI PFNGLXDESTROYGLXPIXMAPPROC glXDestroyGLXPixmap;
GLAPI PFNGLXQUERYEXTENSIONPROC glXQueryExtension;
GLAPI PFNGLXQUERYVERSIONPROC glXQueryVersion;
GLAPI PFNGLXISDIRECTPROC glXIsDirect;
GLAPI PFNGLXGETCONFIGPROC glXGetConfig;
GLAPI PFNGLXGETCURRENTCONTEXTPROC glXGetCurrentContext;
GLAPI PFNGLXGETCURRENTDRAWABLEPROC glXGetCurrentDrawable;
GLAPI PFNGLXWAITGLPROC glXWaitGL;
GLAPI PFNGLXWAITXPROC glXWaitX;
GLAPI PFNGLXUSEXFONTPROC glXUseXFont;

GLAPI PFNGLXQUERYEXTENSIONSSTRINGPROC glXQueryExtensionsString;
GLAPI PFNGLXQUERYSERVERSTRINGPROC glXQueryServerString;
GLAPI PFNGLXGETCLIENTSTRINGPROC glXGetClientString;

GLAPI PFNGLXGETCURRENTDISPLAYPROC glXGetCurrentDisplay;

GLAPI PFNGLXGETFBCONFIGSPROC glXGetFBConfigs;
GLAPI PFNGLXCHOOSEFBCONFIGPROC glXChooseFBConfig;
GLAPI PFNGLXGETFBCONFIGATTRIBPROC glXGetFBConfigAttrib;
GLAPI PFNGLXGETVISUALFROMFBCONFIGPROC glXGetVisualFromFBConfig;
GLAPI PFNGLXCREATEWINDOWPROC glXCreateWindow;
GLAPI PFNGLXDESTROYWINDOWPROC glXDestroyWindow;
GLAPI PFNGLXCREATEPIXMAPPROC glXCreatePixmap;
GLAPI PFNGLXDESTROYPIXMAPPROC glXDestroyPixmap;
GLAPI PFNGLXCREATEPBUFFERPROC glXCreatePbuffer;
GLAPI PFNGLXDESTROYPBUFFERPROC glXDestroyPbuffer;
GLAPI PFNGLXQUERYDRAWABLEPROC glXQueryDrawable;
GLAPI PFNGLXCREATENEWCONTEXTPROC glXCreateNewContext;
GLAPI PFNGLXMAKECONTEXTCURRENTPROC glXMakeContextCurrent;
GLAPI PFNGLXGETCURRENTREADDRAWABLEPROC glXGetCurrentReadDrawable;
GLAPI PFNGLXQUERYCONTEXTPROC glXQueryContext;
GLAPI PFNGLXSELECTEVENTPROC glXSelectEvent;
GLAPI PFNGLXGETSELECTEDEVENTPROC glXGetSelectedEvent;

GLAPI PFNGLXGETPROCADDRESSPROC glXGetProcAddress;
#endif

//ARB
/*
GLAPI PFNGLXGETGPUIDSAMDPROC glXGetGPUIDsAMD;
GLAPI PFNGLXGETGPUINFOAMDPROC glXGetGPUInfoAMD;
GLAPI PFNGLXGETCONTEXTGPUIDAMDPROC glXGetContextGPUIDAMD;
GLAPI PFNGLXCREATEASSOCIATEDCONTEXTAMDPROC glXCreateAssociatedContextAMD;
GLAPI PFNGLXCREATEASSOCIATEDCONTEXTATTRIBSAMDPROC glXCreateAssociatedContextAttribsAMD;
GLAPI PFNGLXDELETEASSOCIATEDCONTEXTAMDPROC glXDeleteAssociatedContextAMD;
GLAPI PFNGLXMAKEASSOCIATEDCONTEXTCURRENTAMDPROC glXMakeAssociatedContextCurrentAMD;
GLAPI PFNGLXGETCURRENTASSOCIATEDCONTEXTAMDPROC glXGetCurrentAssociatedContextAMD;
GLAPI PFNGLXBLITCONTEXTFRAMEBUFFERAMDPROC glXBlitContextFramebufferAMD;
GLAPI PFNGLXCREATECONTEXTATTRIBSARBPROC glXCreateContextAttribsARB;
GLAPI PFNGLXGETPROCADDRESSARBPROC glXGetProcAddressARB;
GLAPI PFNGLXGETCURRENTDISPLAYEXTPROC glXGetCurrentDisplayEXT;
GLAPI PFNGLXQUERYCONTEXTINFOEXTPROC glXQueryContextInfoEXT;
GLAPI PFNGLXGETCONTEXTIDEXTPROC glXGetContextIDEXT;
GLAPI PFNGLXIMPORTCONTEXTEXTPROC glXImportContextEXT;
GLAPI PFNGLXFREECONTEXTEXTPROC glXFreeContextEXT;
GLAPI PFNGLXSWAPINTERVALEXTPROC glXSwapIntervalEXT;
GLAPI PFNGLXBINDTEXIMAGEEXTPROC glXBindTexImageEXT;
GLAPI PFNGLXRELEASETEXIMAGEEXTPROC glXReleaseTexImageEXT;
GLAPI PFNGLXGETAGPOFFSETMESAPROC glXGetAGPOffsetMESA;
GLAPI PFNGLXCOPYSUBBUFFERMESAPROC glXCopySubBufferMESA;
GLAPI PFNGLXCREATEGLXPIXMAPMESAPROC glXCreateGLXPixmapMESA;
GLAPI PFNGLXQUERYCURRENTRENDERERINTEGERMESAPROC glXQueryCurrentRendererIntegerMESA;
GLAPI PFNGLXQUERYCURRENTRENDERERSTRINGMESAPROC glXQueryCurrentRendererStringMESA;
GLAPI PFNGLXQUERYRENDERERINTEGERMESAPROC glXQueryRendererIntegerMESA;
GLAPI PFNGLXQUERYRENDERERSTRINGMESAPROC glXQueryRendererStringMESA;
GLAPI PFNGLXRELEASEBUFFERSMESAPROC glXReleaseBuffersMESA;
GLAPI PFNGLXSET3DFXMODEMESAPROC glXSet3DfxModeMESA;
GLAPI PFNGLXGETSWAPINTERVALMESAPROC glXGetSwapIntervalMESA;
GLAPI PFNGLXSWAPINTERVALMESAPROC glXSwapIntervalMESA;
GLAPI PFNGLXENUMERATEVIDEODEVICESNVPROC glXEnumerateVideoDevicesNV;
GLAPI PFNGLXBINDVIDEODEVICENVPROC glXBindVideoDeviceNV;
GLAPI PFNGLXJOINSWAPGROUPNVPROC glXJoinSwapGroupNV;
GLAPI PFNGLXBINDSWAPBARRIERNVPROC glXBindSwapBarrierNV;
GLAPI PFNGLXQUERYSWAPGROUPNVPROC glXQuerySwapGroupNV;
GLAPI PFNGLXQUERYMAXSWAPGROUPSNVPROC glXQueryMaxSwapGroupsNV;
GLAPI PFNGLXQUERYFRAMECOUNTNVPROC glXQueryFrameCountNV;
GLAPI PFNGLXRESETFRAMECOUNTNVPROC glXResetFrameCountNV;
GLAPI PFNGLXBINDVIDEOCAPTUREDEVICENVPROC glXBindVideoCaptureDeviceNV;
GLAPI PFNGLXENUMERATEVIDEOCAPTUREDEVICESNVPROC glXEnumerateVideoCaptureDevicesNV;
GLAPI PFNGLXLOCKVIDEOCAPTUREDEVICENVPROC glXLockVideoCaptureDeviceNV;
GLAPI PFNGLXQUERYVIDEOCAPTUREDEVICENVPROC glXQueryVideoCaptureDeviceNV;
GLAPI PFNGLXRELEASEVIDEOCAPTUREDEVICENVPROC glXReleaseVideoCaptureDeviceNV;
GLAPI PFNGLXGETVIDEODEVICENVPROC glXGetVideoDeviceNV;
GLAPI PFNGLXRELEASEVIDEODEVICENVPROC glXReleaseVideoDeviceNV;
GLAPI PFNGLXBINDVIDEOIMAGENVPROC glXBindVideoImageNV;
GLAPI PFNGLXRELEASEVIDEOIMAGENVPROC glXReleaseVideoImageNV;
GLAPI PFNGLXSENDPBUFFERTOVIDEONVPROC glXSendPbufferToVideoNV;
GLAPI PFNGLXGETVIDEOINFONVPROC glXGetVideoInfoNV;
GLAPI PFNGLXGETSYNCVALUESOMLPROC glXGetSyncValuesOML;
GLAPI PFNGLXGETMSCRATEOMLPROC glXGetMscRateOML;
GLAPI PFNGLXSWAPBUFFERSMSCOMLPROC glXSwapBuffersMscOML;
GLAPI PFNGLXWAITFORMSCOMLPROC glXWaitForMscOML;
GLAPI PFNGLXWAITFORSBCOMLPROC glXWaitForSbcOML;
GLAPI PFNGLXGETFBCONFIGATTRIBSGIXPROC glXGetFBConfigAttribSGIX;
GLAPI PFNGLXCHOOSEFBCONFIGSGIXPROC glXChooseFBConfigSGIX;
GLAPI PFNGLXCREATEGLXPIXMAPWITHCONFIGSGIXPROC glXCreateGLXPixmapWithConfigSGIX;
GLAPI PFNGLXCREATECONTEXTWITHCONFIGSGIXPROC glXCreateContextWithConfigSGIX;
GLAPI PFNGLXGETVISUALFROMFBCONFIGSGIXPROC glXGetVisualFromFBConfigSGIX;
GLAPI PFNGLXGETFBCONFIGFROMVISUALSGIXPROC glXGetFBConfigFromVisualSGIX;
GLAPI PFNGLXQUERYHYPERPIPENETWORKSGIXPROC glXQueryHyperpipeNetworkSGIX;
GLAPI PFNGLXHYPERPIPECONFIGSGIXPROC glXHyperpipeConfigSGIX;
GLAPI PFNGLXQUERYHYPERPIPECONFIGSGIXPROC glXQueryHyperpipeConfigSGIX;
GLAPI PFNGLXDESTROYHYPERPIPECONFIGSGIXPROC glXDestroyHyperpipeConfigSGIX;
GLAPI PFNGLXBINDHYPERPIPESGIXPROC glXBindHyperpipeSGIX;
GLAPI PFNGLXQUERYHYPERPIPEBESTATTRIBSGIXPROC glXQueryHyperpipeBestAttribSGIX;
GLAPI PFNGLXHYPERPIPEATTRIBSGIXPROC glXHyperpipeAttribSGIX;
GLAPI PFNGLXQUERYHYPERPIPEATTRIBSGIXPROC glXQueryHyperpipeAttribSGIX;
GLAPI PFNGLXCREATEGLXPBUFFERSGIXPROC glXCreateGLXPbufferSGIX;
GLAPI PFNGLXDESTROYGLXPBUFFERSGIXPROC glXDestroyGLXPbufferSGIX;
GLAPI PFNGLXQUERYGLXPBUFFERSGIXPROC glXQueryGLXPbufferSGIX;
GLAPI PFNGLXSELECTEVENTSGIXPROC glXSelectEventSGIX;
GLAPI PFNGLXGETSELECTEDEVENTSGIXPROC glXGetSelectedEventSGIX;
GLAPI PFNGLXBINDSWAPBARRIERSGIXPROC glXBindSwapBarrierSGIX;
GLAPI PFNGLXQUERYMAXSWAPBARRIERSSGIXPROC glXQueryMaxSwapBarriersSGIX;
GLAPI PFNGLXJOINSWAPGROUPSGIXPROC glXJoinSwapGroupSGIX;
GLAPI PFNGLXBINDCHANNELTOWINDOWSGIXPROC glXBindChannelToWindowSGIX;
GLAPI PFNGLXCHANNELRECTSGIXPROC glXChannelRectSGIX;
GLAPI PFNGLXQUERYCHANNELRECTSGIXPROC glXQueryChannelRectSGIX;
GLAPI PFNGLXQUERYCHANNELDELTASSGIXPROC glXQueryChannelDeltasSGIX;
GLAPI PFNGLXCHANNELRECTSYNCSGIXPROC glXChannelRectSyncSGIX;
GLAPI PFNGLXCUSHIONSGIPROC glXCushionSGI;
GLAPI PFNGLXMAKECURRENTREADSGIPROC glXMakeCurrentReadSGI;
GLAPI PFNGLXGETCURRENTREADDRAWABLESGIPROC glXGetCurrentReadDrawableSGI;
GLAPI PFNGLXSWAPINTERVALSGIPROC glXSwapIntervalSGI;
GLAPI PFNGLXGETVIDEOSYNCSGIPROC glXGetVideoSyncSGI;
GLAPI PFNGLXWAITVIDEOSYNCSGIPROC glXWaitVideoSyncSGI;
GLAPI PFNGLXGETTRANSPARENTINDEXSUNPROC glXGetTransparentIndexSUN;
GLAPI PFNGLXCOPYBUFFERSUBDATANVPROC glXCopyBufferSubDataNV;
GLAPI PFNGLXNAMEDCOPYBUFFERSUBDATANVPROC glXNamedCopyBufferSubDataNV;
GLAPI PFNGLXCOPYIMAGESUBDATANVPROC glXCopyImageSubDataNV;
GLAPI PFNGLXDELAYBEFORESWAPNVPROC glXDelayBeforeSwapNV;
*/

#endif //__FCPLATFORM_GLX_API_H__
#endif //linux