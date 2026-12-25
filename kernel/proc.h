#ifndef PROC_H
#define PROC_H
#define MAX_PROCESSES 8
//static struct process process_table[MAX_PROCESSES];

enum process_status{  //structure for the status of the process
    idle,
    ready,
    running,
    blocked
};

typedef struct trapframe{   //things to store for context switch
    unsigned long gp;
    unsigned long tp;
    unsigned long ra;
    unsigned long sp;//at time of trap
    unsigned long t0,t1,t2,t3,t4,t5,t6;
    unsigned long s0,s1,s2,s3,s4,s5,s6,s7,s8,s9,s10,s11;
    unsigned long a0,a1,a2,a3,a4,a5,a6,a7;
    unsigned long sepc;
    unsigned long sstatus;
    unsigned long hartid;
}trapframe;
typedef struct process{    //process control bl.
    int pid;
    enum process_status status;
    //int hart; because its now set in trapframe
    unsigned long sp;
    unsigned long pc;
    trapframe tf;
}process;
void process_init(void);
extern struct process *current_process; //to store the current process
//trapframe * process_create(void(*task)(void));
process * process_create(void(*task)(void));
process* find_next_process(void);
extern struct process process_table[MAX_PROCESSES];

#endif
