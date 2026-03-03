#ifndef THINKING_NEURON_H
#define THINKING_NEURON_H

#include "types.h"
#include "tunnel.h"

#define MAX_TUNNELS      8
#define MAX_WORK_MEMORY  4
#define MAX_LAYERS       6
#define MAX_NEURONS_PER_LAYER 8

// ====================== Thinking Neuron States ======================
typedef enum {
    STATE_REST,       // راحة - جهد أقل من العتبة
    STATE_FIRING,     // يُطلق إشارة الآن
    STATE_REFRACTORY, // فترة تعافٍ - لا يُطلق
} NeuronState;

// ====================== Layer Types ======================
typedef enum {
    LAYER_PERCEPTION,  // Layer#1: ماذا وصلني؟
    LAYER_CONFLICT,    // Layer#2: هل أفهمه؟ تعارض؟
    LAYER_PROPOSER,    // Layer#3: ماذا أفعل؟
    LAYER_PREDICTOR,   // Layer#4: ما النتيجة المتوقعة؟
    LAYER_ACTOR,       // Layer#5: أرسل الأمر للـ Region
    LAYER_CRITIC,      // Layer#6: هل النتيجة صحيحة؟
} LayerType;

// ====================== Thinking Neuron ======================
typedef struct {
    int         id;
    double      weights[MAX_TUNNELS];  // أوزان المدخلات
    double      bias;

    // Action Potential
    double      V;                     // الجهد الحالي
    double      V_rest;                // جهد الراحة (-70 مثل الدماغ)
    double      threshold;             // عتبة الإطلاق
    double      threshold_base;        // العتبة الأساسية
    double      refractory_strength;   // قوة رفع العتبة بعد الإطلاق
    double      refractory_decay;      // سرعة عودة العتبة للأصل

    // الحالة
    NeuronState state;
    double      output;                // إشارة الإخراج (0 أو 1)
    double      learning_rate;
    double      last_error;

    // ذاكرة عمل قصيرة
    double      work_memory[MAX_WORK_MEMORY];
    int         memory_count;

    // الأنفاق
    Tunnel      tunnels[MAX_TUNNELS];
    int         tunnel_count;
} ThinkingNeuron;

// ====================== Thinking Layer ======================
typedef struct {
    LayerType      type;
    ThinkingNeuron neurons[MAX_NEURONS_PER_LAYER];
    int            count;
    double         layer_output[MAX_NEURONS_PER_LAYER];
} ThinkingLayer;

// ====================== Thinking Brain (كل الطبقات) ======================
typedef struct {
    ThinkingLayer layers[MAX_LAYERS];
    int           layer_count;
} ThinkingBrain;

#endif // THINKING_NEURON_H
