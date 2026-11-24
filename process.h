#include "context.h"
typedef void (*process_entry_t)(void);
enum lifecycle_state{ READY, RUNNING, FINISHED};
struct process{
    #define STACK_SIZE 4096
    process_entry_t entryfunction;
    unsigned char stack[STACK_SIZE];
    struct context context;
    enum lifecycle_state state;
    int exit_status;
    
};


void process_create(struct process *process, process_entry_t entry);
void process_run(struct process *process);
void process_yield(void);
void process_exit(int status);
