#ifndef _TICTACTOE_OPTIMIZED_H_
#define _TICTACTOE_OPTIMIZED_H_

#include "FcLibs.h"

typedef struct _TicTacToe_t {
    FcUI_t mUI;
    FcGL_Program_t mProgram;
    FcGL_Buffer_Array_v1_t mPlane;
    double mStartTime;
    char mBoard[3][3];
    bool mGameOver;
    int mWinner; 
    bool mBoardChanged; 
    float mCellAnimTimes[9]; 
} TicTacToe_t;

static const char* TicTacToe_VertexShader = GLSL(
    in vec3 aPosition;
    uniform mat4 MVP;
    out vec2 vPos;

    void main() {
        vPos = aPosition.xy;
        gl_Position = MVP * vec4(aPosition, 1.0);
    }
);

static const char* TicTacToe_FragmentShader = GLSL(
    in vec2 vPos;
    uniform vec2 uCell[9];     
    uniform int uState[9];     
    uniform vec4 uColorX;
    uniform vec4 uColorO;
    uniform vec4 uLineColor;
    out vec4 color;

    float circle(vec2 center, float r) {
        return length(vPos - center) - r;
    }

    float cross(vec2 p, vec2 c, float s) {
        vec2 d = abs(p - c) - vec2(s, s);
        return min(max(d.x, d.y), 0.0) + length(max(d, 0.0));
    }

    void main() {
        color = vec4(0.1, 0.1, 0.15, 1.0);

        vec2 grid = abs(vPos);

        if (abs(vPos.x + 0.6667) < 0.01 || abs(vPos.x) < 0.01 || abs(vPos.x - 0.6667) < 0.01) {
            if (vPos.y > -1.0 && vPos.y < 1.0) color = uLineColor;
        }

        // Horizontal lines at y = ±0.333, ±1.0
        if (abs(vPos.y + 0.6667) < 0.01 || abs(vPos.y) < 0.01 || abs(vPos.y - 0.6667) < 0.01) {
            if (vPos.x > -1.0 && vPos.x < 1.0) color = uLineColor;
        }

        // Draw X and O (already using uCell[i], which is in NDC)
        for (int i = 0; i < 9; i++) {
            vec2 center = uCell[i];
            if (uState[i] == 1) { // X
                float d = cross(vPos, center, 0.1); // Scale adjusted for NDC
                if (d < 0.02) color = uColorX;
            } else if (uState[i] == 2) { // O
                float d = abs(circle(center, 0.133)) - 0.025;
                if (d < 0.0) color = uColorO;
            }
        }
    }
);

void TicTacToe_reset(TicTacToe_t* game) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            game->mBoard[i][j] = ' ';
        }
    }
    game->mGameOver = false;
    game->mWinner = 0;
    game->mBoardChanged = true;
    for (int i = 0; i < 9; i++) {
        game->mCellAnimTimes[i] = -1.0f; // Не начата анимация
    }
}

// Check for winner or draw
int TicTacToe_checkGameState(TicTacToe_t* game) {

    for (int i = 0; i < 3; i++) {
        if (game->mBoard[i][0] != ' ' && 
            game->mBoard[i][0] == game->mBoard[i][1] && 
            game->mBoard[i][1] == game->mBoard[i][2]) {
            return game->mBoard[i][0] == 'X' ? 1 : 2;
        }
        // Check columns
        if (game->mBoard[0][i] != ' ' && 
            game->mBoard[0][i] == game->mBoard[1][i] && 
            game->mBoard[1][i] == game->mBoard[2][i]) {
            return game->mBoard[0][i] == 'X' ? 1 : 2;
        }
    }
    if (game->mBoard[0][0] != ' ' && 
        game->mBoard[0][0] == game->mBoard[1][1] && 
        game->mBoard[1][1] == game->mBoard[2][2]) {
        return game->mBoard[0][0] == 'X' ? 1 : 2;
    }
    if (game->mBoard[0][2] != ' ' && 
        game->mBoard[0][2] == game->mBoard[1][1] && 
        game->mBoard[1][1] == game->mBoard[2][0]) {
        return game->mBoard[0][2] == 'X' ? 1 : 2;
    }
    
    bool has_empty_cell = false;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (game->mBoard[i][j] == ' ') {
                has_empty_cell = true;
                break;
            }
        }
        if (has_empty_cell) break;
    }
    
    return has_empty_cell ? 0 : 3;
}

FcError_t TicTacToe_initGL(FcWindow_t* pWindow, void* pGame) {
    GLfloat mBuffer[4][3];
	FcGL_Buffer_Array_setting_v1_t mSetting;
    TicTacToe_t* game = (TicTacToe_t*)pGame;
    const FcPlatform_GL_t* pGL = FcWindow_getPlatform_GL(pWindow);
    FcError_t err = FCERROR_NOERROR;
    


    FCLIBSSAFECALLF(err, FcGL_Program(pGL, TicTacToe_VertexShader, NULL, NULL, TicTacToe_FragmentShader, NULL, &game->mProgram));

    mBuffer[0][0] = 0.0f;
    mBuffer[0][1] = 0.0f;
    mBuffer[0][2] = 0.0f;
    mBuffer[1][0] = 0.0f;
    mBuffer[1][1] = 600.0f;
    mBuffer[1][2] = 0.0f;
    mBuffer[2][0] = 800.0f;
    mBuffer[2][1] = 0.0f;
    mBuffer[2][2] = 0.0f;
    mBuffer[3][0] = 800.0f;
    mBuffer[3][1] = 600.0f;
    mBuffer[3][2] = 0.0f;

    mBuffer[0][0] = -1.0f; mBuffer[0][1] = -1.0f; mBuffer[0][2] = 0.0f;
    mBuffer[1][0] = -1.0f; mBuffer[1][1] =  1.0f; mBuffer[1][2] = 0.0f;
    mBuffer[2][0] =  1.0f; mBuffer[2][1] = -1.0f; mBuffer[2][2] = 0.0f;
    mBuffer[3][0] =  1.0f; mBuffer[3][1] =  1.0f; mBuffer[3][2] = 0.0f;

    memset(&mSetting, 0, sizeof(mSetting));
	mSetting.mArrayData = mBuffer;
	mSetting.mSizeArray = sizeof(mBuffer);
	mSetting.mVertexAttrib[0] = "aPosition";
	mSetting.mVertexOffset[0] = 0 * sizeof(GLfloat);
	mSetting.mVertexStride[0] = 3 * sizeof(GLfloat);
	mSetting.mVertexVectorLength[0] = 3;
	FcGL_Buffer_Array_v1(pGL, &game->mProgram, &game->mPlane, &mSetting);
    
    TicTacToe_reset(game);

gError:
    return err;
}

FcError_t TicTacToe_freeGL(FcWindow_t* pWindow, void* pGame) {
    FcError_t err = FCERROR_NOERROR;
    TicTacToe_t* game = (TicTacToe_t*)pGame;
    const FcPlatform_GL_t* pGL = FcWindow_getPlatform_GL(pWindow);

    FcGL_Program_free(pGL, &game->mProgram);
    FcGL_Buffer_Array_free_v1(pGL, &game->mPlane);
gError:
    return err;
}


size_t TicTacToe_drawGL(FcWindow_t* pWindow, void* pGame) {
    TicTacToe_t* game = (TicTacToe_t*)pGame;
    const FcPlatform_GL_t* pPlatform_GL = FcWindow_getPlatform_GL(pWindow);
    
    if (game->mBoardChanged || game->mGameOver) {
        int result = TicTacToe_checkGameState(game);
        if (result != 0 && result != 1 && result != 2) {
            game->mGameOver = true;
            game->mWinner = result;
        }
        game->mBoardChanged = false;
    }

    //FcMatrix4x4f_t mvp = FcMatrix4x4f_glOrtho(0, 800, 0, 600, -1, 1);
    //mvp = FcUI_Camera_GetMVP(&game->mCamera);
    FcMatrix4x4f_t mvp =  FcMatrix4x4f_identity();
    static const FcVec2f_t cellCenters[9] = {
    {-0.6667f,  0.6667f}, {0.0f,      0.6667f}, {0.6667f,  0.6667f},
    {-0.6667f,  0.0f},     {0.0f,      0.0f},     {0.6667f,  0.0f},
    {-0.6667f, -0.6667f}, {0.0f,     -0.6667f}, {0.6667f, -0.6667f}
};
    
    
    int cellStates[9] = {0};
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            int idx = i * 3 + j;
            if (game->mBoard[i][j] == 'X') cellStates[idx] = 1;
            else if (game->mBoard[i][j] == 'O') cellStates[idx] = 2;
        }
    }

    FcGL_Program_bind(pPlatform_GL, &game->mProgram);
    FcGL_Program_Uniform_bind_m4(pPlatform_GL, &game->mProgram, FcGL_Program_getUniformLocation(pPlatform_GL, &game->mProgram, "MVP"), &mvp.ml);
    FcGL_Program_Uniform_bind_fv2(pPlatform_GL, &game->mProgram, FcGL_Program_getUniformLocation(pPlatform_GL, &game->mProgram, "uCell"), 9, (float*)cellCenters);
    FcGL_Program_Uniform_bind_iv1(pPlatform_GL, &game->mProgram, FcGL_Program_getUniformLocation(pPlatform_GL, &game->mProgram, "uState"), 9, cellStates);
    FcGL_Program_Uniform_bind_f4(pPlatform_GL, &game->mProgram, FcGL_Program_getUniformLocation(pPlatform_GL, &game->mProgram, "uColorX"), 1.0f, 0.3f, 0.3f, 1.0f);
    FcGL_Program_Uniform_bind_f4(pPlatform_GL, &game->mProgram, FcGL_Program_getUniformLocation(pPlatform_GL, &game->mProgram, "uColorO"), 0.3f, 0.3f, 1.0f, 1.0f);
    FcGL_Program_Uniform_bind_f4(pPlatform_GL, &game->mProgram, FcGL_Program_getUniformLocation(pPlatform_GL, &game->mProgram, "uLineColor"), 0.7f, 0.7f, 0.7f, 1.0f);

    
    
	FcGL_Buffer_Array_bind_v1(pPlatform_GL, &game->mPlane);
	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4); 

    
    return 0;
}

// Handle user input
FcError_t TicTacToe_Input(FcUI_Input_data_t* pInput, void* pGame) {
    TicTacToe_t* game = (TicTacToe_t*)pGame;

    if (pInput->mType == FCUI_INPUT_DEVICE_MOUSE) {
        
       // FcUI_Camera_ProcessMouseMovement(&game->mCamera, pInput->mEvent.mMouse.x, pInput->mEvent.mMouse.y);

        if (pInput->mEvent.mMouse.mouseKeyCode == FCWINDOW_MOUSE_Left_PRESS) {
            float x = pInput->mEvent.mMouse.x;
            float y = pInput->mEvent.mMouse.y;

            
            float ndcX = (x / (float)FcUI_Window_getWidth(&game->mUI.mWindow)) * 2.0f - 1.0f;
            float ndcY = (y / (float)FcUI_Window_getHeight(&game->mUI.mWindow)) * 2.0f - 1.0f;

            int col = (int)((ndcX + 1.0f) / 2.0f * 3.0f); // [-1,1] → [0,3]
            int row = (int)((1.0f - ndcY) / 2.0f * 3.0f); 

            if (row >= 0 && row < 3 && col >= 0 && col < 3 && 
                game->mBoard[row][col] == ' ' && !game->mGameOver) {
                
                game->mBoard[row][col] = 'X';
                game->mBoardChanged = true;
                
                int result = TicTacToe_checkGameState(game);
                if (result > 0) {
                    game->mGameOver = true;
                    game->mWinner = result;
                    return FCERROR_NOERROR;
                }
                
                int move[2];
                FcMiniMax_Move3x3(move, game->mBoard, 'O');
                game->mBoard[move[0]][move[1]] = 'O';
                game->mBoardChanged = true;
                
                result = TicTacToe_checkGameState(game);
                if (result > 0) {
                    game->mGameOver = true;
                    game->mWinner = result;
                }
                
            }
            else if (game->mGameOver) {
                TicTacToe_reset(game);
                game->mBoardChanged = true;
            }
        }
    }
    //if (pInput->mType ==FCUI_INPUT_DEVICE_KEYBOARD)
	//	if (pInput->mEvent.mKeyboard.keyEvent == FCWINDOW_KEYBOARD_PRESS) {
	//		FcUI_Camera_Keyboard(&game->mCamera, pInput->mEvent.mKeyboard.keyCode, 1);
	//	}
    return FCERROR_NOERROR;
}

FcError_t TicTacToe(FcPlatform_t* platform) {
    FcUI_Setting_t config;
    TicTacToe_t game = {0};
    FcUI_Input_t input = {0};
    FcError_t mError = FCERROR_NOERROR;
    memset(&config, 0, sizeof(config));

    
    config.mWindowConfig.mWidth = 800;
    config.mWindowConfig.mHeight = 800;
    config.mWindowConfig.mVSync = true;
    config.mGraphicsConfig.mTypeConfig = FCUI_CONFIG_GRAPHICS_GL_0;
    config.mGraphicsConfig.pResizeWindow = NULL;

    
    FCLIBSSAFECALLF(mError, FcUI(&game.mUI, platform, &config));
    
    FCLIBSSAFECALLF(mError, FcUI_GraphicsQueue_push_funcGL(&game.mUI, TicTacToe_initGL, &game));
    FCLIBSSAFECALLF(mError, FcUI_set_drawSceneGL(&game.mUI, TicTacToe_drawGL, &game));

    
    FCLIBSSAFECALLF(mError, FcUI_dispatch(&game.mUI));

gError:
    FCLIBSSAFECALLF(mError, FcUI_GraphicsQueue_push_funcGL(&game.mUI, TicTacToe_freeGL, &game));
    //FCLIBSSAFECALLF(mError, FcUI_free(&game.mUI));
    return mError;
}

#endif // _TICTACTOE_OPTIMIZED_H_