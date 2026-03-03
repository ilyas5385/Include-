#ifndef TYPES_H
#define TYPES_H

#include <includes.h>

// ====================== Basic Neuron Structure ======================
typedef struct {
    int    id;
    double weights[2];
    double bias;
    double output;
    double learning_rate;
    double last_error;
} Neuron;

// ====================== Operation Types ======================
typedef enum {
    STEP_ADD,
    STEP_SUB,
    STEP_MUL,
    STEP_DIV
} OperationType;

// ====================== Brain File Header ======================
typedef struct {
    char     magic[4];              // "BRNN"
    uint32_t version;
    uint32_t basic_neuron_count;
    uint32_t complex_neuron_count;
    uint32_t checksum;
    uint32_t endian_marker;         // 0x12345678
} BrainFileHeader;

#endif // TYPES_H
