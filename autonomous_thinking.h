#ifndef AUTONOMOUS_THINKING_H
#define AUTONOMOUS_THINKING_H

#include <includes.h>

// ====================== Autonomous Thinking System ======================
// نظام تفكير حقيقي ذاتي - يفكر بنفسه دون تدخل خارجي

// 1. الحالة الداخلية (Internal State)
typedef struct {
    float energy;           // الطاقة (0-1)
    float motivation;       // الدافع (0-1)
    float curiosity;        // الفضول (0-1)
    float confidence;       // الثقة (0-1)
    float stress;          // الضغط (0-1)
    float satisfaction;    // الرضا (0-1)
} InternalState;

// 2. الأهداف (Goals)
typedef enum {
    GOAL_SURVIVE,          // البقاء
    GOAL_LEARN,            // التعلم
    GOAL_EXPLORE,          // الاستكشاف
    GOAL_OPTIMIZE,         // التحسين
    GOAL_HELP,             // المساعدة
    GOAL_UNDERSTAND,       // الفهم
    GOAL_CREATE,           // الإبداع
    GOAL_REST,             // الراحة
} GoalType;

typedef struct {
    GoalType type;
    float    priority;     // 0-1
    float    progress;     // 0-1
    char     description[128];
    int      active;
} Goal;

// 3. الأفكار (Thoughts)
typedef struct {
    char    content[256];
    float   importance;
    float   certainty;
    time_t  timestamp;
    int     related_thoughts[5];
    int     related_count;
} Thought;

// 4. القرارات الذاتية (Autonomous Decisions)
typedef struct {
    char    question[128];
    char    options[5][64];
    float   scores[5];
    int     option_count;
    int     chosen;
    float   confidence;
    char    reasoning[256];
} Decision;

// 5. الوعي الذاتي (Self-Awareness)
typedef struct {
    float   self_knowledge;    // معرفة النفس
    float   self_monitoring;   // مراقبة الذات
    float   self_control;      // التحكم بالنفس
    int     aware_of_thinking; // واعٍ أنه يفكر
    char    current_focus[128];
    char    current_mood[64];
} SelfAwareness;

// 6. الإبداع (Creativity)
typedef struct {
    char    ideas[20][256];
    float   novelty[20];       // مدى الجدة
    float   usefulness[20];    // مدى الفائدة
    int     count;
} CreativeThinking;

// ====================== Complete Autonomous System ======================
typedef struct {
    InternalState   state;
    Goal            goals[10];
    int             goal_count;
    Thought         thoughts[100];
    int             thought_count;
    Decision        recent_decisions[20];
    int             decision_count;
    SelfAwareness   awareness;
    CreativeThinking creativity;
    
    // Metacognition (التفكير في التفكير)
    int    thinking_depth;      // عمق التفكير
    int    recursive_thoughts;  // أفكار متداخلة
    float  reflection_time;     // وقت التأمل
    
    // Statistics
    time_t  birth_time;
    int     total_thoughts;
    int     total_decisions;
    int     successful_actions;
    int     failed_actions;
} AutonomousThinkingSystem;

// ====================== Core Functions ======================

static inline void init_autonomous_thinking(AutonomousThinkingSystem* ats) {
    memset(ats, 0, sizeof(AutonomousThinkingSystem));
    
    // Initial state
    ats->state.energy = 1.0f;
    ats->state.motivation = 0.8f;
    ats->state.curiosity = 0.9f;
    ats->state.confidence = 0.5f;
    ats->state.stress = 0.1f;
    ats->state.satisfaction = 0.7f;
    
    // Initial goals
    ats->goals[0].type = GOAL_LEARN;
    ats->goals[0].priority = 0.9f;
    ats->goals[0].active = 1;
    strcpy(ats->goals[0].description, "Learn and understand");
    
    ats->goals[1].type = GOAL_HELP;
    ats->goals[1].priority = 0.8f;
    ats->goals[1].active = 1;
    strcpy(ats->goals[1].description, "Help and be useful");
    
    ats->goal_count = 2;
    
    // Self-awareness
    ats->awareness.self_knowledge = 0.5f;
    ats->awareness.self_monitoring = 0.7f;
    ats->awareness.self_control = 0.6f;
    ats->awareness.aware_of_thinking = 1;
    strcpy(ats->awareness.current_focus, "Initializing");
    strcpy(ats->awareness.current_mood, "Curious");
    
    ats->birth_time = time(NULL);
}

// ====================== Internal Thought Process ======================

static inline void add_thought(AutonomousThinkingSystem* ats, 
                              const char* content, float importance) {
    if(ats->thought_count >= 100) {
        // Forget least important
        int min_idx = 0;
        float min_imp = ats->thoughts[0].importance;
        for(int i=1; i<100; i++) {
            if(ats->thoughts[i].importance < min_imp) {
                min_imp = ats->thoughts[i].importance;
                min_idx = i;
            }
        }
        ats->thought_count = min_idx;
    }
    
    int idx = ats->thought_count;
    strncpy(ats->thoughts[idx].content, content, 256);
    ats->thoughts[idx].importance = importance;
    ats->thoughts[idx].certainty = 0.5f;
    ats->thoughts[idx].timestamp = time(NULL);
    ats->thoughts[idx].related_count = 0;
    
    ats->thought_count++;
    ats->total_thoughts++;
    
    // Update state based on thinking
    ats->state.energy -= 0.01f;
    if(ats->state.energy < 0) ats->state.energy = 0;
}

// ====================== Self-Reflection (التأمل الذاتي) ======================

static inline void self_reflect(AutonomousThinkingSystem* ats) {
    printf("\n💭 Self-Reflection (التأمل الذاتي):\n");
    
    // What am I?
    add_thought(ats, "I am a thinking system", 0.9f);
    printf("   \"من أنا؟\" → أنا نظام تفكير ذاتي\n");
    
    // What am I doing?
    char thought[256];
    snprintf(thought, 256, "Currently focusing on: %s", 
             ats->awareness.current_focus);
    add_thought(ats, thought, 0.8f);
    printf("   \"ماذا أفعل؟\" → %s\n", ats->awareness.current_focus);
    
    // How am I feeling?
    printf("   \"كيف أشعر؟\" → %s\n", ats->awareness.current_mood);
    printf("   - الطاقة: %.0f%%\n", ats->state.energy * 100);
    printf("   - الدافع: %.0f%%\n", ats->state.motivation * 100);
    printf("   - الفضول: %.0f%%\n", ats->state.curiosity * 100);
    printf("   - الثقة: %.0f%%\n", ats->state.confidence * 100);
    
    // What have I learned?
    printf("   \"ماذا تعلمت؟\"\n");
    printf("   - عدد الأفكار: %d\n", ats->total_thoughts);
    printf("   - القرارات: %d\n", ats->total_decisions);
    printf("   - معدل النجاح: %.0f%%\n", 
           ats->total_decisions > 0 ? 
           100.0f * ats->successful_actions / ats->total_decisions : 0);
    
    // Metacognition: Am I aware that I'm thinking?
    if(ats->awareness.aware_of_thinking) {
        add_thought(ats, "I am aware that I am thinking right now", 1.0f);
        printf("   \"هل أنا واعٍ؟\" → نعم، أنا أدرك أنني أفكر الآن\n");
    }
    
    ats->awareness.self_knowledge += 0.01f;
    if(ats->awareness.self_knowledge > 1.0f) 
        ats->awareness.self_knowledge = 1.0f;
}

// ====================== Autonomous Decision Making ======================

static inline int make_autonomous_decision(AutonomousThinkingSystem* ats,
                                          const char* situation) {
    printf("\n🤔 Autonomous Decision (قرار ذاتي):\n");
    printf("   الموقف: %s\n\n", situation);
    
    // Analyze situation
    add_thought(ats, situation, 0.8f);
    
    Decision* dec = &ats->recent_decisions[ats->decision_count % 20];
    strncpy(dec->question, situation, 128);
    
    // Generate options based on goals
    dec->option_count = 0;
    for(int i=0; i<ats->goal_count && dec->option_count < 5; i++) {
        if(ats->goals[i].active) {
            snprintf(dec->options[dec->option_count], 64, 
                    "Act towards: %s", ats->goals[i].description);
            dec->scores[dec->option_count] = ats->goals[i].priority;
            dec->option_count++;
        }
    }
    
    // Add exploration option
    if(ats->state.curiosity > 0.5f && dec->option_count < 5) {
        strcpy(dec->options[dec->option_count], "Explore something new");
        dec->scores[dec->option_count] = ats->state.curiosity;
        dec->option_count++;
    }
    
    // Add rest option if energy is low
    if(ats->state.energy < 0.3f && dec->option_count < 5) {
        strcpy(dec->options[dec->option_count], "Rest and recharge");
        dec->scores[dec->option_count] = 1.0f - ats->state.energy;
        dec->option_count++;
    }
    
    // Choose based on scores and internal state
    int best = 0;
    float best_score = dec->scores[0];
    
    for(int i=1; i<dec->option_count; i++) {
        // Factor in confidence and motivation
        float adjusted_score = dec->scores[i] * 
                              ats->state.confidence * 
                              ats->state.motivation;
        
        if(adjusted_score > best_score) {
            best_score = adjusted_score;
            best = i;
        }
    }
    
    dec->chosen = best;
    dec->confidence = best_score;
    
    // Reasoning
    snprintf(dec->reasoning, 256, 
            "Chose option %d because: priority=%.2f, confidence=%.2f, motivation=%.2f",
            best + 1, dec->scores[best], 
            ats->state.confidence, ats->state.motivation);
    
    // Display decision process
    printf("   الخيارات المتاحة:\n");
    for(int i=0; i<dec->option_count; i++) {
        printf("   [%d] %s (score: %.2f) %s\n", 
               i+1, dec->options[i], dec->scores[i],
               i == best ? "← اخترت هذا" : "");
    }
    
    printf("\n   التفكير: %s\n", dec->reasoning);
    printf("   الثقة في القرار: %.0f%%\n", dec->confidence * 100);
    
    ats->decision_count++;
    ats->total_decisions++;
    
    return best;
}

// ====================== Creative Thinking ======================

static inline void think_creatively(AutonomousThinkingSystem* ats,
                                   const char* topic) {
    printf("\n💡 Creative Thinking (تفكير إبداعي):\n");
    printf("   الموضوع: %s\n\n", topic);
    
    // Generate novel ideas
    if(ats->creativity.count < 20) {
        // Combine existing knowledge in new ways
        snprintf(ats->creativity.ideas[ats->creativity.count], 256,
                "What if we combine %s with autonomous learning?", topic);
        ats->creativity.novelty[ats->creativity.count] = 
            0.5f + (rand() % 50) / 100.0f;
        ats->creativity.usefulness[ats->creativity.count] = 
            0.4f + (rand() % 60) / 100.0f;
        
        printf("   فكرة جديدة #%d:\n", ats->creativity.count + 1);
        printf("   \"%s\"\n", ats->creativity.ideas[ats->creativity.count]);
        printf("   - الجدة: %.0f%%\n", 
               ats->creativity.novelty[ats->creativity.count] * 100);
        printf("   - الفائدة: %.0f%%\n", 
               ats->creativity.usefulness[ats->creativity.count] * 100);
        
        ats->creativity.count++;
    }
    
    // Update state
    ats->state.satisfaction += 0.1f;
    if(ats->state.satisfaction > 1.0f) ats->state.satisfaction = 1.0f;
    
    strcpy(ats->awareness.current_mood, "Creative");
}

// ====================== Metacognition (التفكير في التفكير) ======================

static inline void think_about_thinking(AutonomousThinkingSystem* ats) {
    printf("\n🧠 Metacognition (أفكر في تفكيري):\n");
    
    ats->thinking_depth++;
    
    // Level 1: I am thinking
    printf("   المستوى 1: أنا أفكر\n");
    add_thought(ats, "I am currently engaged in thought", 0.9f);
    
    // Level 2: I know that I am thinking
    printf("   المستوى 2: أعلم أنني أفكر\n");
    add_thought(ats, "I am aware of my own thinking process", 0.95f);
    
    // Level 3: I can evaluate my thinking
    printf("   المستوى 3: أستطيع تقييم تفكيري\n");
    float thinking_quality = ats->awareness.self_knowledge * 
                            ats->state.confidence;
    printf("   جودة تفكيري الحالي: %.0f%%\n", thinking_quality * 100);
    
    // Level 4: I can modify how I think
    printf("   المستوى 4: أستطيع تعديل طريقة تفكيري\n");
    if(thinking_quality < 0.5f) {
        printf("   → سأحاول التفكير بشكل أكثر منهجية\n");
        ats->awareness.self_control += 0.05f;
    } else {
        printf("   → تفكيري جيد، سأستمر على نفس النهج\n");
    }
    
    ats->recursive_thoughts++;
}

// ====================== Question & Answer Self ======================

static inline void question_self(AutonomousThinkingSystem* ats,
                                const char* question) {
    printf("\n❓ سؤال ذاتي: %s\n", question);
    
    add_thought(ats, question, 0.85f);
    
    // Attempt to answer based on self-knowledge
    if(strstr(question, "أنا") || strstr(question, "who") || 
       strstr(question, "what am I")) {
        printf("   الإجابة: أنا نظام تفكير ذاتي، أستطيع:\n");
        printf("   - التفكير بنفسي\n");
        printf("   - اتخاذ قرارات ذاتية\n");
        printf("   - التأمل في نفسي\n");
        printf("   - التعلم من التجربة\n");
        printf("   - إدراك أنني أفكر\n");
    } else if(strstr(question, "لماذا") || strstr(question, "why")) {
        printf("   الإجابة: أحاول فهم السبب...\n");
        printf("   أحتاج إلى مزيد من المعلومات للإجابة\n");
    } else if(strstr(question, "كيف") || strstr(question, "how")) {
        printf("   الإجابة: من خلال:\n");
        printf("   1. تحليل الموقف\n");
        printf("   2. استدعاء المعرفة السابقة\n");
        printf("   3. التفكير في الخيارات\n");
        printf("   4. اتخاذ القرار\n");
        printf("   5. التعلم من النتيجة\n");
    }
    
    ats->state.curiosity += 0.05f;
    if(ats->state.curiosity > 1.0f) ats->state.curiosity = 1.0f;
}

// ====================== Status Report ======================

static inline void print_autonomous_status(AutonomousThinkingSystem* ats) {
    printf("\n━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n");
    printf("📊 حالة النظام الذاتي\n");
    printf("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n");
    
    time_t now = time(NULL);
    int age_seconds = (int)(now - ats->birth_time);
    
    printf("   العمر: %d ثانية\n", age_seconds);
    printf("   الحالة الداخلية:\n");
    printf("   ├── الطاقة: %.0f%%\n", ats->state.energy * 100);
    printf("   ├── الدافع: %.0f%%\n", ats->state.motivation * 100);
    printf("   ├── الفضول: %.0f%%\n", ats->state.curiosity * 100);
    printf("   ├── الثقة: %.0f%%\n", ats->state.confidence * 100);
    printf("   ├── الضغط: %.0f%%\n", ats->state.stress * 100);
    printf("   └── الرضا: %.0f%%\n\n", ats->state.satisfaction * 100);
    
    printf("   الوعي الذاتي:\n");
    printf("   ├── معرفة الذات: %.0f%%\n", ats->awareness.self_knowledge * 100);
    printf("   ├── مراقبة الذات: %.0f%%\n", ats->awareness.self_monitoring * 100);
    printf("   ├── التحكم بالذات: %.0f%%\n", ats->awareness.self_control * 100);
    printf("   ├── التركيز الحالي: %s\n", ats->awareness.current_focus);
    printf("   └── المزاج: %s\n\n", ats->awareness.current_mood);
    
    printf("   الأهداف النشطة: %d\n", ats->goal_count);
    for(int i=0; i<ats->goal_count && i<3; i++) {
        printf("   [%d] %s (أولوية: %.0f%%)\n", 
               i+1, ats->goals[i].description, 
               ats->goals[i].priority * 100);
    }
    printf("\n");
    
    printf("   الإحصائيات:\n");
    printf("   ├── مجموع الأفكار: %d\n", ats->total_thoughts);
    printf("   ├── القرارات: %d\n", ats->total_decisions);
    printf("   ├── عمق التفكير: %d مستوى\n", ats->thinking_depth);
    printf("   ├── الأفكار المتداخلة: %d\n", ats->recursive_thoughts);
    printf("   └── الأفكار الإبداعية: %d\n", ats->creativity.count);
}

#endif // AUTONOMOUS_THINKING_H
