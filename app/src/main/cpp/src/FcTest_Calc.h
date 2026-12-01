    #ifndef _FCTEST_CALC_H_
#define _FCTEST_CALC_H_

#include "FcLibs.h"
#include <stdlib.h>

// --- STRUCTS & TYPES ---

typedef struct _FcTest_Calc_t {
    FcUI_t     mUI;
    size_t     mOffsetScreen;
    _TCHAR     mScreenInput[256];
} FcTest_Calc_t;

enum FcTest_Calc_e {
    FCTEST_CALC_MENU_COMMA, FCTEST_CALC_MENU_ZERO, FCTEST_CALC_MENU_NONE,
    FCTEST_CALC_MENU_PLUS, FCTEST_CALC_MENU_EQUAL, FCTEST_CALC_MENU_MINUS,
    FCTEST_CALC_MENU_MULTIPLY, FCTEST_CALC_MENU_DIV,
    FCTEST_CALC_MENU_ONE, FCTEST_CALC_MENU_TWO, FCTEST_CALC_MENU_THREE,
    FCTEST_CALC_MENU_FOUR, FCTEST_CALC_MENU_FIVE, FCTEST_CALC_MENU_SIX,
    FCTEST_CALC_MENU_SEVEN, FCTEST_CALC_MENU_EIGHT, FCTEST_CALC_MENU_NINE,
    FCTEST_CALC_MENU_OPEN_PAREN, FCTEST_CALC_MENU_CLOSE_PAREN,
    FCTEST_CALC_TEXTVIEW_INPUT, FCTEST_CALC_TEXTVIEW_OUTPUT
};

typedef enum { // tokens
    FcCalc_Token_EndString = -1,
    FcCalc_Token_Error = -2,
    FcCalc_Token_Number = -3,
    FcCalc_Token_Operator = -4,
    FcCalc_Token_OpenParen = -5,
    FcCalc_Token_CloseParen = -6
} FcCalc_Token_e;

static const _TCHAR* FcCalc_BinOperator[] = { _T("*"), _T("/"), _T("+"), _T("-") };
static const ptrdiff_t FcCalc_BinOpPriority[] = { 2,2,1,1 };

typedef struct FcCalc_BinaryOperator_t {
    FcCalc_Token_e mToken;
    union {
        double     value;
        _TCHAR     op;
    } data;
    struct FcCalc_BinaryOperator_t *l, *r;
} FcCalc_BinaryOperator_t;

static void _skip_ws(_TCHAR** s) {
    while (**s && _istspace(**s)) ++(*s);
}

static ptrdiff_t _get_priority(_TCHAR c) {
    for (size_t i = 0; i < 4; ++i)
        if (FcCalc_BinOperator[i][0] == c) return FcCalc_BinOpPriority[i];
    return FcCalc_Token_Error;
}

void FcCalc_FreeTree(FcCalc_BinaryOperator_t* t) {
    if (!t) return;
    FcCalc_FreeTree(t->l);
    FcCalc_FreeTree(t->r);
    free(t);
}

// --- PARSER (CORE) ---

FCDEF ptrdiff_t FcCalc_ParseExpression(_TCHAR** s, FcCalc_BinaryOperator_t** res, int minPrec);
FCDEF ptrdiff_t FcCalc_ParseTerm(_TCHAR** s, FcCalc_BinaryOperator_t** res);
FCDEF ptrdiff_t FcCalc_ParseFactor(_TCHAR** s, FcCalc_BinaryOperator_t** res);

static FcCalc_BinaryOperator_t* FcCalc_Parse(_TCHAR* s) {
    FcCalc_BinaryOperator_t* res = NULL;
    if (!s || !*s) return NULL;
    ptrdiff_t tok = FcCalc_ParseExpression(&s, &res, 0);
    if (tok != FcCalc_Token_Number || !res) { FcCalc_FreeTree(res); return NULL; }
    _skip_ws(&s);
    if (*s) { FcCalc_FreeTree(res); return NULL; }
    return res;
}

static ptrdiff_t FcCalc_ParseExpression(_TCHAR** s, FcCalc_BinaryOperator_t** res, int minPrec) {
    FcCalc_BinaryOperator_t* left = NULL;
    ptrdiff_t tok = FcCalc_ParseFactor(s, &left);
    if (tok != FcCalc_Token_Number || !left) {
        FcCalc_FreeTree(left);
        return FcCalc_Token_Error;
    }

    while (1) {
        _TCHAR c = **s;
        ptrdiff_t p = _get_priority(c);
        if (p < 0 || p < minPrec) break;
        ++(*s);

        FcCalc_BinaryOperator_t* right = NULL;
        int nextMin = (c == '^') ? p : p + 1;
        tok = FcCalc_ParseExpression(s, &right, nextMin);
        if (tok != FcCalc_Token_Number) {
            FcCalc_FreeTree(left); FcCalc_FreeTree(right);
            return FcCalc_Token_Error;
        }

        FcCalc_BinaryOperator_t* n = (FcCalc_BinaryOperator_t*)malloc(sizeof *n);
        if (!n) { FcCalc_FreeTree(left); FcCalc_FreeTree(right); return FcCalc_Token_Error; }
        n->mToken = FcCalc_Token_Operator;
        n->data.op = c;
        n->l = left; n->r = right;
        left = n;
    }

    *res = left;
    return FcCalc_Token_Number;
}

static ptrdiff_t FcCalc_ParseTerm(_TCHAR** s, FcCalc_BinaryOperator_t** res) {
    return FcCalc_ParseExpression(s, res, 0);
}

static ptrdiff_t FcCalc_ParseFactor(_TCHAR** s, FcCalc_BinaryOperator_t** res) {
    *res = NULL;
    _TCHAR c;
    _skip_ws(s);
    if ((c = **s) == '+' || c == '-') {
        ++(*s);
        FcCalc_BinaryOperator_t* f = NULL;
        ptrdiff_t tok = FcCalc_ParseFactor(s, &f);
        if (tok != FcCalc_Token_Number) {
            FcCalc_FreeTree(f);
            return FcCalc_Token_Error;
        }
        if (c == '-') {
            FcCalc_BinaryOperator_t* n = (FcCalc_BinaryOperator_t*)malloc(sizeof *n);
            FcCalc_BinaryOperator_t* u = (FcCalc_BinaryOperator_t*)malloc(sizeof *u);
            if (!n || !u) {
                free(n); free(u); FcCalc_FreeTree(f);
                return FcCalc_Token_Error;
            }
            n->mToken = FcCalc_Token_Operator;
            n->data.op = '*';
            u->mToken = FcCalc_Token_Number;
            u->data.value = -1.0;
            u->l = u->r = NULL;
            n->l = u; n->r = f;
            *res = n;
        } else {
            *res = f;
        }
        return FcCalc_Token_Number;
    }

    if (**s == '(') {
        ++(*s);
        FcCalc_BinaryOperator_t* e = NULL;
        ptrdiff_t tok = FcCalc_ParseExpression(s, &e, 0);
        if (tok != FcCalc_Token_Number) {
            FcCalc_FreeTree(e);
            return FcCalc_Token_Error;
        }
        _skip_ws(s);
        if (**s != ')') { FcCalc_FreeTree(e); return FcCalc_Token_Error; }
        ++(*s);
        *res = e;
        return FcCalc_Token_Number;
    }

    _TCHAR* tmp = *s;
    double v = _tcstod(tmp, s);
    if (*s == tmp) return FcCalc_Token_Error;

    FcCalc_BinaryOperator_t* n = (FcCalc_BinaryOperator_t*)malloc(sizeof *n);
    if (!n) return FcCalc_Token_Error;
    n->mToken = FcCalc_Token_Number;
    n->data.value = v;
    n->l = n->r = NULL;
    *res = n;
    return FcCalc_Token_Number;
}

static double FcCalc_Eval(FcCalc_BinaryOperator_t* t) {
    if (!t) return 0.0;
    if (t->mToken == FcCalc_Token_Number) return t->data.value;
    double l = FcCalc_Eval(t->l), r = FcCalc_Eval(t->r);
    switch (t->data.op) {
    case '*': return l * r;
    case '/': return l / r;
    case '+': return l + r;
    case '-': return l - r;
    default: return 0.0;
    }
}
static FcError_t FcTest_Calc_Input_OBJ(FCUI_OBJECT type, void* pUI, void* d1, void* d2)
{
        FcError_t err;
        FcUI_t* ui;
        FcTest_Calc_t* calc;
        _TCHAR sym;
        FcUI_Button_t* btn;
        _TCHAR expr[256];
        _TCHAR rs[256];
        FcCalc_BinaryOperator_t* tree;
        size_t i;

        err = FCERROR_NOERROR;
        ui = (FcUI_t*)pUI;
        calc = (FcTest_Calc_t*)d2;
        sym = 0;
        btn = NULL;

        if (type == FCUI_OBJECT_BUTTON) {
            btn = (FcUI_Button_t*)d1;
            switch (btn->mID) {
                case FCTEST_CALC_MENU_EQUAL:        sym = '='; break;
                case FCTEST_CALC_MENU_COMMA:        sym = '.'; break;
                case FCTEST_CALC_MENU_ZERO:         sym = '0'; break;
                case FCTEST_CALC_MENU_PLUS:         sym = '+'; break;
                case FCTEST_CALC_MENU_MINUS:        sym = '-'; break;
                case FCTEST_CALC_MENU_MULTIPLY:     sym = '*'; break;
                case FCTEST_CALC_MENU_DIV:          sym = '/'; break;
                case FCTEST_CALC_MENU_ONE:          sym = '1'; break;
                case FCTEST_CALC_MENU_TWO:          sym = '2'; break;
                case FCTEST_CALC_MENU_THREE:        sym = '3'; break;
                case FCTEST_CALC_MENU_FOUR:         sym = '4'; break;
                case FCTEST_CALC_MENU_FIVE:         sym = '5'; break;
                case FCTEST_CALC_MENU_SIX:          sym = '6'; break;
                case FCTEST_CALC_MENU_SEVEN:        sym = '7'; break;
                case FCTEST_CALC_MENU_EIGHT:        sym = '8'; break;
                case FCTEST_CALC_MENU_NINE:         sym = '9'; break;
                case FCTEST_CALC_MENU_OPEN_PAREN:   sym = '('; break;
                case FCTEST_CALC_MENU_CLOSE_PAREN:  sym = ')'; break;
                default:                            sym = 0; break;
            }
        }

        if (!sym) {
            goto gError;
        }

        if (sym != '=' && calc->mOffsetScreen < 255) {
            calc->mScreenInput[calc->mOffsetScreen++] = sym;
            calc->mScreenInput[calc->mOffsetScreen] = 0;
        }

        FcUI_TextView_setText_GL0(ui, FCTEST_CALC_TEXTVIEW_INPUT, calc->mScreenInput);

        if (sym == '=') {
            for (i = 0; i < 255 && calc->mScreenInput[i]; i++) {
                expr[i] = calc->mScreenInput[i];
            }
            expr[i] = 0;

            calc->mScreenInput[0] = 0;
            calc->mOffsetScreen = 0;

            tree = FcCalc_Parse(expr);
            if (tree) {
                double r;
                r = FcCalc_Eval(tree);
                FcCalc_FreeTree(tree);
//@todo
                //sprintf(rs, "%.6g", r);
                FcUI_TextView_setText_GL0(ui, FCTEST_CALC_TEXTVIEW_OUTPUT, rs);
            } else {
                FcUI_TextView_setText_GL0(ui, FCTEST_CALC_TEXTVIEW_OUTPUT, _T("Error"));
            }
        } else {
            FcUI_TextView_setText_GL0(ui, FCTEST_CALC_TEXTVIEW_OUTPUT, calc->mScreenInput);
        }

        gError:
        return err;
}


static FcError_t FcTest_Calc(FcPlatform_t* p) {
    const _TCHAR* txt[][6] = {
        {_T(","), _T("0"), _T("("), _T(")"), _T("+"), _T("=")},
        {_T("1"), _T("2"), _T("3"), _T("-"), _T("*"), _T("/")},
        {_T("4"), _T("5"), _T("6"), _T(" "), _T(" "), _T(" ")},
        {_T("7"), _T("8"), _T("9"), _T(" "), _T(" "), _T(" ")}
    };
    size_t id[][6] = {
        {FCTEST_CALC_MENU_COMMA, FCTEST_CALC_MENU_ZERO, FCTEST_CALC_MENU_OPEN_PAREN,
         FCTEST_CALC_MENU_CLOSE_PAREN, FCTEST_CALC_MENU_PLUS, FCTEST_CALC_MENU_EQUAL},
        {FCTEST_CALC_MENU_ONE, FCTEST_CALC_MENU_TWO, FCTEST_CALC_MENU_THREE,
         FCTEST_CALC_MENU_MINUS, FCTEST_CALC_MENU_MULTIPLY, FCTEST_CALC_MENU_DIV},
        {FCTEST_CALC_MENU_FOUR, FCTEST_CALC_MENU_FIVE, FCTEST_CALC_MENU_SIX,
         FCTEST_CALC_MENU_NONE, FCTEST_CALC_MENU_NONE, FCTEST_CALC_MENU_NONE},
        {FCTEST_CALC_MENU_SEVEN, FCTEST_CALC_MENU_EIGHT, FCTEST_CALC_MENU_NINE,
         FCTEST_CALC_MENU_NONE, FCTEST_CALC_MENU_NONE, FCTEST_CALC_MENU_NONE}
    };

    size_t i, j;
    FcTest_Calc_t calc = {0};
    FcUI_Setting_t cfg;
    cfg.mWindowConfig.mX = 100; 
    cfg.mWindowConfig.mY = 100;
    cfg.mWindowConfig.mWidth = 1280; 
    cfg.mWindowConfig.mHeight = 720;
    cfg.mWindowConfig.mFullscreen = 0;
    cfg.mWindowConfig.mVSync = 1;
    cfg.mGraphicsConfig.mTypeConfig = FCUI_CONFIG_GRAPHICS_GL_0;
    cfg.mGraphicsConfig.pResizeWindow = NULL;
    cfg.mGraphicsConfig.mData = NULL;

    FcUI_Object_TextView_t tv[2];
    tv[0].mID = FCTEST_CALC_TEXTVIEW_OUTPUT,
        tv[0].mType = FCUI_OBJECT_TEXTVIEW, tv[0].mX = 150, tv[0].mY = 275,
        tv[0].mWidth = 300, tv[0].mHeight = 50, tv[0].mFontHeight = 50,
        tv[0].mDefaultColor = 0xffffffff, tv[0].mSelectColor = 0xff116699,
        tv[0].mTextColor = 0x00000000, tv[0].mCallback = FcTest_Calc_Input_OBJ, tv[0].mData = &calc,
        tv[1].mID = FCTEST_CALC_TEXTVIEW_INPUT,
        tv[1].mType = FCUI_OBJECT_TEXTVIEW, tv[1].mX = 150, tv[1].mY = 325,
        tv[1].mWidth = 300, tv[1].mHeight = 50, tv[1].mFontHeight = 50,
        tv[1].mDefaultColor = 0xffffffff, tv[1].mSelectColor = 0xff116699,
        tv[1].mTextColor = 0x00000000, tv[1].mCallback = FcTest_Calc_Input_OBJ, tv[1].mData = &calc;
    
    FcError_t err = FCERROR_NOERROR;
    FCLIBSSAFECALL(err, p, FCERROR_INVALID_ARGUMENT);
    FCLIBSSAFECALLF(err, FcUI_Object(&cfg.mObjects));

    FcUI_Font_Config_t mConfig;
    mConfig.mType = FCUI_FONT_ATLAS_SDF;
    mConfig.mData.mBasic.mPixelHeight = 72;
    memcpy(mConfig.mFontName, _T("Bahnschrift (TrueType)"), sizeof(_T("Bahnschrift (TrueType)")));
    FcUI_Object_add_font(&cfg.mObjects, &mConfig);
    for(j = 0; j < 4; ++j)
        for (i = 0; i < 6; ++i) {
            if (id[j][i] == FCTEST_CALC_MENU_NONE) continue;
            FcUI_Object_Button_t btn;
            btn.mID = id[j][i], btn.mType = FCUI_OBJECT_BUTTON,
                btn.mX = (ptrdiff_t)(50 + i * 75), btn.mY = (ptrdiff_t)(25 + j * 50),
                btn.mWidth = 75, btn.mHeight = 50,
                btn.mFontHeight = 50, btn.mDefaultColor = 0x55449911,
                btn.mSelectColor = 0x00116699,
                btn.mTextColor = 0xffffffff,
                btn.mCallback = FcTest_Calc_Input_OBJ, btn.mData = &calc;
            
            memcpy(btn.mText, txt[j][i], _tcslen(txt[j][i])*sizeof(_TCHAR));
            FCUISAFECALLF(err, FcUI_Object_add_button(&cfg.mObjects, &btn));
        }

    for (i = 0; i < 2; ++i) {
        _tcscpy(tv[i].mText, _T("                  "));
        FCUISAFECALLF(err, FcUI_Object_add_textView(&cfg.mObjects, &tv[i]));
    }

    //FcUI_Input_t input = { .mFunction = FcTest_Calc_Input, .mData0 = &calc };
    FCLIBSSAFECALLF(err, FcUI(&calc.mUI, p, &cfg));
    //FCLIBSSAFECALLF(err, FcUI_set_Input(&calc.mUI, NULL));
    FCLIBSSAFECALLF(err, FcUI_dispatch(&calc.mUI));

gError:
    FcUI_Object_free(&cfg.mObjects);
    return err;
}

#endif // _FCTEST_CALC_H_