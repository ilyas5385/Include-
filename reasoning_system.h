#ifndef REASONING_SYSTEM_H
#define REASONING_SYSTEM_H

#include <includes.h>

// ====================== Reasoning System ======================

// 1. Working Memory - الذاكرة العاملة (مؤقتة)
typedef struct {
    float   data[10];
    char    labels[10][32];
    int     count;
    time_t  timestamp;
} WorkingMemory;

// 2. Long-term Memory - الذاكرة طويلة المدى
typedef struct {
    float   pattern[5];     // النمط
    float   result;         // النتيجة
    int     success_count;  // عدد مرات النجاح
    int     fail_count;     // عدد مرات الفشل
    float   confidence;     // الثقة (0-1)
} Experience;

typedef struct {
    Experience memories[100];
    int count;
} LongTermMemory;

// 3. Reasoning Engine - محرك الاستنتاج
typedef struct {
    float   premise[5];     // الفرضية
    float   conclusion;     // الاستنتاج
    float   confidence;     // مدى التأكد
} Rule;

typedef struct {
    Rule    rules[50];
    int     count;
} RuleBase;

// 4. Planning - التخطيط
typedef struct {
    char    action[64];
    float   expected_result;
    float   priority;
    int     dependencies[5];
    int     dep_count;
} PlanStep;

typedef struct {
    PlanStep steps[20];
    int      count;
    float    total_confidence;
} Plan;

// 5. Context - السياق
typedef struct {
    char    situation[128];
    float   urgency;        // 0-1
    float   importance;     // 0-1
    int     related_memories[10];
    int     related_count;
} Context;

// ====================== Complete Thinking System ======================
typedef struct {
    WorkingMemory  working_mem;
    LongTermMemory longterm_mem;
    RuleBase       rules;
    Plan           current_plan;
    Context        context;
    
    // Statistics
    int total_decisions;
    int successful_decisions;
    int failed_decisions;
    float learning_rate;
} ThinkingSystem;

// ====================== Functions ======================

static inline void init_thinking_system(ThinkingSystem* sys) {
    memset(sys, 0, sizeof(ThinkingSystem));
    sys->learning_rate = 0.1f;
}

// Working Memory
static inline void add_to_working_memory(ThinkingSystem* sys, 
                                        const char* label, float value) {
    if(sys->working_mem.count >= 10) {
        // Forget oldest
        for(int i=0; i<9; i++) {
            sys->working_mem.data[i] = sys->working_mem.data[i+1];
            strcpy(sys->working_mem.labels[i], sys->working_mem.labels[i+1]);
        }
        sys->working_mem.count = 9;
    }
    
    int idx = sys->working_mem.count;
    sys->working_mem.data[idx] = value;
    strncpy(sys->working_mem.labels[idx], label, 32);
    sys->working_mem.count++;
    sys->working_mem.timestamp = time(NULL);
}

static inline float recall_from_working_memory(ThinkingSystem* sys, 
                                               const char* label) {
    for(int i=0; i<sys->working_mem.count; i++) {
        if(strcmp(sys->working_mem.labels[i], label) == 0) {
            return sys->working_mem.data[i];
        }
    }
    return 0.0f;
}

// Long-term Memory - Learning
static inline void store_experience(ThinkingSystem* sys, 
                                    float* pattern, float result, 
                                    int success) {
    // Check if similar experience exists
    int found = -1;
    for(int i=0; i<sys->longterm_mem.count; i++) {
        float diff = 0;
        for(int j=0; j<5; j++) {
            diff += fabsf(sys->longterm_mem.memories[i].pattern[j] - pattern[j]);
        }
        if(diff < 0.5f) {  // Similar pattern
            found = i;
            break;
        }
    }
    
    if(found >= 0) {
        // Update existing
        if(success) {
            sys->longterm_mem.memories[found].success_count++;
        } else {
            sys->longterm_mem.memories[found].fail_count++;
        }
        
        int total = sys->longterm_mem.memories[found].success_count +
                   sys->longterm_mem.memories[found].fail_count;
        sys->longterm_mem.memories[found].confidence = 
            (float)sys->longterm_mem.memories[found].success_count / total;
    } else {
        // Store new
        if(sys->longterm_mem.count >= 100) return;  // Memory full
        
        int idx = sys->longterm_mem.count;
        memcpy(sys->longterm_mem.memories[idx].pattern, pattern, sizeof(float)*5);
        sys->longterm_mem.memories[idx].result = result;
        sys->longterm_mem.memories[idx].success_count = success ? 1 : 0;
        sys->longterm_mem.memories[idx].fail_count = success ? 0 : 1;
        sys->longterm_mem.memories[idx].confidence = success ? 1.0f : 0.0f;
        sys->longterm_mem.count++;
    }
}

static inline float recall_from_longterm(ThinkingSystem* sys, float* pattern) {
    float best_match = -1;
    float best_confidence = 0;
    
    for(int i=0; i<sys->longterm_mem.count; i++) {
        float similarity = 0;
        for(int j=0; j<5; j++) {
            similarity += 1.0f - fabsf(sys->longterm_mem.memories[i].pattern[j] - pattern[j]);
        }
        similarity /= 5.0f;
        
        if(similarity > 0.7f && 
           sys->longterm_mem.memories[i].confidence > best_confidence) {
            best_match = sys->longterm_mem.memories[i].result;
            best_confidence = sys->longterm_mem.memories[i].confidence;
        }
    }
    
    return best_match;
}

// Reasoning - استنتاج
static inline void add_rule(ThinkingSystem* sys, float* premise, 
                           float conclusion, float confidence) {
    if(sys->rules.count >= 50) return;
    
    int idx = sys->rules.count;
    memcpy(sys->rules.rules[idx].premise, premise, sizeof(float)*5);
    sys->rules.rules[idx].conclusion = conclusion;
    sys->rules.rules[idx].confidence = confidence;
    sys->rules.count++;
}

static inline float apply_reasoning(ThinkingSystem* sys, float* input) {
    float best_conclusion = 0;
    float best_confidence = 0;
    
    for(int i=0; i<sys->rules.count; i++) {
        float match = 0;
        for(int j=0; j<5; j++) {
            match += 1.0f - fabsf(sys->rules.rules[i].premise[j] - input[j]);
        }
        match /= 5.0f;
        
        if(match > 0.8f && sys->rules.rules[i].confidence > best_confidence) {
            best_conclusion = sys->rules.rules[i].conclusion;
            best_confidence = sys->rules.rules[i].confidence;
        }
    }
    
    return best_conclusion;
}

// Planning - تخطيط
static inline void create_plan(ThinkingSystem* sys, const char* goal) {
    sys->current_plan.count = 0;
    sys->current_plan.total_confidence = 0;
    
    // مثال: خطة لحل مسألة رياضية
    if(strstr(goal, "math")) {
        PlanStep* step;
        
        // Step 1: فهم المسألة
        step = &sys->current_plan.steps[0];
        strcpy(step->action, "Understand problem");
        step->expected_result = 0.9f;
        step->priority = 1.0f;
        step->dep_count = 0;
        
        // Step 2: تحليل المعطيات
        step = &sys->current_plan.steps[1];
        strcpy(step->action, "Analyze inputs");
        step->expected_result = 0.8f;
        step->priority = 0.9f;
        step->dependencies[0] = 0;
        step->dep_count = 1;
        
        // Step 3: اختيار العملية
        step = &sys->current_plan.steps[2];
        strcpy(step->action, "Select operation");
        step->expected_result = 0.85f;
        step->priority = 0.8f;
        step->dependencies[0] = 1;
        step->dep_count = 1;
        
        // Step 4: تنفيذ
        step = &sys->current_plan.steps[3];
        strcpy(step->action, "Execute");
        step->expected_result = 0.95f;
        step->priority = 1.0f;
        step->dependencies[0] = 2;
        step->dep_count = 1;
        
        // Step 5: التحقق
        step = &sys->current_plan.steps[4];
        strcpy(step->action, "Verify result");
        step->expected_result = 0.9f;
        step->priority = 0.7f;
        step->dependencies[0] = 3;
        step->dep_count = 1;
        
        sys->current_plan.count = 5;
        sys->current_plan.total_confidence = 0.88f;
    }
}

// Context - السياق
static inline void set_context(ThinkingSystem* sys, const char* situation, 
                              float urgency, float importance) {
    strncpy(sys->context.situation, situation, 128);
    sys->context.urgency = urgency;
    sys->context.importance = importance;
    
    // البحث عن تجارب مشابهة
    sys->context.related_count = 0;
    for(int i=0; i<sys->longterm_mem.count && sys->context.related_count < 10; i++) {
        if(sys->longterm_mem.memories[i].confidence > 0.7f) {
            sys->context.related_memories[sys->context.related_count++] = i;
        }
    }
}

// Complete Thinking Process
static inline float think_complete(ThinkingSystem* sys, float* input, 
                                   const char* goal) {
    // 1. Set context
    set_context(sys, goal, 0.5f, 0.8f);
    
    // 2. Store in working memory
    add_to_working_memory(sys, "current_input", input[0]);
    
    // 3. Check long-term memory
    float recalled = recall_from_longterm(sys, input);
    if(recalled > 0) {
        add_to_working_memory(sys, "recalled", recalled);
    }
    
    // 4. Apply reasoning
    float reasoned = apply_reasoning(sys, input);
    if(reasoned > 0) {
        add_to_working_memory(sys, "reasoned", reasoned);
    }
    
    // 5. Create plan
    create_plan(sys, goal);
    
    // 6. Make decision (combine all sources)
    float decision = 0;
    int sources = 0;
    
    if(recalled > 0) { decision += recalled; sources++; }
    if(reasoned > 0) { decision += reasoned; sources++; }
    if(sources > 0) decision /= sources;
    
    // 7. Store decision in working memory
    add_to_working_memory(sys, "decision", decision);
    
    sys->total_decisions++;
    return decision;
}

// Learning from feedback
static inline void learn_from_result(ThinkingSystem* sys, float* input, 
                                    float result, int success) {
    // Store experience
    store_experience(sys, input, result, success);
    
    // Update statistics
    if(success) {
        sys->successful_decisions++;
    } else {
        sys->failed_decisions++;
    }
    
    // Extract rule if confident
    if(success && sys->successful_decisions > 5) {
        add_rule(sys, input, result, 0.8f);
    }
}

// Print system state
static inline void print_thinking_state(ThinkingSystem* sys) {
    printf("   🧠 Thinking System State:\n");
    printf("   ├── Working Memory: %d items\n", sys->working_mem.count);
    printf("   ├── Long-term Memory: %d experiences\n", sys->longterm_mem.count);
    printf("   ├── Rules: %d rules\n", sys->rules.count);
    printf("   ├── Current Plan: %d steps\n", sys->current_plan.count);
    printf("   ├── Total Decisions: %d\n", sys->total_decisions);
    printf("   ├── Success Rate: %.1f%%\n", 
           sys->total_decisions > 0 ? 
           100.0f * sys->successful_decisions / sys->total_decisions : 0);
    printf("   └── Learning Rate: %.2f\n", sys->learning_rate);
}

#endif // REASONING_SYSTEM_H
