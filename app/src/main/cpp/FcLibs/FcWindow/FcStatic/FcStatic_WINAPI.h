#if defined(_WIN32) || defined(_WIN64)

#include "FcWindow/FcWindow/FcWindow_config.h"
#include "FcWindow.h"
#include "FcWindow/FcWindow/FcWindow_mouse.h"
#include <windowsx.h>

const TCHAR FCWINDOWGL_ATOM_WM_GL_ERROR[] = TEXT("WM_GL_ERROR");

#define GET_XBUTTONWPARAM(wParam) (HIWORD(wParam))

#define MAP_EVENT(e, fn) \
    case e: \
        if ((fn) != NULL) \
            return (LRESULT)(HANDLE_##e((hWnd), (wParam), (lParam), (fn))); \
        break;

#define PROCESS_MOUSE(event) \
    do { \
        mMouseX = LOWORD(lParam); \
        mMouseY = mWindow->mHeightClient - HIWORD(lParam); \
        FCWINDOWSAFECALLF(mError, mWindow->FcWindow_callbackWindow(event, mMouseX, mMouseY, mWindow->pData)); \
        mWindow->mMouseX = mMouseX; \
        mWindow->mMouseY = mMouseY; \
    } while (0)

LRESULT APIENTRY FcWindowGL_WndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	size_t mFlag;
	PTOUCHINPUT pInputs;
	UINT_PTR mError;
	RECT mWindowRect;
	UINT mMouseY, mMouseX, numTouches;
	INT i;
	WCHAR mCode[4];
	BYTE mData[256];
	FcAlgo_ProducerConsumer_Data_t mAlgoData;
	FcWindowGL_WINAPI_t* mWindow = (FcWindowGL_WINAPI_t*)GetWindowLongPtr(hwnd, GWLP_USERDATA);

	mError = FCWINDOW_ERROR_NOERROR;
	switch (uMsg) {
	case WM_CREATE:
		mWindow = (FcWindowGL_WINAPI_t*)((LPCREATESTRUCT)lParam)->lpCreateParams;
		SetWindowLongPtr(hwnd, GWLP_USERDATA, (LONG_PTR)mWindow);
		if (mWindow) {
			mWindow->mWindow = hwnd;
			mAlgoData.id = e_FcAlgo_callFunction_fp;
			mAlgoData.s0.p_v = FcWindowGL_WINAPI_DrawQueue_init;
			mAlgoData.s1.v = mWindow;
			mAlgoData.s2.v = NULL;
			FCWINDOWSAFECALLF(mError, FcWindowGL_DrawQueue(&mWindow->mDrawQueue));
			FCWINDOWSAFECALLF(mError, FcWindowGL_DrawQueue_push(&mWindow->mDrawQueue, &mAlgoData));
			FCWINDOWSAFECALLF(mError, FcWindowGL_WINAPI_GraphicsQueue_setErrorFunction(mWindow, FcWindowGL_WINAPI_callback_error, mWindow));
			FCWINDOWSAFECALLF(mError, mWindow->FcWindow_callbackWindow(FCWINDOW_EVENT_CREATE, wParam, lParam, mWindow->pData));
		}
		break;

	case WM_SETCURSOR:
		if (LOWORD(lParam) == HTCLIENT) {
			if (mWindow && mWindow->mHideCursor) {
				SetCursor(NULL);
			}
			return TRUE;
		}
		break;

	case WM_MOUSEWHEEL:
		if (mWindow) {
			i = GET_WHEEL_DELTA_WPARAM(wParam);
			if (i >= WHEEL_DELTA) {
				for (; i >= WHEEL_DELTA; i -= WHEEL_DELTA) {
					FCWINDOWSAFECALLF(mError, mWindow->FcWindow_callbackWindow(FCWINDOW_MOUSE_ScrollUp, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam), mWindow->pData));
				}
			}
			if (i < 0) {
				for (; i < 0; i += WHEEL_DELTA) {
					FCWINDOWSAFECALLF(mError, mWindow->FcWindow_callbackWindow(FCWINDOW_MOUSE_ScrollDown, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam), mWindow->pData));
				}
			}
		}
		break;

	case WM_TOUCH:
		if (mWindow) {
			numTouches = LOWORD(wParam);
			pInputs = (PTOUCHINPUT)_malloca(sizeof(TOUCHINPUT) * numTouches);
			if (pInputs) {
				if (GetTouchInputInfo((HTOUCHINPUT)lParam, numTouches, pInputs, sizeof(TOUCHINPUT))) {
					for (i = 0; i < numTouches; ++i) {
						POINT pt;
						pt.x = pInputs[i].x / 100;
						pt.y = pInputs[i].y / 100;
						ScreenToClient(hwnd, &pt);
						mFlag = 0;
						switch (pInputs[i].dwFlags & (TOUCHEVENTF_MOVE | TOUCHEVENTF_DOWN | TOUCHEVENTF_UP)) {
							case TOUCHEVENTF_MOVE: mFlag = FCWINDOW_TOUCH_TAP_MOVE; break;
							case TOUCHEVENTF_DOWN: mFlag = FCWINDOW_TOUCH_TAP_PRESS; break;
							case TOUCHEVENTF_UP:   mFlag = FCWINDOW_TOUCH_TAP_RELEASE; break;
						}

						if (mFlag) {
							ptrdiff_t local_touch_y = mWindow->mHeightClient - pt.y;
							FCWINDOWSAFECALLF(mError, mWindow->FcWindow_callbackWindow(mFlag, pt.x, local_touch_y, mWindow->pData));
						}
					}
					CloseTouchInputHandle((HTOUCHINPUT)lParam);
				}
				_freea(pInputs);
			}
		}
		break;

	case WM_MOUSEMOVE:     PROCESS_MOUSE(FCWINDOW_MOUSE_Motion); break;
	case WM_MBUTTONDOWN:   PROCESS_MOUSE(FCWINDOW_MOUSE_Middle_PRESS); break;
	case WM_MBUTTONUP:     PROCESS_MOUSE(FCWINDOW_MOUSE_Middle_RELEASE); break;
	case WM_RBUTTONDBLCLK: PROCESS_MOUSE(FCWINDOW_MOUSE_Right_Double_PRESS); break;
	case WM_RBUTTONDOWN:   PROCESS_MOUSE(FCWINDOW_MOUSE_Right_PRESS); break;
	case WM_RBUTTONUP:     PROCESS_MOUSE(FCWINDOW_MOUSE_Right_RELEASE); break;
	case WM_LBUTTONDBLCLK: PROCESS_MOUSE(FCWINDOW_MOUSE_Left_Double_PRESS); break;
	case WM_LBUTTONDOWN:   PROCESS_MOUSE(FCWINDOW_MOUSE_Left_PRESS); break;
	case WM_LBUTTONUP:     PROCESS_MOUSE(FCWINDOW_MOUSE_Left_RELEASE); break;
	
	case WM_XBUTTONDOWN:
		if (GET_XBUTTONWPARAM(wParam) == XBUTTON1) {
			PROCESS_MOUSE(FCWINDOW_MOUSE_Back_PRESS);
		}
		else {
			PROCESS_MOUSE(FCWINDOW_MOUSE_Forward_PRESS);
		}
		break;
	case WM_XBUTTONUP:
		if (GET_XBUTTONWPARAM(wParam) == XBUTTON1) {
			PROCESS_MOUSE(FCWINDOW_MOUSE_Back_RELEASE);
		}
		else {
			PROCESS_MOUSE(FCWINDOW_MOUSE_Forward_RELEASE);
		}
		break;
	case WM_XBUTTONDBLCLK:
		if (GET_XBUTTONWPARAM(wParam) == XBUTTON1) {
			PROCESS_MOUSE(FCWINDOW_MOUSE_Back_Double_PRESS);
		}
		else {
			PROCESS_MOUSE(FCWINDOW_MOUSE_Forward_Double_PRESS);
		}
		break;

	case WM_GETDLGCODE:
		return DLGC_WANTALLKEYS;

	case WM_KEYDOWN:
	case WM_KEYUP:
		if (mWindow && 0 != GetKeyboardState(mData))
		{
			i = ToUnicode((UINT)wParam, MapVirtualKey((UINT)wParam, MAPVK_VK_TO_VSC), mData, mCode, 4, 0);
			if (i < 0) i = 0;
			FCWINDOWSAFECALLF(mError, mWindow->FcWindow_callbackWindow(uMsg, mCode[0], 0, mWindow->pData));
		}
		break;

	case WM_SIZE:
		if (mWindow) {
			mWindow->mWidth = LOWORD(lParam);
			mWindow->mHeight = HIWORD(lParam);
			if (GetClientRect(hwnd, &mWindowRect)) {
				mWindow->mHeightClient = mWindowRect.bottom - mWindowRect.top;
				mWindow->mWidthClient = mWindowRect.right - mWindowRect.left;
			}
			FCWINDOWSAFECALLF(mError, mWindow->FcWindow_callbackWindow(FCWINDOW_EVENT_RESIZE, mWindow->mWidth, mWindow->mHeight, mWindow->pData));
		}
		break;

	case WM_SETFOCUS:  break;
	case WM_KILLFOCUS: break;
	
	case WM_PAINT:
		if (mWindow) {
			FCWINDOWSAFECALLF(mError, mWindow->FcWindow_callbackWindow(FCWINDOW_EVENT_PAINT, 0, 0, mWindow->pData));
		}
		break;

	case _FCWINDOWGL_ATOM_WM_GL_ERROR:
		if (InSendMessage()) ReplyMessage(TRUE);
		mError = wParam;
		goto gError;

	case WM_TIMER:
		if (mWindow) {
			FCWINDOWSAFECALLF(mError, mWindow->FcWindow_callbackWindow(FCWINDOW_EVENT_TIMER, 0, 0, mWindow->pData));
		}
		return 0;

	case WM_CLOSE:
		if (mWindow) {
			FCWINDOWSAFECALLF(mError, mWindow->FcWindow_callbackWindow(FCWINDOW_EVENT_DESTROY, wParam, lParam, mWindow->pData));
		}
		DestroyWindow(hwnd);
		break;

	case WM_DESTROY: 
		PostQuitMessage((int)wParam);
		break;

	case WM_ERASEBKGND:
		return TRUE;

	default:
		return DefWindowProc(hwnd, uMsg, wParam, lParam);
	}

	return DefWindowProc(hwnd, uMsg, wParam, lParam);

gError:
	if (mError) {
		PostMessage(hwnd, WM_DESTROY, mError, 0);
	}
	return 0;
}


#endif //WIN32