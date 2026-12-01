#if defined(_WIN32) || defined(__CYGWIN__)
#ifndef __FCLIB_WINAPI_DEFINITION_H__
#define __FCLIB_WINAPI_DEFINITION_H__

FCLIBDEF FcLib_t FcLib(const TCHAR *pName) { return LoadLibrary(pName); }

FCLIBDEF FcLib_Func_u FcLib_function(FcLib_t lib, const char *pName) {
  FcLib_Func_u mFunc;
  mFunc.f_i_v = GetProcAddress((HINSTANCE)lib, pName);
  return mFunc;
}

FCLIBDEF void FcLib_free(FcLib_t lib) { FreeLibrary((HINSTANCE)lib); }

#endif //__FCLIB_WINAPI_DEFINITION_H__
#endif //_WIN32
