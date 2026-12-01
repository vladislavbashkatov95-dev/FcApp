#ifndef __FC_TETRIS_H__
#define __FC_TETRIS_H__

#include "FcLibs.h"
#include "FcGame.h"

typedef enum _TetrominoType_e {
    TETROMINO_I = 0,
    TETROMINO_O,
    TETROMINO_T,
    TETROMINO_S,
    TETROMINO_Z,
    TETROMINO_J,
    TETROMINO_L,
    TETROMINO_COUNT
} TetrominoType_e;


typedef struct _TetrominoAnimation_t {
    float startX, startY;
    float endX, endY;
    double startTime;
    double duration;
    bool isActive;
    bool isRotating;
    float startAngle;
    float endAngle;
} TetrominoAnimation_t;

typedef struct _Tetromino_t {
    TetrominoType_e type;
    int x, y;  
    int rotation;  
    uint32_t color;
    
    TetrominoAnimation_t animation;
    float currentX, currentY;
    float currentAngle;
} Tetromino_t;

#define TETRIS_DROP_INTERVAL 0.1F
#define TETRIS_GRID_WIDTH 25
#define TETRIS_GRID_HEIGHT 30
#define TETRIS_BLOCK_SIZE 1.0f
#define TETRIS_ANIMATION_SPEED 0.50f 
#define TETRIS_AI_INPUT_SIZE (TETRIS_GRID_WIDTH * TETRIS_GRID_HEIGHT + TETROMINO_COUNT * 2)
#undef TETRIS_AI_INPUT_SIZE
#define TETRIS_AI_INPUT_SIZE (30 + 3 + TETROMINO_COUNT * 2)

static const int TETROMINO_SHAPES[TETROMINO_COUNT][4][4] = {
    /* I */
    {
        {0, 0, 0, 0},
        {1, 1, 1, 1},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    },
    /* O */
    {
        {1, 1, 0, 0},
        {1, 1, 0, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    },
    /* T */
    {
        {0, 1, 0, 0},
        {1, 1, 1, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    },
    /* S */
    {
        {0, 1, 1, 0},
        {1, 1, 0, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    },
    /* Z */
    {
        {1, 1, 0, 0},
        {0, 1, 1, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    },
    /* J */
    {
        {1, 0, 0, 0},
        {1, 1, 1, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    },
    /* L */
    {
        {0, 0, 1, 0},
        {1, 1, 1, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    }
};

static const uint32_t TETROMINO_COLORS[TETROMINO_COUNT] = {
    0x00FFFFFF,  /* I - Cyan    */
    0xFFFF00FF,  /* O - Yellow  */
    0x800080FF,  /* T - Purple  */
    0x00FF00FF,  /* S - Green   */
    0xFF0000FF,  /* Z - Red     */
    0x0000FFFF,  /* J - Blue    */
    0xFFA500FF   /* L - Orange  */
};

#define REPLAY_BUFFER_SIZE 2048

typedef struct {
    float mInput[764];
    float mTarget[100];
    int mBestX, mBestRot;
} TetrisTrainingState_t;

typedef struct {
    float mInput[TETRIS_AI_INPUT_SIZE];  
    float mReward;       
    int mAction;          
    bool mTerminal;       
} Experience_t;

typedef struct {
    Experience_t buffer[REPLAY_BUFFER_SIZE];
    int head; 
    int size; 
} ExperienceReplay_t;

typedef struct _TetrisGame_t {
    FcUI_t mUI;
    FcAudio_t       mAudio;
    FcGL_Program_t  mProgram;
    FcUI_Camera_t   mCamera;
    FcGame_Skybox_t mSkybox;

    ptrdiff_t mID_Slot;
    int mGrid[TETRIS_GRID_HEIGHT][TETRIS_GRID_WIDTH];
    uint32_t mGridColors[TETRIS_GRID_HEIGHT][TETRIS_GRID_WIDTH];
    Tetromino_t mCurrentPiece;
    int mScore;
    int mLinesCleared;
    int mLevel;
    bool mGameOver;
    bool mPaused;

    double mLastDropTime;
    float mDropInterval;

    FcGame_Mesh_t* mBlockMesh;

    FcNN_t* mNN;
    bool mUseAI;
    bool mTrainAI;
    TetrisTrainingState_t mTraining;
    int mLastScore;
    int mNextPieceType;

    ExperienceReplay_t mReplay;  
    int mLastDropY;
} TetrisGame_t;

const char* Tetris_vertex = GLSL(

precision highp float;

in vec3 aPosition;
in vec2 aTexCoord;
in vec3 aNormCoord;

uniform mat4 mMVP;
uniform mat4 ModelViewMatrix;
uniform vec3 mCameraPosition;
uniform vec2 iResolution;

out vec2 fTexCoord;
out vec3 fNorm;
out vec3 fLightPosition;
out vec3 fPosition;

void main() {
    fLightPosition = vec3(ModelViewMatrix * vec4(mCameraPosition, 1.0));
    fPosition = vec3(ModelViewMatrix * vec4(aPosition, 1.0));

    fNorm = normalize(aNormCoord);
    fTexCoord = aTexCoord;
    gl_Position = mMVP * vec4(aPosition, 1);
}
);

const char* Tetris_fragment = GLSL(

precision highp float;

out vec4 FragColor;

in vec2 fTexCoord;
in vec3 fNorm;
in vec3 fLightPosition;
in vec3 fPosition;

uniform vec4 uBlockColor; 

vec3 ads(vec3 mPosition, vec3 norm) {
    vec3 n = normalize(norm);
    vec3 s = normalize(fLightPosition - mPosition);
    vec3 v = normalize(-mPosition);
    vec3 r = reflect(-s, n);

    vec3 ambient = vec3(0.2);
    vec3 diffuse = vec3(max(dot(s, n), 0.0)) * 0.6;
    vec3 specular = vec3(pow(max(dot(r, v), 0.0), 32.0)) * 0.3;
    
    return (ambient + diffuse + specular);
}

void main() {
    vec3 lighting = ads(fPosition, fNorm);
    FragColor = vec4(uBlockColor.rgb * lighting, uBlockColor.a);
}
);

FCDEF FcError_t Tetris_freeAI(TetrisGame_t* game);
FCDEF void Tetris_saveWeights(TetrisGame_t* game);
FCDEF size_t Tetris_updateGL(FcWindow_t* pWindow, void* pData);
FCDEF void Tetris_rotatePiece(TetrisGame_t* game, double currentTime);
FCDEF void Tetris_movePiece(TetrisGame_t* game, int dx, int dy, double currentTime);
FCDEF void Tetris_expReplay_add(TetrisGame_t* game, float* input, float reward, int action, bool terminal);
FCDEF void Tetris_expReplay_train(TetrisGame_t* game);

FCDEF void Tetris_saveWeights(TetrisGame_t* game) {
    if (!game || !game->mNN) {
        printf("[AI] No neural network loaded.\n");
        return;
    }

    FcError_t err = FcNN_save(game->mNN, "ai_weights.bin");
    if (err == FCNN_ERROR_NOERROR) {
        printf("[AI] Weights saved to ai_weights.bin\n");
    } else {
        printf("[AI] Failed to save weights. Error: %zu\n", err);
    }
}

FCDEF void Tetris_loadWeights(TetrisGame_t* game) {
    if (!game) return;

    Tetris_freeAI(game);

    FcNN_Config_t config;
    memset(&config, 0, sizeof(config));

    FcNN_Config(&config, 0.001f, TETRIS_AI_INPUT_SIZE, 1);
    FcNN_Config_pushConnected(&config, 32, NN_RELU);
    FcNN_Config_pushConnected(&config, 16, NN_RELU);
    FcNN_Config_pushConnected(&config, TETRIS_GRID_WIDTH * 4, NN_LINEAR);

    FcError_t err = FcNN_load(&game->mNN, "ai_weights.bin", &config);
    FcNN_Config_free(&config);

    if (err == FCNN_ERROR_NOERROR) {
        game->mUseAI = true;
        printf("[AI] Weights loaded from ai_weights.bin\n");
    } else {
        printf("[AI] Failed to load weights. Error: %zu\n", err);
    }
}

FCDEF void Tetris_aiStateToInput(const TetrisGame_t* game, float* input) {
    memset(input, 0, TETRIS_AI_INPUT_SIZE * sizeof(float));
    int idx = 0;

    for (int y = 0; y < TETRIS_GRID_HEIGHT; y++) {
        int filled = 0;
        for (int x = 0; x < TETRIS_GRID_WIDTH; x++) {
            filled += game->mGrid[y][x];
        }
        input[idx++] = (float)filled / TETRIS_GRID_WIDTH;
    }

    float maxHeight = 0.0f;
    int holes = 0;
    int colHeights[25] = {0};

    for (int x = 0; x < TETRIS_GRID_WIDTH; x++) {
        for (int y = 0; y < TETRIS_GRID_HEIGHT; y++) {
            if (game->mGrid[y][x]) {
                colHeights[x] = TETRIS_GRID_HEIGHT - y;
                if (colHeights[x] > maxHeight) maxHeight = colHeights[x];
                break;
            }
        }
    }

    for (int x = 0; x < TETRIS_GRID_WIDTH; x++) {
        bool foundBlock = false;
        for (int y = 0; y < TETRIS_GRID_HEIGHT; y++) {
            if (game->mGrid[y][x]) {
                foundBlock = true;
            } else if (foundBlock && !game->mGrid[y][x]) {
                holes++;
            }
        }
    }

    input[idx++] = maxHeight / (float)TETRIS_GRID_HEIGHT;
    input[idx++] = (float)holes / (TETRIS_GRID_WIDTH * TETRIS_GRID_HEIGHT);
    input[idx++] = (float)game->mLinesCleared / 100.0f;

    input[idx + game->mCurrentPiece.type] = 1.0f;
    idx += TETROMINO_COUNT;

    input[idx + game->mNextPieceType] = 1.0f;
    idx += TETROMINO_COUNT;

    if (idx != TETRIS_AI_INPUT_SIZE) {
        printf("ERROR: input size mismatch: %d (expected %d)\n", idx, TETRIS_AI_INPUT_SIZE);
    }
}

FCDEF FcError_t Tetris_initAI(TetrisGame_t* game) {
    FcError_t mError = FCERROR_NOERROR;

    FcNN_Config_t config;
    memset(&config, 0, sizeof(config));

    FcNN_Config(&config, 0.001f, TETRIS_AI_INPUT_SIZE, 1);
    FcNN_Config_pushConnected(&config, 32, NN_RELU);
    FcNN_Config_pushConnected(&config, 16, NN_RELU);
    FcNN_Config_pushConnected(&config, TETRIS_GRID_WIDTH * 4, NN_LINEAR);  

    FCLIBSSAFECALLF(mError, FcNN(&game->mNN, &config));

gError:
    FcNN_Config_free(&config);
    return mError;
}

FCDEF FcError_t Tetris_freeAI(TetrisGame_t* game) {
    FcError_t mError = FCERROR_NOERROR;
    if (game->mNN) {
        FCLIBSSAFECALLF(mError, FcNN_free(&game->mNN));
        game->mNN = NULL;
    }
    gError:
    return mError;
}

FCDEF void Tetris_aiChooseMove(TetrisGame_t* game, double currentTime) {
    if (!game->mNN || game->mGameOver || game->mPaused) return;

    float input[TETRIS_AI_INPUT_SIZE];
    Tetris_aiStateToInput(game, input);

    float* output = FcNN_forward(game->mNN, input, TETRIS_AI_INPUT_SIZE);
    if (!output) return;

    int bestAction = 0;
    float bestScore = output[0];
    for (int i = 1; i < TETRIS_GRID_WIDTH * 4; i++) {
        if (output[i] > bestScore) {
            bestScore = output[i];
            bestAction = i;
        }
    }

    int bestX = bestAction / 4;
    int bestRot = bestAction % 4;

    int rotateAttempts = 0;
    while (game->mCurrentPiece.rotation != bestRot && rotateAttempts < 4) {
        Tetris_rotatePiece(game, currentTime);
        rotateAttempts++;
    }
    int dx = bestX - game->mCurrentPiece.x;
    int steps = abs(dx);
    int direction = (dx > 0) ? 1 : -1;

    for (int i = 0; i < steps; i++) {
        Tetris_movePiece(game, direction, 0, currentTime);
    }
}


FCDEF FcMatrix4x4f_t FcMatrix4x4f_translation(float x, float y, float z) {
    FcMatrix4x4f_t matrix = { 0 };
    matrix.m[0][0] = 1.0f; matrix.m[1][1] = 1.0f; matrix.m[2][2] = 1.0f; matrix.m[3][3] = 1.0f;
    matrix.m[3][0] = x;    matrix.m[3][1] = y;    matrix.m[3][2] = z;
    return matrix;
}

FCDEF void Tetris_drawBlock_GL(TetrisGame_t* game, float x, float y, uint32_t color, const FcMatrix4x4f_t* pView, const FcMatrix4x4f_t* pProj, GLint locMVP, GLint locMV, GLint locColor) {
    FcGame_Mesh_t* mesh;
    FcMatrix4x4f_t mModel, mModelView, mMVP;
    float r, g, b, a;
    const FcPlatform_GL_t* pPlatform_GL;
    if (!game || !game->mBlockMesh || game->mProgram.mID == 0) return;

    mesh = game->mBlockMesh;
    pPlatform_GL = mesh->pPlatform_GL;
    
    mModel = FcMatrix4x4f_translation(x * TETRIS_BLOCK_SIZE, y * TETRIS_BLOCK_SIZE, 0.0f);
    
    mModelView = FcMatrix4x4f_multiply_mm(&mModel, (FcMatrix4x4f_t*)pView);
    mMVP = FcMatrix4x4f_multiply_mm(&mModelView, (FcMatrix4x4f_t*)pProj);

    if (locMVP != -1) glUniformMatrix4fv(locMVP, 1, GL_FALSE, mMVP.ml);
    if (locMV != -1) glUniformMatrix4fv(locMV, 1, GL_FALSE, mModelView.ml);

    if (locColor != -1) {
        r = ((color >> 24) & 0xFF) / 255.0f;
        g = ((color >> 16) & 0xFF) / 255.0f;
        b = ((color >> 8) & 0xFF) / 255.0f;
        a = (color & 0xFF) / 255.0f;
        glUniform4f(locColor, r, g, b, a);
    }

    FcGL_Buffer_Array_bind_v3(mesh->pPlatform_GL, &mesh->mBuffer);
    glDrawArrays(mesh->mDrawMode, 0, mesh->mLength);
}

FCDEF void Tetris_initTetromino(Tetromino_t* piece, TetrominoType_e type) {
    piece->type = type;
    piece->x = TETRIS_GRID_WIDTH / 2 - 2;
    piece->y = TETRIS_GRID_HEIGHT - 1;
    piece->rotation = 0;
    piece->color = TETROMINO_COLORS[type];
    
    piece->animation.isActive = false;
    piece->animation.isRotating = false;
    piece->currentX = (float)piece->x;
    piece->currentY = (float)piece->y;
    piece->currentAngle = 0.0f;
}

FCDEF float Tetris_easeInOutQuad(float t) {
    return t < 0.5f ? 2.0f * t * t : 1.0f - powf(2.0f * (1.0f - t), 2.0f) / 2.0f;
}

FCDEF float Tetris_normalizeAngle(float angle) {
    while (angle < 0.0f) angle += 2.0f * (float)M_PI;
       while (angle >= 2.0f * (float)M_PI) angle -= 2.0f * (float)M_PI;
           return angle;
}
        
FCDEF float Tetris_shortestAngle(float startAngle, float endAngle) {
    float diff = endAngle - startAngle;
        while (diff < -M_PI) diff += 2.0f * (float)M_PI;
            while (diff > M_PI) diff -= 2.0f * (float)M_PI;
                return diff;
}

FCDEF void Tetris_startAnimation(Tetromino_t* piece, float startX, float startY, float endX, float endY, float startAngle, float endAngle, double duration, bool isRotating, double currentTime) {
    piece->animation.startX = startX;
    piece->animation.startY = startY;
    piece->animation.endX = endX;
    piece->animation.endY = endY;
    piece->animation.startAngle = startAngle;
    piece->animation.endAngle = endAngle;
    piece->animation.startTime = currentTime; 
    piece->animation.duration = duration;
    piece->animation.isActive = true;
    piece->animation.isRotating = isRotating;
}

FCDEF void Tetris_updateAnimation(Tetromino_t* piece, double currentTime) {
    double elapsed;
    float t, easedT;

    if (!piece->animation.isActive) {
        return;
    }

    if (piece->animation.startTime == 0.0) {
        piece->animation.startTime = currentTime;
    }

    elapsed = currentTime - piece->animation.startTime;
    t = (float)(elapsed / piece->animation.duration);

    if (t >= 1.0f) {
        piece->animation.isActive = false;
        piece->currentX = piece->animation.endX;
        piece->currentY = piece->animation.endY;
        piece->currentAngle = piece->animation.endAngle;
    } 
    else 
    {
        easedT = Tetris_easeInOutQuad(t);
        
        piece->currentX = piece->animation.startX + (piece->animation.endX - piece->animation.startX) * easedT;
        piece->currentY = piece->animation.startY + (piece->animation.endY - piece->animation.startY) * easedT;

        if (piece->animation.isRotating) {
            float angleDiff = Tetris_shortestAngle(piece->animation.startAngle, piece->animation.endAngle);
            piece->currentAngle = piece->animation.startAngle + angleDiff * easedT;
        }
    }
}

FCDEF int getRotatedShape(const int baseShape[4][4], int rotation, int i, int j) {
    switch (rotation) {
        case 0: return baseShape[i][j];
        case 1: return baseShape[3 - j][i];
        case 2: return baseShape[3 - i][3 - j];
        case 3: return baseShape[j][3 - i];
        default: return baseShape[i][j];
    }
}

FCDEF bool Tetris_isValidPosition(TetrisGame_t* game, int pieceX, int pieceY, int rotation, TetrominoType_e pieceType) {
    const int (*shape)[4] = TETROMINO_SHAPES[pieceType];
    int i, j, x, y;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (getRotatedShape(shape, rotation, i, j)) {
                x = pieceX + j;
                y = pieceY - i;
                
                if (x < 0 || x >= TETRIS_GRID_WIDTH) {
                    return false;
                }
                
                if (y >= TETRIS_GRID_HEIGHT) {
                    continue;
                }
                
                if (y < 0) {
                    return false;
                }
                
                if (game->mGrid[y][x]) {
                    return false;
                }
            }
        }
    }
    return true;
}

FCDEF void Tetris_lockPiece(TetrisGame_t* game) {
    int i, j, x, y, linesCleared, k, lx;
    bool lineComplete;
    int scoreTable[5] = {0, 100, 300, 500, 800};
    TetrominoType_e newType;
    int actualAction = game->mCurrentPiece.x * 4 + game->mCurrentPiece.rotation;

    float reward = 0.0f;
    if (game->mTrainAI) {
        if (linesCleared > 0) {
            reward += linesCleared * 100.0f;
        }
        int yDrop = game->mLastDropY - game->mCurrentPiece.y;
        if (yDrop > 0) {
            reward += yDrop * 2.0f;  
        }
        if (game->mGameOver) {
            reward = -10.0f;
        }
        Tetris_expReplay_add(game, game->mTraining.mInput, reward,
                             actualAction,
                             game->mGameOver);
    }

    game->mCurrentPiece.animation.isActive = false;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (getRotatedShape(TETROMINO_SHAPES[game->mCurrentPiece.type], game->mCurrentPiece.rotation, i, j)) {
                x = game->mCurrentPiece.x + j;
                y = game->mCurrentPiece.y - i;

                if (y >= 0 && y < TETRIS_GRID_HEIGHT && x >= 0 && x < TETRIS_GRID_WIDTH) {
                    game->mGrid[y][x] = 1;
                    game->mGridColors[y][x] = game->mCurrentPiece.color;
                }
            }
        }
    }

    linesCleared = 0;
    for (y = 0; y < TETRIS_GRID_HEIGHT; y++) {
        lineComplete = true;
        for (x = 0; x < TETRIS_GRID_WIDTH; x++) {
            if (!game->mGrid[y][x]) {
                lineComplete = false;
                break;
            }
        }

        if (lineComplete) {
            linesCleared++;
            for (k = y; k < TETRIS_GRID_HEIGHT - 1; k++) {
                for (lx = 0; lx < TETRIS_GRID_WIDTH; lx++) {
                    game->mGrid[k][lx] = game->mGrid[k + 1][lx];
                    game->mGridColors[k][lx] = game->mGridColors[k + 1][lx];
                }
            }
            for (lx = 0; lx < TETRIS_GRID_WIDTH; lx++) {
                game->mGrid[TETRIS_GRID_HEIGHT - 1][lx] = 0;
                game->mGridColors[TETRIS_GRID_HEIGHT - 1][lx] = 0;
            }
            y--; 
        }
    }

    if (linesCleared > 0) {
        game->mLinesCleared += linesCleared;
        game->mScore += scoreTable[linesCleared] * game->mLevel;
        game->mLevel = 1 + (game->mLinesCleared / 10);
        game->mDropInterval = (1.0f - (game->mLevel - 1) * 0.07f);
        if (game->mDropInterval < 0.05f) game->mDropInterval = 0.05f;
    }

    newType = (TetrominoType_e)(rand() % TETROMINO_COUNT);
    Tetris_initTetromino(&game->mCurrentPiece, newType);

    game->mNextPieceType = rand() % TETROMINO_COUNT; 

    if (game->mTrainAI && linesCleared > 0 && game->mNN || game->mGameOver) {
        Tetris_expReplay_train(game);
    }

    if (!Tetris_isValidPosition(game, game->mCurrentPiece.x, game->mCurrentPiece.y, game->mCurrentPiece.rotation, game->mCurrentPiece.type)) {
        game->mGameOver = true;
    }
}


FCDEF void Tetris_expReplay_add(TetrisGame_t* game, float* input, float reward, int action, bool terminal) {
    int idx = game->mReplay.head;

    memcpy(game->mReplay.buffer[idx].mInput, input, TETRIS_AI_INPUT_SIZE * sizeof(float));
    game->mReplay.buffer[idx].mReward = reward;
    game->mReplay.buffer[idx].mAction = action;
    game->mReplay.buffer[idx].mTerminal = terminal;

    game->mReplay.head = (game->mReplay.head + 1) % REPLAY_BUFFER_SIZE;
    if (game->mReplay.size < REPLAY_BUFFER_SIZE) game->mReplay.size++;
}

FCDEF void Tetris_expReplay_train(TetrisGame_t* game) {
    Experience_t* exp;
    float inputs[1][TETRIS_AI_INPUT_SIZE];
    float targets[1][100];
    FcNN_Train_Config_t config;
    int batchSize = 1;

    if (game->mReplay.size < batchSize) batchSize = game->mReplay.size;
    if (batchSize <= 0) return;

    for (int i = 0; i < batchSize; i++) {
        int idx = (game->mReplay.head - batchSize + i + REPLAY_BUFFER_SIZE) % REPLAY_BUFFER_SIZE;
        exp = &game->mReplay.buffer[idx];

        memcpy(inputs[i], exp->mInput, TETRIS_AI_INPUT_SIZE * sizeof(float));

        float* currentQValues = FcNN_forward(game->mNN, inputs[i], TETRIS_AI_INPUT_SIZE);

        if (currentQValues) {
            memcpy(targets[i], currentQValues, 100 * sizeof(float));
        }
        else {
            memset(targets[i], 0, 100 * sizeof(float));
        }

        if (exp->mAction < 0 || exp->mAction >= 100) {
            printf("WARNING: invalid action %d (expected 0..99)\n", exp->mAction);
            continue;
        }

        float reward = exp->mReward;
        if (reward > 100.0f) reward = 1.0f;
        if (reward < -10.0f) reward = -1.0f;

        targets[i][exp->mAction] = reward;
    }

    config.mTrainData = inputs[0];
    config.mTargetData = targets[0];
    config.mLengthInput = TETRIS_AI_INPUT_SIZE;
    config.mLengthOutput = 100;
    config.mNumberTrain = (size_t)batchSize;
    config.mNumberEpoche = 1;

    float err = FcNN_train(game->mNN, &config);
    printf("[AI] trained on %d sample(s), error: %.5f\n", batchSize, err);
}



FCDEF void Tetris_movePiece(TetrisGame_t* game, int dx, int dy, double currentTime) {
    if (!game || game->mGameOver || game->mPaused) return;

    int targetX = game->mCurrentPiece.x + dx;
    int targetY = game->mCurrentPiece.y + dy;

    if (Tetris_isValidPosition(game, targetX, targetY, game->mCurrentPiece.rotation, game->mCurrentPiece.type)) {
        Tetris_startAnimation(
            &game->mCurrentPiece,
            game->mCurrentPiece.currentX, game->mCurrentPiece.currentY,
            (float)targetX, (float)targetY,
            game->mCurrentPiece.currentAngle, game->mCurrentPiece.currentAngle,
            TETRIS_ANIMATION_SPEED, false, currentTime
        );

        game->mCurrentPiece.x = targetX;
        game->mCurrentPiece.y = targetY;
    }
}


FCDEF void Tetris_dropPiece(TetrisGame_t* game, double currentTime) {
    if (!game || game->mGameOver || game->mPaused) return;

    int targetY = game->mCurrentPiece.y - 1;

    if (Tetris_isValidPosition(game, game->mCurrentPiece.x, targetY, game->mCurrentPiece.rotation, game->mCurrentPiece.type)) {
        Tetris_startAnimation(
            &game->mCurrentPiece,
            game->mCurrentPiece.currentX, game->mCurrentPiece.currentY,
            (float)game->mCurrentPiece.x, (float)targetY,
            game->mCurrentPiece.currentAngle, game->mCurrentPiece.currentAngle,
            TETRIS_ANIMATION_SPEED * 0.6f, false, currentTime
        );
        game->mCurrentPiece.y = targetY;
    }
    else {
        Tetris_lockPiece(game);
    }
}

FCDEF void Tetris_rotatePiece(TetrisGame_t* game, double currentTime) {
    int oldRotation = game->mCurrentPiece.rotation;
    int kickTests[4][2] = { {-1, 0}, {1, 0}, {0, 1}, {0, 2} };
    int kickX = 0, kickY = 0;
    int t;
    float targetAngle;
    bool kickFound = false;

    game->mCurrentPiece.rotation = (game->mCurrentPiece.rotation + 1) % 4;
    float fullRotations = floorf(game->mCurrentPiece.currentAngle / (2.0f * (float)M_PI));
    targetAngle = fullRotations * 2.0f * (float)M_PI + (game->mCurrentPiece.rotation * (float)(M_PI / 2.0f));
    
    if (!Tetris_isValidPosition(game, game->mCurrentPiece.x, game->mCurrentPiece.y, game->mCurrentPiece.rotation, game->mCurrentPiece.type)) {
        
        for (t = 0; t < 4; t++) {
            kickX = kickTests[t][0];
            kickY = kickTests[t][1];
            if (Tetris_isValidPosition(game, game->mCurrentPiece.x + kickX, game->mCurrentPiece.y + kickY, game->mCurrentPiece.rotation, game->mCurrentPiece.type)) {
                kickFound = true;
                break;
            }
        }

        if (kickFound) {
            Tetris_startAnimation(&game->mCurrentPiece, 
                game->mCurrentPiece.currentX, game->mCurrentPiece.currentY, 
                (float)(game->mCurrentPiece.x + kickX), (float)(game->mCurrentPiece.y + kickY), 
                game->mCurrentPiece.currentAngle, targetAngle, 
                TETRIS_ANIMATION_SPEED, true, currentTime);
            
            game->mCurrentPiece.x += kickX;
            game->mCurrentPiece.y += kickY;
        }
        else {
            game->mCurrentPiece.rotation = oldRotation;
        }
    } else {
        Tetris_startAnimation(&game->mCurrentPiece, 
            game->mCurrentPiece.currentX, game->mCurrentPiece.currentY, 
            (float)game->mCurrentPiece.x, (float)game->mCurrentPiece.y, 
            game->mCurrentPiece.currentAngle, targetAngle, 
            TETRIS_ANIMATION_SPEED, true, currentTime);
    }
}


FCDEF FcError_t Tetris_initGL(FcWindow_t* pWindow, void* pGame) {
    FcError_t mError;
    TetrisGame_t* game;
    const FcPlatform_GL_t* pPlatform_GL;
    TetrominoType_e firstType;
    float gridWidth = TETRIS_GRID_WIDTH * TETRIS_BLOCK_SIZE;
    float gridHeight = TETRIS_GRID_HEIGHT * TETRIS_BLOCK_SIZE;
    float diagonal = sqrtf(gridWidth * gridWidth + gridHeight * gridHeight);
    float fov = 45.0f;
    float fovRad = fov * (float)M_PI / 180.0f;
    float distance = (diagonal / 2.0f) / tanf(fovRad / 2.0f);

    FcVec3f_t camPos = FcVec3f(
        gridWidth / 2.0f, 
        gridHeight / 2.0f, 
        distance + 1.0f 
    );

    mError = FCERROR_NOERROR;
    game = (TetrisGame_t*)pGame;
    pPlatform_GL = FcWindow_getPlatform_GL(pWindow);

    FCLIBSSAFECALLF(mError, FcGL_Program(pPlatform_GL, Tetris_vertex, NULL, NULL, Tetris_fragment, NULL, &game->mProgram));
    FCLIBSSAFECALLF(mError, FcGame_Skybox(pWindow, &game->mSkybox));

    game->mCamera = FcUI_Camera(&game->mUI.mWindow);

    FcUI_Camera_SetProjectionPerspective(&game->mUI.mWindow, &game->mCamera, 
        fov, 0.1f, 100.0f
    );

    FcUI_Camera_setPosition(&game->mUI.mWindow, &game->mCamera, camPos);
   


    FCLIBSSAFECALLF(mError, FcGame_Mesh_cube(&game->mBlockMesh, 1.0));
    FCLIBSSAFECALLF(mError, FcGame_Mesh_GL(pPlatform_GL, &game->mProgram, &game->mBlockMesh));

    memset(game->mGrid, 0, sizeof(game->mGrid));
    memset(game->mGridColors, 0, sizeof(game->mGridColors));
    game->mScore = 0;
    game->mLinesCleared = 0;
    game->mLevel = 1;
    game->mGameOver = 0; 
    game->mPaused = 0;   
    game->mDropInterval = TETRIS_DROP_INTERVAL;
    game->mLastDropTime = 0.0;

    firstType = (TetrominoType_e)(rand() % TETROMINO_COUNT);
    Tetris_initTetromino(&game->mCurrentPiece, firstType);

    glDepthMask(GL_TRUE);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
gError:
    return mError;
}

FCDEF FcError_t Tetris_freeGL(FcWindow_t* pWindow, void* pGame) {
    FcError_t mError = FCERROR_NOERROR;
    TetrisGame_t* game = (TetrisGame_t*)pGame;
    const FcPlatform_GL_t* pPlatform_GL = FcWindow_getPlatform_GL(pWindow);

    FcGame_Mesh_free(pWindow, &game->mBlockMesh);
    FcGL_Program_free(pPlatform_GL, &game->mProgram);
    FCLIBSSAFECALLF(mError, FcGame_Skybox_free(&game->mSkybox));
gError:
    return mError;
}

FCDEF size_t Tetris_drawGL(FcWindow_t* pWindow, void* pData) {
    TetrisGame_t* game = (TetrisGame_t*)pData;
    const FcPlatform_GL_t* pPlatform_GL = FcWindow_getPlatform_GL(pWindow);
    
    GLint locMVP, locModelView, locCam, locColor;
    FcMatrix4x4f_t mView, mProj;
    double currentTime;
    int x, y, i, j;
    uint32_t wallColor;
    
    Tetromino_t* piece;
    FcMatrix4x4f_t mPieceTranslate, mRawRotate, mPieceModel,
                    mBlockLocal, mFinalModel, mModelView, mMVP;
    FcVec3f_t axisZ;
    float r, g, b, a;

    FcGame_Skybox_draw(&game->mSkybox, &game->mCamera, 50.0f);

    FcGL_Program_bind(pPlatform_GL, &game->mProgram);

    locMVP = glGetUniformLocation(game->mProgram.mID, "mMVP");
    locModelView = glGetUniformLocation(game->mProgram.mID, "ModelViewMatrix");
    locCam = glGetUniformLocation(game->mProgram.mID, "mCameraPosition");
    locColor = glGetUniformLocation(game->mProgram.mID, "uBlockColor");

    if (locCam != -1) {
        glUniform3f(locCam, game->mCamera.mPosition.m[0],
                           game->mCamera.mPosition.m[1],
                           game->mCamera.mPosition.m[2]);
    }

    mView = FcUI_Camera_GetViewMatrix(&game->mCamera);
    mProj = FcUI_Camera_GetProjectionMatrix(&game->mCamera);

    currentTime = FcWindow_getTimeSec(pWindow);
    Tetris_updateAnimation(&game->mCurrentPiece, currentTime);


    for (y = 0; y < TETRIS_GRID_HEIGHT; y++) {
        for (x = 0; x < TETRIS_GRID_WIDTH; x++) {
            if (game->mGrid[y][x]) {
                Tetris_drawBlock_GL(game, (float)x, (float)y,
                    game->mGridColors[y][x], &mView, &mProj,
                    locMVP, locModelView, locColor);
            }
        }
    }

    if (!game->mGameOver) {
        piece = &game->mCurrentPiece;
        
        if (!piece->animation.isActive) {
            piece->currentX = (float)piece->x;
            piece->currentY = (float)piece->y;
            piece->currentAngle = piece->rotation * (float)(M_PI / 2.0);
        }

        mPieceTranslate = FcMatrix4x4f_translation(
            (piece->currentX + 1.5f) * TETRIS_BLOCK_SIZE,
            (piece->currentY - 1.5f) * TETRIS_BLOCK_SIZE,
            0.0f
        );
        
        axisZ = FcVec3f(0.0f, 0.0f, 1.0f);
        mRawRotate = FcMatrix4x4f_rotation(piece->currentAngle, axisZ);

        r = ((piece->color >> 24) & 0xFF) / 255.0f;
        g = ((piece->color >> 16) & 0xFF) / 255.0f;
        b = ((piece->color >> 8) & 0xFF) / 255.0f;
        a = (piece->color & 0xFF) / 255.0f;
        if (locColor != -1) glUniform4f(locColor, r, g, b, a);

        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                if (getRotatedShape(TETROMINO_SHAPES[piece->type], 0, i, j)) {
                    mBlockLocal = FcMatrix4x4f_translation(
                        ((float)j - 1.5f) * TETRIS_BLOCK_SIZE,
                        (-(float)i + 1.5f) * TETRIS_BLOCK_SIZE,
                        0.0f);
                    FcMatrix4x4f_t mRot = FcMatrix4x4f_multiply_mm(
                        &mBlockLocal, &mRawRotate);
                    mFinalModel = FcMatrix4x4f_multiply_mm(
                        &mRot, &mPieceTranslate);
                    
                    mModelView = FcMatrix4x4f_multiply_mm(
                        &mFinalModel, &mView);
                    mMVP = FcMatrix4x4f_multiply_mm(
                        &mModelView, &mProj);

                    if (locMVP != -1)
                        glUniformMatrix4fv(locMVP, 1, GL_FALSE, mMVP.ml);
                    if (locModelView != -1)
                        glUniformMatrix4fv(locModelView, 1, GL_FALSE, mModelView.ml);

                    FcGame_Mesh_draw_GL(&game->mBlockMesh);
                }
            }
        }
    }

    wallColor = 0x555566FF;
    for (y = 0; y < TETRIS_GRID_HEIGHT; y++) {
        Tetris_drawBlock_GL(game, -1.0f, (float)y, wallColor,
            &mView, &mProj, locMVP, locModelView, locColor);
        Tetris_drawBlock_GL(game, (float)TETRIS_GRID_WIDTH, (float)y, wallColor,
            &mView, &mProj, locMVP, locModelView, locColor);
    }
    for (x = -1; x <= TETRIS_GRID_WIDTH; x++) {
        Tetris_drawBlock_GL(game, (float)x, -1.0f, wallColor,
            &mView, &mProj, locMVP, locModelView, locColor);
    }
    
    Tetris_updateGL(pWindow, game);
    return 0;
}

size_t FcTetris_testInput(FcUI_Input_data_t* pInput, void* pGame) {
    FcError_t mError = FCERROR_NOERROR;
    TetrisGame_t* game = (TetrisGame_t*)pGame;
    double inputTime;
    TetrominoType_e newType;
    FcNN_Config_t config;

    memset(&config, 0, sizeof(config));

    switch (pInput->mType) {
    case FCUI_INPUT_DEVICE_TOUCH:
    case FCUI_INPUT_DEVICE_MOUSE:
        switch (pInput->mEvent.mMouse.mouseKeyCode) {
            case FCWINDOW_MOUSE_Motion:
		        //FcUI_Camera_ProcessMouseMovement(&game->mCamera, pInput->mEvent.mMouse.x, pInput->mEvent.mMouse.y);
                break;
            case FCWINDOW_MOUSE_ScrollUp:
                FcUI_Camera_Scroll(&game->mCamera, 1);
                break;
            case FCWINDOW_MOUSE_ScrollDown:
                FcUI_Camera_Scroll(&game->mCamera, -1);
                break;
        }
        break; 
    case FCUI_INPUT_DEVICE_KEYBOARD:
        if (pInput->mEvent.mKeyboard.keyEvent == FCWINDOW_KEYBOARD_PRESS) {
            inputTime = FcWindow_getTimeSec(&game->mUI.mWindow.mWindow);
            FcUI_Camera_Keyboard(&game->mCamera, pInput->mEvent.mKeyboard.keyCode, 1);
            switch (pInput->mEvent.mKeyboard.keyCode) {
            case 0x41: /* 'A' - Left */
                Tetris_movePiece(game, -1, 0, inputTime);
                break;
            case 0x44: /* 'D' - Right */
                Tetris_movePiece(game, 1, 0, inputTime);
                break;
            case 0x53: /* 'S' - Down */
                Tetris_dropPiece(game, inputTime);
                break;
            case 0x57: /* 'W' - Rotate */
                Tetris_rotatePiece(game, inputTime);
                break;
            case 0x20: /* Space - Hard drop */
                while (Tetris_isValidPosition(game, game->mCurrentPiece.x, game->mCurrentPiece.y - 1, game->mCurrentPiece.rotation, game->mCurrentPiece.type)) {
                    game->mCurrentPiece.y--;
                }
                game->mCurrentPiece.currentY = (float)game->mCurrentPiece.y;
                Tetris_lockPiece(game);
                break;
            case 0x49: // 'I' — включить/выключить AI
                game->mUseAI = !game->mUseAI;
                printf("AI %s\n", game->mUseAI ? "enabled" : "disabled");
                break;
            case 0x4C: /* 'L' - Load AI Weights */
                Tetris_loadWeights(game);
                break;
            case 0x50: /* 'P' - Pause */
                game->mPaused = !game->mPaused;
                break;
            case 0x52: /* 'R' - Reset */
                if (game->mGameOver) {
                    memset(game->mGrid, 0, sizeof(game->mGrid));
                    memset(game->mGridColors, 0, sizeof(game->mGridColors));
                    game->mScore = 0;
                    game->mLinesCleared = 0;
                    game->mLevel = 1;
                    game->mGameOver = false;
                    game->mPaused = false;
                    game->mDropInterval = TETRIS_DROP_INTERVAL;
					game->mLastDropTime = 0.0;

					TetrominoType_e newType = (TetrominoType_e)(rand() % TETROMINO_COUNT);
					Tetris_initTetromino(&game->mCurrentPiece, newType);
				}
				break;
                
            case 0x54: /* 'T' - Toggle AI Training */
                game->mTrainAI = !game->mTrainAI;
                if (game->mTrainAI && !game->mNN) {
                    
                    FCLIBSSAFECALLF(mError, Tetris_initAI(game));
                    //game->mUseAI = true;
                } else {
                    printf("AI training %s\n", game->mTrainAI ? "enabled" : "disabled");
                }
                break;
            case 0x59: /* 'Y' - Save AI Weights */
                Tetris_saveWeights(game);
                break;
			}
		}
		break;
	case FCUI_INPUT_WINDOW_EVENT:
		if (pInput->mEvent.mEvent.uMsg == FCWINDOW_EVENT_CREATE) {

            FCLIBSSAFECALLF(mError, FcAudio(&game->mAudio));
            //FCLIBSSAFECALLF(mError, FcAudio_LoadAudio(&game->mAudio, &game->mID_Slot, TEXT("C:\\Users\\human\\Downloads\\wav_15s_sample_file_1.3MB.wav")));
            //FCLIBSSAFECALLF(mError, FcAudio_Play(&game->mAudio, game->mID_Slot));
            //FCLIBSSAFECALLF(mError, FcAudio_SetLooping(&game->mAudio, game->mID_Slot, true));

			FCLIBSSAFECALLF(mError, FcUI_GraphicsQueue_push_funcGL(&game->mUI, Tetris_initGL, game));
			FcUI_GraphicsQueue_sync(&game->mUI);
			FCLIBSSAFECALLF(mError, FcUI_set_drawSceneGL(&game->mUI, Tetris_drawGL, game));
			break;
		}
		else if (pInput->mEvent.mEvent.uMsg == FCWINDOW_EVENT_DESTROY) {
			FCLIBSSAFECALLF(mError, FcUI_GraphicsQueue_push_funcGL(&game->mUI, Tetris_freeGL, game));
            FCLIBSSAFECALLF(mError, Tetris_freeAI(game));
            //FCLIBSSAFECALLF(mError, FcAudio_Free(&game->mAudio, game->mID_Slot));
            FCLIBSSAFECALLF(mError, FcAudio_Shutdown(&game->mAudio));
		}
        else if (pInput->mEvent.mEvent.uMsg == FCWINDOW_EVENT_RESIZE){
            int winWidth = FcUI_Window_getClientWidth(&game->mUI.mWindow);
            int winHeight = FcUI_Window_getClientHeight(&game->mUI.mWindow);

            float gridWidth = TETRIS_GRID_WIDTH * TETRIS_BLOCK_SIZE; 
            float gridHeight = TETRIS_GRID_HEIGHT * TETRIS_BLOCK_SIZE; 

            float diagonal = sqrtf(gridWidth * gridWidth + gridHeight * gridHeight);
            float fovY_deg = 45.0f;
            float fovY_rad = fovY_deg * (float)M_PI / 180.0f;
            float baseDistance = (diagonal / 2.0f) / tanf(fovY_rad / 2.0f); 

            float aspect = (float)winWidth / (float)winHeight;
            if (aspect > 1.0f) 
                aspect = 1.0f;
            float fovX_rad = 2.0f * atanf(aspect * tanf(fovY_rad / 2.0f));
            float fovX_deg = fovX_rad * 180.0f / (float)M_PI;

            float fovX_initial_rad = 45.0f * (float)M_PI / 180.0f; 
            float k = baseDistance * tanf(fovX_initial_rad / 2.0f);
            float distance = k / tanf(fovX_rad / 2.0f);

            FcUI_Camera_SetProjectionPerspective(&game->mUI.mWindow, &game->mCamera,
                fovY_deg, 0.1f, 200.0f);

            float cx = gridWidth / 2.0f;
            float cy = gridHeight / 2.0f;
            FcVec3f_t camPos = FcVec3f(cx, cy, distance);
            FcUI_Camera_setPosition(&game->mUI.mWindow, &game->mCamera, camPos);
        }
		break;
	}
gError:
    FcNN_Config_free(&config);
	return mError;
}

FCDEF size_t Tetris_updateGL(FcWindow_t* pWindow, void* pData) {
    TetrisGame_t* game = (TetrisGame_t*)pData;
    if (!game) return 1;

    if (game->mPaused || game->mGameOver) {
        return 0;
    }

    double currentTimeInSeconds = FcWindow_getTimeSec(pWindow);

    if (game->mLastDropTime == 0.0) {
        game->mLastDropTime = currentTimeInSeconds;
        return 0;
    }

    if (game->mUseAI && game->mCurrentPiece.y == (TETRIS_GRID_HEIGHT - 1) &&
        !game->mCurrentPiece.animation.isActive) {

        if (game->mTrainAI) {
            Tetris_aiStateToInput(game, game->mTraining.mInput);
            game->mTraining.mBestX = game->mCurrentPiece.x;
            game->mTraining.mBestRot = game->mCurrentPiece.rotation;
            game->mLastScore = game->mScore;
        }

        Tetris_aiChooseMove(game, currentTimeInSeconds);
    }

    if (!game->mCurrentPiece.animation.isActive &&
        (currentTimeInSeconds - game->mLastDropTime >= (double)game->mDropInterval)) {

        Tetris_dropPiece(game, currentTimeInSeconds);

        game->mLastDropTime = currentTimeInSeconds;
    }

    return 0;
}

FCDEF FcError_t FcTetris(FcPlatform_t* pPlatform) {
    FcError_t mError = FCERROR_NOERROR;

    TetrisGame_t* game = (TetrisGame_t*)calloc(1, sizeof(TetrisGame_t));
    if (!game) return FCERROR_MALLOC_OOM;

    FcUI_Setting_t config;
    memset(&config, 0, sizeof(config));

    config.mWindowConfig.mX = 100;
    config.mWindowConfig.mY = 100;
    config.mWindowConfig.mWidth = 800;
    config.mWindowConfig.mHeight = 800;
    config.mWindowConfig.mVSync = true;
    config.mWindowConfig.mFullscreen = false;

    config.mWindowConfig.mFunction = FcTetris_testInput;
    config.mWindowConfig.mData = game;

    config.mGraphicsConfig.mTypeConfig = FCUI_CONFIG_GRAPHICS_GL_0;
    config.mGraphicsConfig.pResizeWindow = NULL;
    config.mGraphicsConfig.mData = NULL;

    FCLIBSSAFECALLF(mError, FcUI_Object(&config.mObjects));

    FCLIBSSAFECALLF(mError, FcUI(&game->mUI, pPlatform, &config));

    FCLIBSSAFECALLF(mError, FcUI_dispatch(&game->mUI));


gError:
    if (game) {
        free(game);
    }
    return mError;
}


#endif // __FC_TETRIS_H__
