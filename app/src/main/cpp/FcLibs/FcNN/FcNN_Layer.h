#ifndef _FCNN_LAYER_H_
#define _FCNN_LAYER_H_

//#include "FcNN_Config.h"

typedef enum _NN_ACTIVATION_FUNCTION {
	NN_LOGISTIC = 1,
	NN_RELU,
	NN_RELIE,
	NN_LINEAR,
	NN_RAMP,
	NN_TANH,
	NN_PLSE,
	NN_LEAKY,
	NN_ELU,
	NN_LOGGY,
	NN_STAIR,
	NN_HARDTAN,
	NN_LHTAN,
	NN_SELU
}NN_ACTIVATION_FUNCTION;

typedef enum _NN_LAYER_TYPE {
	NN_NONE,
	NN_INPUT = 1,
	NN_CONNECTED,
	NN_CONV
} NN_LAYER_TYPE;

typedef size_t FcNN_Layer_Type_t;
typedef size_t FcNN_Layer_Activation_t;

typedef union _FcNN_Layer_u FcNN_Layer_u;

typedef struct _FcNN_Layer_t {
	FcNN_Layer_u* mNextLayer;
	NN_LAYER_TYPE mTypeLayer;

	void (*mForward)(FcNN_Layer_u* mCurr, FcNN_Layer_u* pPrev);
	void (*mBackward)(FcNN_Layer_u* mCurr, FcNN_Layer_u* pPrev, float learningRate);
	void (*mUpdate)(FcNN_Layer_u* mCurr);

	float (*mActivation)(float);
	float (*mGradient)(float);
	float* mOutput;
	float* mError;
	size_t mInputLength;
	size_t mOutputLength;
} FcNN_Layer_t;

FCNNDEF float FcNN_activation_linear(float x) { return x; }
FCNNDEF float FcNN_activation_logistic(float x) { return 1.0f / (1.0f + expf(-x)); }
FCNNDEF float FcNN_activation_relu(float x) { return x * (x > 0.0f ? 1.0f : 0.0f); }
FCNNDEF float FcNN_activation_loggy(float x) { return 2.0f / (1.0f + expf(-x)) - 1.0f; }
FCNNDEF float FcNN_activation_elu(float x) { return (x >= 0) * x + (x < 0) * (exp(x) - 1); }
FCNNDEF float FcNN_activation_selu(float x) { return (x >= 0) * 1.0507 * x + (x < 0) * 1.0507 * 1.6732 * (exp(x) - 1); }
FCNNDEF float FcNN_activation_relie(float x) { return (x > 0) ? x : .01 * x; }
FCNNDEF float FcNN_activation_ramp(float x) { return x * (x > 0) + .1 * x; }
FCNNDEF float FcNN_activation_leaky(float x) { return (x > 0) ? x : .1 * x; }
FCNNDEF float FcNN_activation_tanh(float x) { return (exp(2 * x) - 1) / (exp(2 * x) + 1); }
FCNNDEF float FcNN_activation_plse(float x) { if (x < -4) return 0.01f * (x + 4); if (x > 4)  return 0.01f * (x - 4) + 1; return 0.125f * x + 0.5f; }
FCNNDEF float FcNN_activation_stair(float x) { ptrdiff_t n = floorf(x); if (n % 2 == 0) return floor(x / 2.); else return (x - n) + floor(x / 2.); }
FCNNDEF float FcNN_activation_hardtan(float x) { if (x < -1) return -1; if (x > 1) return 1; return x; }
FCNNDEF float FcNN_activation_lhtan(float x) { if (x < 0) return .001 * x; if (x > 1) return .001 * (x - 1) + 1; return x; }

FCNNDEF float FcNN_gradient_lhtan(float x) { if (x > 0 && x < 1) return 1; return .001; }
FCNNDEF float FcNN_gradient_hardtan(float x) { if (x > -1 && x < 1) return 1; return 0; }
FCNNDEF float FcNN_gradient_linear(float x) { return 1; }
FCNNDEF float FcNN_gradient_logistic(float x) { 
	return (1 - x) * x; 
}
FCNNDEF float FcNN_gradient_loggy(float x) { float y = (x + 1.) / 2.; return 2 * (1 - y) * y; }
FCNNDEF float FcNN_gradient_stair(float x) { if (floor(x) == x) return 0; return 1; }
FCNNDEF float FcNN_gradient_relu(float x) { return (x > 0.0f); }
FCNNDEF float FcNN_gradient_elu(float x) { return (x >= 0.0f) + (x < 0.0f) * (x + 1); }
FCNNDEF float FcNN_gradient_selu(float x) { return (x >= 0.0f) * 1.0507 + (x < 0) * (x + 1.0507 * 1.6732); }
FCNNDEF float FcNN_gradient_relie(float x) { return (x > 0) ? 1 : .01; }
FCNNDEF float FcNN_gradient_ramp(float x) { return (x > 0.0f) + .1; }
FCNNDEF float FcNN_gradient_leaky(float x) { return (x > 0) ? 1.0f : 0.1f; }
FCNNDEF float FcNN_gradient_tanh(float x) { return 1 - x * x; }
FCNNDEF float FcNN_gradient_plse(float x) { return (x < 0 || x > 1) ? 0.01f : 0.125f; }

FCNNDEF float (*FcNN_getActivation(FcNN_Layer_Activation_t activation))(float);
FCNNDEF float (*FcNN_getGradient(FcNN_Layer_Activation_t activation))(float);

#include "FcNN_Layer_Input.h"
#include "FcNN_Layer_Connected.h"
#include "FcNN_Layer_Conv.h"

typedef union _FcNN_Layer_u {
	FcNN_Layer_t                mLayer;
	FcNN_Input_t                mInput;
	FcNN_Layer_Connected_t      mConnected;
	FcNN_Layer_Conv_t      		mConv;
}FcNN_Layer_u;


FCNNDEF float (*FcNN_getActivation(FcNN_Layer_Activation_t activation))(float) {
	switch (activation) {
	case NN_LOGISTIC:
		return FcNN_activation_logistic;
	case NN_RELU:
		return FcNN_activation_relu;
	case NN_RELIE:
		return FcNN_activation_relie;
	case NN_LINEAR:
		return FcNN_activation_linear;
	case NN_RAMP:
		return FcNN_activation_ramp;
	case NN_TANH:
		return FcNN_activation_tanh;
	case NN_PLSE:
		return FcNN_activation_plse;
	case NN_LEAKY:
		return FcNN_activation_leaky;
	case NN_ELU:
		return FcNN_activation_elu;
	case NN_LOGGY:
		return FcNN_activation_loggy;
	case NN_STAIR:
		return FcNN_activation_stair;
	case NN_HARDTAN:
		return FcNN_activation_hardtan;
	case NN_LHTAN:
		return FcNN_activation_lhtan;
	case NN_SELU:
		return FcNN_activation_selu;
	}
	return NULL;
}

FCNNDEF float (*FcNN_getGradient(FcNN_Layer_Activation_t activation))(float) {
	switch (activation) {
	case NN_LOGISTIC:
		return FcNN_gradient_logistic;
	case NN_RELU:
		return FcNN_gradient_relu;
	case NN_RELIE:
		return FcNN_gradient_relie;
	case NN_LINEAR:
		return FcNN_gradient_linear;
	case NN_RAMP:
		return FcNN_gradient_ramp;
	case NN_TANH:
		return FcNN_gradient_tanh;
	case NN_PLSE:
		return FcNN_gradient_plse;
	case NN_LEAKY:
		return FcNN_gradient_leaky;
	case NN_ELU:
		return FcNN_gradient_elu;
	case NN_LOGGY:
		return FcNN_gradient_loggy;
	case NN_STAIR:
		return FcNN_gradient_stair;
	case NN_HARDTAN:
		return FcNN_gradient_hardtan;
	case NN_LHTAN:
		return FcNN_gradient_lhtan;
	case NN_SELU:
		return FcNN_gradient_selu;
	}
	return NULL;
}

#endif //_FCNN_LAYER_H_