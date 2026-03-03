#ifndef TERMINAL_OPS_H
#define TERMINAL_OPS_H

#include <../types/includes.h>

// ====================== Terminal Operations ======================

typedef enum {
    // File Operations (0-9)
    TERM_LS=0, TERM_PWD, TERM_CD, TERM_MKDIR, TERM_RMDIR,
    TERM_TOUCH, TERM_RM, TERM_CP, TERM_MV, TERM_CAT,
    
    // File Info (10-14)
    TERM_STAT, TERM_FILE, TERM_DU, TERM_DF, TERM_FIND,
    
    // Process (15-19)
    TERM_PS, TERM_KILL, TERM_TOP, TERM_PGREP, TERM_PKILL,
    
    // Text Processing (20-29)
    TERM_ECHO, TERM_GREP, TERM_HEAD, TERM_TAIL, TERM_WC,
    TERM_SORT, TERM_UNIQ, TERM_CUT, TERM_TR, TERM_SED,
    
    // System (30-34)
    TERM_UNAME, TERM_WHOAMI, TERM_DATE, TERM_UPTIME, TERM_FREE,
    
    // Network (35-39)
    TERM_PING, TERM_WGET, TERM_CURL, TERM_NETSTAT, TERM_IFCONFIG,
    
    // Compression (40-44)
    TERM_TAR, TERM_GZIP, TERM_GUNZIP, TERM_ZIP, TERM_UNZIP,
    
    // Permissions (45-47)
    TERM_CHMOD, TERM_CHOWN, TERM_CHGRP,
    
    TERM_OP_COUNT = 48
} TerminalOpID;

// ====================== C Implementation Functions ======================

// File Operations
static inline int term_ls(const char* path) {
    DIR* dir = opendir(path ? path : ".");
    if(!dir) return -1;
    
    struct dirent* entry;
    int count = 0;
    while((entry = readdir(dir)) != NULL) {
        if(entry->d_name[0] != '.') {  // skip hidden
            printf("%s  ", entry->d_name);
            count++;
        }
    }
    printf("\n");
    closedir(dir);
    return count;
}

static inline int term_pwd(char* buffer, size_t size) {
    if(getcwd(buffer, size) == NULL) return -1;
    printf("%s\n", buffer);
    return 0;
}

static inline int term_cd(const char* path) {
    return chdir(path ? path : getenv("HOME"));
}

static inline int term_mkdir(const char* path) {
    return mkdir(path, 0755);
}

static inline int term_rmdir(const char* path) {
    return rmdir(path);
}

static inline int term_touch(const char* path) {
    FILE* f = fopen(path, "a");
    if(!f) return -1;
    fclose(f);
    return 0;
}

static inline int term_rm(const char* path) {
    return unlink(path);
}

static inline int term_cp(const char* src, const char* dst) {
    FILE* fsrc = fopen(src, "rb");
    if(!fsrc) return -1;
    
    FILE* fdst = fopen(dst, "wb");
    if(!fdst) { fclose(fsrc); return -1; }
    
    char buffer[4096];
    size_t n;
    while((n = fread(buffer, 1, sizeof(buffer), fsrc)) > 0) {
        fwrite(buffer, 1, n, fdst);
    }
    
    fclose(fsrc);
    fclose(fdst);
    return 0;
}

static inline int term_mv(const char* src, const char* dst) {
    return rename(src, dst);
}

static inline int term_cat(const char* path) {
    FILE* f = fopen(path, "r");
    if(!f) return -1;
    
    char buffer[4096];
    while(fgets(buffer, sizeof(buffer), f)) {
        printf("%s", buffer);
    }
    
    fclose(f);
    return 0;
}

// File Info
static inline int term_stat(const char* path) {
    struct stat st;
    if(stat(path, &st) != 0) return -1;
    
    printf("File: %s\n", path);
    printf("Size: %ld bytes\n", st.st_size);
    printf("Mode: %o\n", st.st_mode & 0777);
    printf("Links: %ld\n", st.st_nlink);
    return 0;
}

static inline int term_file(const char* path) {
    struct stat st;
    if(stat(path, &st) != 0) return -1;
    
    if(S_ISDIR(st.st_mode)) printf("%s: directory\n", path);
    else if(S_ISREG(st.st_mode)) printf("%s: regular file\n", path);
    else if(S_ISLNK(st.st_mode)) printf("%s: symbolic link\n", path);
    else printf("%s: special file\n", path);
    
    return 0;
}

// Process Operations
static inline int term_exec(const char* cmd) {
    return system(cmd);
}

// Text Processing
static inline int term_echo(const char* text) {
    printf("%s\n", text);
    return 0;
}

static inline int term_grep(const char* pattern, const char* file) {
    char cmd[512];
    snprintf(cmd, sizeof(cmd), "grep '%s' '%s'", pattern, file);
    return system(cmd);
}

static inline int term_head(const char* file, int lines) {
    FILE* f = fopen(file, "r");
    if(!f) return -1;
    
    char buffer[4096];
    for(int i=0; i<lines && fgets(buffer, sizeof(buffer), f); i++) {
        printf("%s", buffer);
    }
    
    fclose(f);
    return 0;
}

static inline int term_tail(const char* file, int lines) {
    char cmd[512];
    snprintf(cmd, sizeof(cmd), "tail -n %d '%s'", lines, file);
    return system(cmd);
}

static inline int term_wc(const char* file) {
    FILE* f = fopen(file, "r");
    if(!f) return -1;
    
    int lines=0, words=0, chars=0;
    char buffer[4096];
    
    while(fgets(buffer, sizeof(buffer), f)) {
        lines++;
        chars += strlen(buffer);
        
        char* token = strtok(buffer, " \t\n");
        while(token) {
            words++;
            token = strtok(NULL, " \t\n");
        }
    }
    
    printf("%d %d %d %s\n", lines, words, chars, file);
    fclose(f);
    return 0;
}

// System Info
static inline int term_uname() {
    return system("uname -a");
}

static inline int term_whoami() {
    char* user = getenv("USER");
    if(user) printf("%s\n", user);
    return user ? 0 : -1;
}

static inline int term_date() {
    return system("date");
}

static inline int term_uptime() {
    return system("uptime");
}

static inline int term_free() {
    return system("free -h");
}

// ====================== Operation Index ======================
typedef struct {
    TerminalOpID id;
    const char*  name;
    void*        func_ptr;
    uint8_t      num_args;
    uint8_t      category;
    const char*  description;
} TerminalOpEntry;

#define CAT_FILE    0
#define CAT_INFO    1
#define CAT_PROC    2
#define CAT_TEXT    3
#define CAT_SYS     4
#define CAT_NET     5
#define CAT_COMP    6
#define CAT_PERM    7

static TerminalOpEntry TERMINAL_OPS[] = {
    // File Operations
    {TERM_LS,      "ls",      (void*)term_ls,      1, CAT_FILE, "list directory"},
    {TERM_PWD,     "pwd",     (void*)term_pwd,     2, CAT_FILE, "print working dir"},
    {TERM_CD,      "cd",      (void*)term_cd,      1, CAT_FILE, "change directory"},
    {TERM_MKDIR,   "mkdir",   (void*)term_mkdir,   1, CAT_FILE, "make directory"},
    {TERM_RMDIR,   "rmdir",   (void*)term_rmdir,   1, CAT_FILE, "remove directory"},
    {TERM_TOUCH,   "touch",   (void*)term_touch,   1, CAT_FILE, "create file"},
    {TERM_RM,      "rm",      (void*)term_rm,      1, CAT_FILE, "remove file"},
    {TERM_CP,      "cp",      (void*)term_cp,      2, CAT_FILE, "copy file"},
    {TERM_MV,      "mv",      (void*)term_mv,      2, CAT_FILE, "move file"},
    {TERM_CAT,     "cat",     (void*)term_cat,     1, CAT_FILE, "concatenate"},
    
    // File Info
    {TERM_STAT,    "stat",    (void*)term_stat,    1, CAT_INFO, "file status"},
    {TERM_FILE,    "file",    (void*)term_file,    1, CAT_INFO, "file type"},
    {TERM_WC,      "wc",      (void*)term_wc,      1, CAT_TEXT, "word count"},
    
    // Text Processing
    {TERM_ECHO,    "echo",    (void*)term_echo,    1, CAT_TEXT, "print text"},
    {TERM_GREP,    "grep",    (void*)term_grep,    2, CAT_TEXT, "search pattern"},
    {TERM_HEAD,    "head",    (void*)term_head,    2, CAT_TEXT, "first lines"},
    {TERM_TAIL,    "tail",    (void*)term_tail,    2, CAT_TEXT, "last lines"},
    
    // System
    {TERM_UNAME,   "uname",   (void*)term_uname,   0, CAT_SYS,  "system info"},
    {TERM_WHOAMI,  "whoami",  (void*)term_whoami,  0, CAT_SYS,  "current user"},
    {TERM_DATE,    "date",    (void*)term_date,    0, CAT_SYS,  "current date"},
    {TERM_UPTIME,  "uptime",  (void*)term_uptime,  0, CAT_SYS,  "system uptime"},
    {TERM_FREE,    "free",    (void*)term_free,    0, CAT_SYS,  "memory info"},
};

#define NUM_TERMINAL_OPS (sizeof(TERMINAL_OPS)/sizeof(TERMINAL_OPS[0]))

#endif // TERMINAL_OPS_H
