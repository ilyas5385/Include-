#ifndef MATH_REGION_H
#define MATH_REGION_H

#include "types.h"

// ====================== Computation Step ======================
typedef struct {
    OperationType type;
    int basic_neuron_id;
    int input_reg[2];
    int output_reg;
} ComputationStep;

// ====================== Complex Neuron Structure ======================
typedef struct {
    int             id;
    char            name[100];
    char            formula[100];
    ComputationStep steps[10];
    int             num_steps;
    double          registers[10];
    double          last_output;
} ComplexNeuron;

// ====================== Math Region Structure ======================
typedef struct {
    Neuron        basic_neurons[14];
    ComplexNeuron complex_neurons[5];
    int           basic_count;
    int           complex_count;
} MathRegion;

#endif // MATH_REGION_H
