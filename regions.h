#ifndef REGIONS_H
#define REGIONS_H

#include <types.h>
// ================== Tunuel Region Types ====================
typedef enum {
    REGION_TYPE_AUTONOMOUS,
    REGION_TYPE_THINKING,
    REGION_TYPE_MATH,
    REGION_TYPE_TERMINAL,
    REGION_TYPE_CACHE,
    REGION_TYPE_LANGUAGE,
    REGION_MEMORY,     
    REGION_NONE,
} RegionType;

// ====================== Region Types ======================
typedef enum {
    REGION_TYPE_AUTONOMOUS  = 0x01,
    REGION_TYPE_THINKING = 0x02,
    REGION_TYPE_MATH     = 0x03,
    REGION_TYPE_TERMINAL = 0x04,
    REGION_TYPE_CACHE    = 0x05,
    REGION_TYPE_LANGUAGE = 0x06,
} RegionFileType;

// ===================== BRegion Types ======================
typedef RegionFileType BrainRegionType;

#endif // REGIONS_H