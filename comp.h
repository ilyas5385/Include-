#ifndef COMP_H
#define COMP_H

#include <types/regions.h>

#define BBRN_MAGIC       "BBRN"
#define BBRN_VERSION     2
#define QUANTIZE_SCALE   10000.0
#define MAX_BLOCKS       16

// ====================== Block Types ======================
typedef enum {
    BLOCK_ADD    = 0x01,
    BLOCK_SUB    = 0x02,
    BLOCK_MUL    = 0x03,
    BLOCK_DIV    = 0x04,
    BLOCK_SIGN   = 0x05,
    BLOCK_COMPLEX = 0x06,
} BlockType;

// ====================== Block Index Entry ======================
// يبقى دائماً في RAM - صغير جداً
#pragma pack(push, 1)
typedef struct {
    uint8_t  block_type;        // نوع البلوك
    uint8_t  neuron_count;      // عدد الخلايا في البلوك
    uint32_t offset;            // موقعه في الملف
    uint32_t compressed_size;   // حجمه مضغوطاً
    uint32_t raw_size;          // حجمه قبل الضغط
    uint32_t checksum;          // للتحقق
} BlockIndexEntry;
#pragma pack(pop)

// ====================== File Header ======================
#pragma pack(push, 1)
typedef struct {
    char     magic[4];          // "BBRN"
    uint8_t  version;           // 2
    uint8_t  region_type;       // نوع الـ Region
    uint8_t  block_count;       // عدد البلوكات
    uint8_t  reserved;
    uint32_t index_checksum;    // checksum للـ index
} RegionFileHeader;
#pragma pack(pop)

// ====================== Compact Neuron ======================
#pragma pack(push, 1)
typedef struct {
    uint8_t  id;
    int16_t  w1;
    int16_t  w2;
    int16_t  bias;
    uint8_t  reserved;
} CompactNeuron;
#pragma pack(pop)

// ====================== Compression Stats ======================
typedef struct {
    size_t original_size;
    size_t compressed_size;
    float  ratio;
    double max_error;
} CompressionStats;

#endif // COMP_H
