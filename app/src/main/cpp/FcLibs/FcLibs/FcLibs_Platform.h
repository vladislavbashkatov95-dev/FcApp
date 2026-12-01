#ifndef _FCLIBS_PLATFORM_H_
#define _FCLIBS_PLATFORM_H_

//#define MAIN

#ifdef MAIN

#define WGL_EXT_PROTOTYPES


extern int Main(FcPlatform_t * pPlatform, char* argc[], int argv);

#if defined(_WIN32) || defined(WIN32)


#include <malloc.h>
#include <shellapi.h>
#include <stringapiset.h>

INT WINAPI WinMain(
    _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPSTR lpCmdLine,
    _In_ int nShowCmd
)
{
    //size_t mLine;
    //#define ERROR_INFO_LENGTH 256
    FcPlatform_t mPlatform;
    FcError_t mError;
    LPWSTR* szArglist;
    char** mArgc;
    int i, j;
    int mArgv;
    int mStrLength;
    int mStrSize;

    //TCHAR mErrorInfo[ERROR_INFO_LENGTH];

    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    ZeroMemory(&mPlatform, sizeof(mPlatform));
    mArgc = NULL;
    mArgv = 0;
    mPlatform.mPlatform_WINAPI.mInstance = hInstance;
    mPlatform.mPlatform_WINAPI.mLineCMD = lpCmdLine;
    mPlatform.mPlatform_WINAPI.mCmdShow = nShowCmd;

    szArglist = CommandLineToArgvW(GetCommandLineW(), &mArgv); 
    if (szArglist) {
        mStrLength = 0;
        mStrSize = mArgv * sizeof(char**);
        for (i = 0; i < mArgv; i++)
            mStrSize += WideCharToMultiByte(CP_UTF8, 0, szArglist[i], -1, 0, 0, NULL, NULL) + 1;
        FCLIBSSAFECALLFNULLERROR(mArgc, (char**)calloc(1, mStrSize));

        for (i = 0, j = 0; i < mArgv; i++, j += WideCharToMultiByte(CP_UTF8, 0, szArglist[i], -1, 0, 0, NULL, NULL) + 1) 
            mArgc[i] = (char*)(mArgc + mArgv + j);
        for (i = 0; i < mArgv; i++) {
            mStrLength = WideCharToMultiByte(CP_UTF8, 0, szArglist[i], -1, 0, 0, NULL, NULL);
            WideCharToMultiByte(CP_UTF8, 0, szArglist[i], -1, mArgc[i], mStrLength, NULL, NULL);

        }
    }
    LocalFree(szArglist);

    FCLIBSSAFECALLF(mError, FcPlatform(&mPlatform));

    FCLIBSSAFECALLF(mError, Main(&mPlatform, mArgc, mArgv));

    FCLIBSSAFECALLF(mError, FcPlatform_free(&mPlatform));

    free(mArgc);

    return mError;
gError:
    //FcError_getLastError(mError, mErrorInfo, ERROR_INFO_LENGTH, __FILE__, __FUNCTION__, __FUNCTION__, __LINE__);
    return mError;

}

#elif defined(__gnu_linux__)

#include <malloc.h>

int main( int argc, char *argv[])
{
    FcPlatform_t mPlatform;
    FcWindow_Error_t mError;

    memset(&mPlatform, 0, sizeof(mPlatform));

    FCLIBSSAFECALLF(mError, FcPlatform(&mPlatform));

    argc = Main(&mPlatform, argv, argc);

    FCLIBSSAFECALLF(mError, FcPlatform_free(&mPlatform));

    return argc;
gError:
    //FcError_getLastError(mError, mErrorInfo, ERROR_INFO_LENGTH, __FILE__, __FUNCTION__, __FUNCTION__, __LINE__);
    return mError;
}
#elif defined(__ANDROID__)

#include <android/log.h>
#include <jni.h>
#include <cstdio>
#include <chrono>
#include <thread>
#include "FcLibs.h"


void android_main(struct android_app *pApp)
{
    FcError_t mError;
    FcPlatform_t mPlatform;
    memset(&mPlatform, 0, sizeof(mPlatform));


    mPlatform.mPlatform_Android.mApp = pApp;

    FCLIBSSAFECALLF(mError, FcPlatform(&mPlatform));

    Main(&mPlatform, NULL, 0);


    FCLIBSSAFECALLF(mError, FcPlatform_free(&mPlatform));
gError:
    return;
}




#else 
#error This OS is not supported!
#endif

#endif //MAIN

#endif //_FCLIBS_PLATFORM_H_