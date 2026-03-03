#ifndef BRAIN_INDEX_H
#define BRAIN_INDEX_H

#include <regions.h>

#define BRAIN_MAGIC      "BRNX"
#define BRAIN_VERSION    1
#define MAX_REGIONS      16
#define MAX_PATH_LEN     64

// ====================== Region Entry ===========================
#pragma pack(push,1)
typedef struct {
    uint8_t  region_type;           // نوع الـ Region
    uint8_t  block_count;           // عدد البلوكات فيه
    uint8_t  is_loaded;             // هل محمّل الآن في RAM
    uint8_t  priority;              // أولوية التحميل (0=دائم, 1=عند الحاجة)
    uint32_t file_size;             // حجم الملف
    char     path[MAX_PATH_LEN];    // مسار الملف
} BrainRegionEntry;
#pragma pack(pop)

// ====================== Brain File Header ======================
#pragma pack(push,1)
typedef struct {
    char     magic[4];              // "BRNX"
    uint8_t  version;
    uint8_t  region_count;          // عدد الـ Regions
    uint16_t reserved;
    uint32_t checksum;              // checksum للفهرس كله
} BrainFileHeader;
#pragma pack(pop)

// ====================== Brain Index (في RAM دائماً) ======================
typedef struct {
    BrainFileHeader  hdr;
    BrainRegionEntry regions[MAX_REGIONS];
    size_t           index_size;    // حجمه في RAM
} BrainIndex;

#endif // BRAIN_INDEX_H
