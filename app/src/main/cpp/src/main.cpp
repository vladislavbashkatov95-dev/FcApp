#define MAIN
#define FCAUDIO_IMPLEMENTATION

#include "FcLibs.h"
#include "FcTetris.h"
#include "FcTest_Calc.h"
#include "FcUI_Test.h"
#include "FlappyBird.h"
#include "Zuma.h"
#include "xBall.h"
#include "FcNN_test.h"
#include "TicTacToe.h"
#include "FcTest_Triangle.h"
#include "FcAudio_test.h"


int Main(FcPlatform_t* pPlatform, char** argc, int argv)
{

	FcError_t mError = FCERROR_NOERROR;
	FcWindow_openConsole();
	FCLIBSSAFECALLF(mError, FcAudio_test(pPlatform, L"C:\\Users\\human\\Downloads\\2.wav"));

	//FCLIBSSAFECALLF(mError, TicTacToe(pPlatform));

	//FcNN_Init(pPlatform);
	//FCLIBSSAFECALLF(mError, FcTetris(pPlatform));

	//FcGame_Object_t mObject = { 0 };
	//FCLIBSSAFECALLF(mError, FcGame_Object_read(&mObject, _TEXT("C:/Users/User/Desktop/test.obj")));
	//FCLIBSSAFECALLF(mError, FcTest_Calc(pPlatform));
	//FCLIBSSAFECALLF(mError, Zuma(pPlatform));
	//FCLIBSSAFECALLF(mError, Flappy_Bird(pPlatform));
	//FCLIBSSAFECALLF(mError, xBall(pPlatform));
	//#pragma omp parallel for
	//for (ptrdiff_t i = 0 ; i < 10; i++)
	FCLIBSSAFECALLF(mError, FcTest_UI(pPlatform));
//#pragma omp parallel for
	//for (ptrdiff_t i = 0 ; i < 10; i++)
	FCLIBSSAFECALLF(mError, FcTest_NN(pPlatform));
	//FcTest_Pixel(pPlatform);

	//mError = FcTest_Triangulation(pPlatform);

	//FcTest_Space(pPlatform);

	//FCLIBSSAFECALLF(mError, FcTest_Triangle(pPlatform));

gError:
	//FcLib_getLastError();
	//FcError_getText((FcError_e)mError);
	return mError;
}
