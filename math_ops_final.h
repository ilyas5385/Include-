#ifndef MATH_OPS_FINAL_H
#define MATH_OPS_FINAL_H

#include <../types/includes.h>

// ====================== Function Signatures ======================
typedef float (*UnaryOp)(float);
typedef float (*BinaryOp)(float, float);
typedef float (*TernaryOp)(float, float, float);

// ====================== C Functions (69 Operations) ======================

// Basic (10)
static inline float op_add(float a, float b) { return a + b; }
static inline float op_sub(float a, float b) { return a - b; }
static inline float op_mul(float a, float b) { return a * b; }
static inline float op_div(float a, float b) { return b!=0 ? a/b : 0; }
static inline float op_mod(float a, float b) { return fmodf(a, b); }
static inline float op_abs(float x) { return fabsf(x); }
static inline float op_sign(float x) { return (x>0) - (x<0); }
static inline float op_negate(float x) { return -x; }
static inline float op_min(float a, float b) { return fminf(a, b); }
static inline float op_max(float a, float b) { return fmaxf(a, b); }

// Power/Root (8)
static inline float op_pow(float a, float b) { return powf(a, b); }
static inline float op_square(float x) { return x * x; }
static inline float op_cube(float x) { return x * x * x; }
static inline float op_sqrt(float x) { return x>=0 ? sqrtf(x) : 0; }
static inline float op_cbrt(float x) { return cbrtf(x); }
static inline float op_nthroot(float a, float b) { return powf(fabsf(a), 1.0f/b); }
static inline float op_inverse(float x) { return x!=0 ? 1.0f/x : 0; }
static inline float op_clamp(float x, float mn, float mx) { return fminf(fmaxf(x,mn),mx); }

// Rounding (7)
static inline float op_floor(float x) { return floorf(x); }
static inline float op_ceil(float x) { return ceilf(x); }
static inline float op_round(float x) { return roundf(x); }
static inline float op_trunc(float x) { return truncf(x); }
static inline float op_fract(float x) { return x - floorf(x); }
static inline float op_remainder(float a, float b) { return remainderf(a, b); }
static inline float op_hypot(float a, float b) { return hypotf(a, b); }

// Trig (9)
static inline float op_sin(float x) { return sinf(x); }
static inline float op_cos(float x) { return cosf(x); }
static inline float op_tan(float x) { return tanf(x); }
static inline float op_asin(float x) { return asinf(x); }
static inline float op_acos(float x) { return acosf(x); }
static inline float op_atan(float x) { return atanf(x); }
static inline float op_cot(float x) { return 1.0f/tanf(x); }
static inline float op_sec(float x) { return 1.0f/cosf(x); }
static inline float op_csc(float x) { return 1.0f/sinf(x); }

// Hyperbolic (6)
static inline float op_sinh(float x) { return sinhf(x); }
static inline float op_cosh(float x) { return coshf(x); }
static inline float op_tanh(float x) { return tanhf(x); }
static inline float op_asinh(float x) { return asinhf(x); }
static inline float op_acosh(float x) { return acoshf(x); }
static inline float op_atanh(float x) { return atanhf(x); }

// Log/Exp (7)
static inline float op_log(float x) { return x>0 ? logf(x) : 0; }
static inline float op_log10(float x) { return x>0 ? log10f(x) : 0; }
static inline float op_log2(float x) { return x>0 ? log2f(x) : 0; }
static inline float op_ln(float x) { return x>0 ? logf(x) : 0; }
static inline float op_exp(float x) { return expf(x); }
static inline float op_exp2(float x) { return exp2f(x); }
static inline float op_logn(float a, float b) { return (a>0&&b>0) ? logf(a)/logf(b) : 0; }

// Special (8)
static inline float op_factorial(float x) {
    int n = (int)x;
    if(n<0 || n>12) return 0;
    float r=1; for(int i=2;i<=n;i++) r*=i;
    return r;
}
static inline float op_gcd(float a, float b) {
    int ia=(int)fabsf(a), ib=(int)fabsf(b);
    if(ia==0||ib==0) return 0;
    while(ib){int t=ib;ib=ia%ib;ia=t;}
    return ia;
}
static inline float op_lcm(float a, float b) {
    float g=op_gcd(a,b);
    return g!=0 ? fabsf(a*b)/g : 0;
}
static inline float op_erf(float x) { return erff(x); }
static inline float op_erfc(float x) { return erfcf(x); }
static inline float op_gamma(float x) { return tgammaf(x); }
static inline float op_lgamma(float x) { return lgammaf(x); }
static inline float op_sigmoid(float x) { return 1.0f/(1.0f+expf(-x)); }

// Activation (5)
static inline float op_relu(float x) { return x>0 ? x : 0; }
static inline float op_leakyrelu(float x, float a) { return x>0 ? x : a*x; }
static inline float op_elu(float x, float a) { return x>0 ? x : a*(expf(x)-1); }
static inline float op_gelu(float x) { 
    return 0.5f*x*(1.0f+tanhf(0.797885f*(x+0.044715f*x*x*x))); 
}
static inline float op_softplus(float x) { return logf(1.0f+expf(x)); }

// Logic (4)
static inline float op_equal(float a, float b) { return fabsf(a-b)<0.0001f ? 1.0f : 0.0f; }
static inline float op_notequal(float a, float b) { return fabsf(a-b)>=0.0001f ? 1.0f : 0.0f; }
static inline float op_greater(float a, float b) { return a>b ? 1.0f : 0.0f; }
static inline float op_less(float a, float b) { return a<b ? 1.0f : 0.0f; }

// Interpolation (2)
static inline float op_lerp(float a, float b, float t) { return a + (b-a)*t; }
static inline float op_smoothstep(float e0, float e1, float x) {
    float t = fminf(fmaxf((x-e0)/(e1-e0), 0.0f), 1.0f);
    return t*t*(3.0f-2.0f*t);
}

// ====================== Operation Index ======================
typedef enum {
    // Basic (0-9)
    OP_ADD=0, OP_SUB, OP_MUL, OP_DIV, OP_MOD,
    OP_ABS, OP_SIGN, OP_NEGATE, OP_MIN, OP_MAX,
    // Power/Root (10-17)
    OP_POW, OP_SQUARE, OP_CUBE, OP_SQRT, OP_CBRT,
    OP_NTHROOT, OP_INVERSE, OP_CLAMP,
    // Rounding (18-24)
    OP_FLOOR, OP_CEIL, OP_ROUND, OP_TRUNC, OP_FRACT,
    OP_REMAINDER, OP_HYPOT,
    // Trig (25-33)
    OP_SIN, OP_COS, OP_TAN, OP_ASIN, OP_ACOS, OP_ATAN,
    OP_COT, OP_SEC, OP_CSC,
    // Hyperbolic (34-39)
    OP_SINH, OP_COSH, OP_TANH, OP_ASINH, OP_ACOSH, OP_ATANH,
    // Log/Exp (40-46)
    OP_LOG, OP_LOG10, OP_LOG2, OP_LN, OP_EXP, OP_EXP2, OP_LOGN,
    // Special (47-54)
    OP_FACTORIAL, OP_GCD, OP_LCM, OP_ERF, OP_ERFC,
    OP_GAMMA, OP_LGAMMA, OP_SIGMOID,
    // Activation (55-59)
    OP_RELU, OP_LEAKYRELU, OP_ELU, OP_GELU, OP_SOFTPLUS,
    // Logic (60-63)
    OP_EQUAL, OP_NOTEQUAL, OP_GREATER, OP_LESS,
    // Interpolation (64-65)
    OP_LERP, OP_SMOOTHSTEP,
    
    OP_COUNT = 66
} MathOpID;

typedef struct {
    MathOpID    id;
    const char* name;
    void*       func_ptr;
    uint8_t     num_args;  // 1, 2, or 3
    uint8_t     category;
} MathOpEntry;

#define CAT_BASIC   0
#define CAT_POWER   1
#define CAT_ROUND   2
#define CAT_TRIG    3
#define CAT_HYPER   4
#define CAT_LOG     5
#define CAT_SPECIAL 6
#define CAT_ACTIV   7
#define CAT_LOGIC   8
#define CAT_INTERP  9

// Index في RAM
static MathOpEntry MATH_OPS[] = {
    // Basic
    {OP_ADD,      "add",       (void*)op_add,       2, CAT_BASIC},
    {OP_SUB,      "sub",       (void*)op_sub,       2, CAT_BASIC},
    {OP_MUL,      "mul",       (void*)op_mul,       2, CAT_BASIC},
    {OP_DIV,      "div",       (void*)op_div,       2, CAT_BASIC},
    {OP_MOD,      "mod",       (void*)op_mod,       2, CAT_BASIC},
    {OP_ABS,      "abs",       (void*)op_abs,       1, CAT_BASIC},
    {OP_SIGN,     "sign",      (void*)op_sign,      1, CAT_BASIC},
    {OP_NEGATE,   "negate",    (void*)op_negate,    1, CAT_BASIC},
    {OP_MIN,      "min",       (void*)op_min,       2, CAT_BASIC},
    {OP_MAX,      "max",       (void*)op_max,       2, CAT_BASIC},
    
    // Power/Root
    {OP_POW,      "pow",       (void*)op_pow,       2, CAT_POWER},
    {OP_SQUARE,   "square",    (void*)op_square,    1, CAT_POWER},
    {OP_CUBE,     "cube",      (void*)op_cube,      1, CAT_POWER},
    {OP_SQRT,     "sqrt",      (void*)op_sqrt,      1, CAT_POWER},
    {OP_CBRT,     "cbrt",      (void*)op_cbrt,      1, CAT_POWER},
    {OP_NTHROOT,  "nthroot",   (void*)op_nthroot,   2, CAT_POWER},
    {OP_INVERSE,  "inverse",   (void*)op_inverse,   1, CAT_POWER},
    {OP_CLAMP,    "clamp",     (void*)op_clamp,     3, CAT_POWER},
    
    // Rounding
    {OP_FLOOR,    "floor",     (void*)op_floor,     1, CAT_ROUND},
    {OP_CEIL,     "ceil",      (void*)op_ceil,      1, CAT_ROUND},
    {OP_ROUND,    "round",     (void*)op_round,     1, CAT_ROUND},
    {OP_TRUNC,    "trunc",     (void*)op_trunc,     1, CAT_ROUND},
    {OP_FRACT,    "fract",     (void*)op_fract,     1, CAT_ROUND},
    {OP_REMAINDER,"remainder", (void*)op_remainder, 2, CAT_ROUND},
    {OP_HYPOT,    "hypot",     (void*)op_hypot,     2, CAT_ROUND},
    
    // Trig
    {OP_SIN,      "sin",       (void*)op_sin,       1, CAT_TRIG},
    {OP_COS,      "cos",       (void*)op_cos,       1, CAT_TRIG},
    {OP_TAN,      "tan",       (void*)op_tan,       1, CAT_TRIG},
    {OP_ASIN,     "asin",      (void*)op_asin,      1, CAT_TRIG},
    {OP_ACOS,     "acos",      (void*)op_acos,      1, CAT_TRIG},
    {OP_ATAN,     "atan",      (void*)op_atan,      1, CAT_TRIG},
    {OP_COT,      "cot",       (void*)op_cot,       1, CAT_TRIG},
    {OP_SEC,      "sec",       (void*)op_sec,       1, CAT_TRIG},
    {OP_CSC,      "csc",       (void*)op_csc,       1, CAT_TRIG},
    
    // Hyperbolic
    {OP_SINH,     "sinh",      (void*)op_sinh,      1, CAT_HYPER},
    {OP_COSH,     "cosh",      (void*)op_cosh,      1, CAT_HYPER},
    {OP_TANH,     "tanh",      (void*)op_tanh,      1, CAT_HYPER},
    {OP_ASINH,    "asinh",     (void*)op_asinh,     1, CAT_HYPER},
    {OP_ACOSH,    "acosh",     (void*)op_acosh,     1, CAT_HYPER},
    {OP_ATANH,    "atanh",     (void*)op_atanh,     1, CAT_HYPER},
    
    // Log/Exp
    {OP_LOG,      "log",       (void*)op_log,       1, CAT_LOG},
    {OP_LOG10,    "log10",     (void*)op_log10,     1, CAT_LOG},
    {OP_LOG2,     "log2",      (void*)op_log2,      1, CAT_LOG},
    {OP_LN,       "ln",        (void*)op_ln,        1, CAT_LOG},
    {OP_EXP,      "exp",       (void*)op_exp,       1, CAT_LOG},
    {OP_EXP2,     "exp2",      (void*)op_exp2,      1, CAT_LOG},
    {OP_LOGN,     "logn",      (void*)op_logn,      2, CAT_LOG},
    
    // Special
    {OP_FACTORIAL,"factorial", (void*)op_factorial, 1, CAT_SPECIAL},
    {OP_GCD,      "gcd",       (void*)op_gcd,       2, CAT_SPECIAL},
    {OP_LCM,      "lcm",       (void*)op_lcm,       2, CAT_SPECIAL},
    {OP_ERF,      "erf",       (void*)op_erf,       1, CAT_SPECIAL},
    {OP_ERFC,     "erfc",      (void*)op_erfc,      1, CAT_SPECIAL},
    {OP_GAMMA,    "gamma",     (void*)op_gamma,     1, CAT_SPECIAL},
    {OP_LGAMMA,   "lgamma",    (void*)op_lgamma,    1, CAT_SPECIAL},
    {OP_SIGMOID,  "sigmoid",   (void*)op_sigmoid,   1, CAT_SPECIAL},
    
    // Activation
    {OP_RELU,     "relu",      (void*)op_relu,      1, CAT_ACTIV},
    {OP_LEAKYRELU,"leakyrelu", (void*)op_leakyrelu, 2, CAT_ACTIV},
    {OP_ELU,      "elu",       (void*)op_elu,       2, CAT_ACTIV},
    {OP_GELU,     "gelu",      (void*)op_gelu,      1, CAT_ACTIV},
    {OP_SOFTPLUS, "softplus",  (void*)op_softplus,  1, CAT_ACTIV},
    
    // Logic
    {OP_EQUAL,    "equal",     (void*)op_equal,     2, CAT_LOGIC},
    {OP_NOTEQUAL, "notequal",  (void*)op_notequal,  2, CAT_LOGIC},
    {OP_GREATER,  "greater",   (void*)op_greater,   2, CAT_LOGIC},
    {OP_LESS,     "less",      (void*)op_less,      2, CAT_LOGIC},
    
    // Interpolation
    {OP_LERP,     "lerp",      (void*)op_lerp,      3, CAT_INTERP},
    {OP_SMOOTHSTEP,"smoothstep",(void*)op_smoothstep,3,CAT_INTERP},
};

#define NUM_MATH_OPS (sizeof(MATH_OPS)/sizeof(MATH_OPS[0]))

#endif // MATH_OPS_FINAL_H
