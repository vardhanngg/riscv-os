#include "proc.h"
#define MAX_PROCESSES 8
extern char _process_stacks_start[];
static struct process process_table[MAX_PROCESSES];
void process_init(void){
    for(int i=0;i<MAX_PROCESSES;i=i+1){
        process_table[i].hart=-1;
        process_table[i].pc=0;
        process_table[i].pid=i;
        process_table[i].status=idle;
        process_table[i].sp=(unsigned long) _process_stacks_start+(i+1) * 4096UL;
        /* Zero trapframe fields explicitly so GCC does not emit a memset call */
        process_table[i].tf.gp = 0;
        process_table[i].tf.tp = 0;
        process_table[i].tf.ra = 0;
        process_table[i].tf.sp = 0;
        process_table[i].tf.sepc = 0;
        process_table[i].tf.sstatus = 0;
        unsigned char *tf_bytes = (unsigned char *)&process_table[i].tf;
for (unsigned long b = 0; b < sizeof(trapframe); b++) {
    tf_bytes[b] = 0;
}

    }
}