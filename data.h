#include <time.h>
#include <stdbool.h>

struct KTableEntry {
    char* field;
    char* value;
    struct KTableEntry* next;
};

typedef struct _KTermin {
    struct tm time_begin;
    struct tm time_finish;
    char* betreff;
    char* info;
    bool is_all_day;
    struct KTableEntry* entries;
} KTermin;

typedef struct _KTask {
    char* name;
    char* desc;
    bool done;
    struct tm deadline;
} KTask;

typedef struct _KProject {
    char* name;
    char* desc;
} KProject;
