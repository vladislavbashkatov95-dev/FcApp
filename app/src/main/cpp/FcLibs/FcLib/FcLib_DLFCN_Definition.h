#if defined(linux) || defined(__linux__)
#ifndef __FCLIB_DLFCN_DEFINITION_H__
#define __FCLIB_DLFCN_DEFINITION_H__

static inline FcLib_t FcLib(const TCHAR *pName) {
  return dlopen(pName, RTLD_LAZY | RTLD_LOCAL);
}

static inline FcLib_Func_u FcLib_function(FcLib_t lib, const char *pName) {
  FcLib_Func_u f;
  *(void **)(&f) = dlsym(lib, pName);
  return f;
}

static inline void FcLib_free(FcLib_t lib) {
  if (lib)
    dlclose(lib);
}

#endif //__FCLIB_DLFCN_DEFINITION_H__
#endif
