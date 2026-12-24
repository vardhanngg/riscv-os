#include "helper.h"
#include "uart.h"
#include "proc.h"
//#include "proc.h"
/*void prints(const char* s){
    uart_puts(s);
}
void printhex(unsigned long s){
    uart_hex(s);
}*/
int get_pid(void){
    register unsigned long a0 asm("a0"),a7 asm("a7");
    a7=get_procid;// defined as 1 in enum in helper.h
    __asm__ volatile ("ecall"
                        :"=r"(a0)
                        :"r"(a7)
                        :"memory");
    return a0;
    
}
void print_hex(unsigned long p){
    register unsigned long a0 asm("a0"),a7 asm("a7");
    a7=print_hexa;
    a0=p;
    __asm__ volatile ("ecall"
                        :"+r"(a0)//i think just r still works
                        :"r"(a7)
                        :"memory");
}
process* find_next_process(void){
    for(int i=0;i<MAX_PROCESSES;i=i+1){
        if(process_table[i].status==ready){
            process_table[i].status=running;
            return &process_table[i];
        }
    }
    return (process*)(0);
}
void process_complete(void){
    register unsigned long a7 asm("a7");
    a7=process_completed;
    __asm__ volatile ("ecall"
                      :
                       :"r"(a7)
                       :"memory");
}

