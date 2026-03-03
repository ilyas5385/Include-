#ifndef TUNNEL_H
#define TUNNEL_H

#include "regions.h"

// ====================== Command Types (لغة التواصل) ======================
typedef enum {
    CMD_LOAD,       // حمّل Region في RAM
    CMD_FREE,       // حرر Region من RAM
    CMD_COMPUTE,    // نفّذ حساباً
    CMD_STORE,      // خزّن نتيجة في Cache
    CMD_FETCH,      // اجلب نتيجة من Cache
    CMD_TRANSFER,   // مرر بيانات لخلية تفكير أخرى
    CMD_SIGNAL,     // إشارة تنشيط بين خلايا التفكير
} CommandType;

// ====================== Tunnel (النفق/العصب) ======================
typedef struct {
    int         from_id;        // id خلية التفكير المُرسِلة
    int         to_id;          // id خلية التفكير المُستقبِلة
    double      signal;         // قوة الإشارة (مثل Neuron)
    CommandType command;        // نوع الأمر
    RegionType  target_region;  // الـ Region المستهدفة
    double      data[8];        // البيانات المرسلة
    int         data_count;     // عدد البيانات الفعلية
    double      result;         // النتيجة العائدة
    int         is_active;      // هل النفق نشط الآن
} Tunnel;

#endif // TUNNEL_H
