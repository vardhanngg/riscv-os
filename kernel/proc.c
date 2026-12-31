#include "proc.h"
#include "proc_wrapper.h"
// #define MAX_PROCESSES 8
// extern char proc_wrapper[];
extern char _process_stacks_start[];
struct process process_table[MAX_PROCESSES];
struct process *current_process = 0;

process* find_next_process(void){
    for(int i=0;i<MAX_PROCESSES;i=i+1){
        
        if(__atomic_load_n (&process_table[i].status,__ATOMIC_ACQUIRE)==ready){
            process_table[i].status=running;
            return &process_table[i];
        }
    }
    return (process*)(0);
}

void process_init(void)
{ // basic initialisation of all the processes
    for (int i = 0; i < MAX_PROCESSES; i = i + 1)
    {
        //process_table[i].hart = -1;
        process_table[i].pc = 0;
        process_table[i].pid = i;
        process_table[i].status = idle;
        process_table[i].sp = (unsigned long)_process_stacks_start + (i + 1) * 4096UL;
        /* Zero trapframe fields explicitly so GCC does not emit a memset call (DU)*/
        unsigned char *tf_bytes = (unsigned char *)&process_table[i].tf;
        for (unsigned long b = 0; b < sizeof(trapframe); b++)
        {
            tf_bytes[b] = 0;
        }
    }
    // process_table[0].status=blocked;
    // process_table[7].status=ready;
}
// returns pointer of created processes table
struct process *process_create(void (*task)(void))
{              // passing the task(function) that we need to create
    if (!task) // if null pointer, return -1
        // return -1;
        // return ((trapframe*)0);
        return (process *)0;
    for (int i = 0; i < MAX_PROCESSES; i = i + 1)
    { // clearing the bytes in trapframe
        if (process_table[i].status == idle)
        {
            unsigned char *tf_byte = (unsigned char *)&process_table[i].tf;
            for (unsigned long b = 0; b < sizeof(process_table[i].tf); b = b + 1)
            {
                tf_byte[b] = 0;
            }
            process_table[i].pc = (unsigned long)task;
            // process_table[i].tf.sepc=(unsigned long)task;
            process_table[i].tf.sepc = (unsigned long)proc_wrapper; // so that initially i directly jump to the wrapper before jumping the this process
            process_table[i].tf.a0 = (unsigned long)task;           // so that i can use the a0 register later when i am in the wrapper
            process_table[i].tf.sstatus = (1UL << 5);               // becaause spie is the 5th bit
            // and so we are making it 1 so that we enable interrrupts
            process_table[i].tf.sstatus = process_table[i].tf.sstatus & ~(1UL << 8); // setting 8th bit 0,already 0 but for sake of understanding that the return address(spp) afer this is umode
            process_table[i].tf.sp = process_table[i].sp;                            // load the stack pointer into trapframe's sp
            //process_table[i].hart = -1;    
            __asm__ volatile ("fence w,w":::"memory");//add fence                                          // since the process is still not running so no hart is assigned
            process_table[i].status = ready;
            // return process_table[i].pid;
            // return &process_table[i].tf;
            return &process_table[i];
        }
    }
    // return -1;
    // return (trapframe*)0;
    return (process *)0;
}
