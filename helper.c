#include "helper.h"
#include "uart.h"
void prints(const char* s){
    uart_puts(s);
}
void printhex(unsigned long s){
    uart_hex(s);
}
int get_pid(void){
    register unsigned long a0,a7;
    a7=get_pid;// defined as 0 in enum iin helper.h
    __asm__ volatile ("ecall"
                        :"=r"(a0)
                        :"r"(a7)
                        :"memory");
    return a0;
    
}
