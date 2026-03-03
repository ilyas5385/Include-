#ifndef CACHE_H
#define CACHE_H

#include "types.h"
#include "tunnel.h"

#define CACHE_MAX_SLOTS 16

// ====================== Cache Slot ======================
typedef struct {
    int        id;              // معرف الـ slot
    double     value;           // النتيجة المخزنة
    RegionType source_region;   // من أي Region جاءت النتيجة
    int        is_valid;        // هل الـ slot يحمل قيمة صالحة
    int        locked;          // هل محجوز لخلية تفكير معينة
    int        owner_id;        // id خلية التفكير المالكة
} CacheSlot;

// ====================== Cache Memory ======================
typedef struct {
    CacheSlot slots[CACHE_MAX_SLOTS];
    int       used_slots;
    int       total_slots;
} CacheMemory;

#endif // CACHE_H
