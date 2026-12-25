#ifndef HELPER
#define HELPER
#include "proc.h"
unsigned long read_scause(void);//defined in helper.s
//void printf(unsigned long arg);
int get_pid(void);
void print_hex(unsigned long);
void process_complete(void);
process* find_next_process(void);
enum helper_functions{
    get_procid =1, //1 for getting a pid of a process
    print_hexa,//2 pring hex of given input
    process_completed
};

#endif
