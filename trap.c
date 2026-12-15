#include "trap.h"
#include "uart.h"
#include "proc.h"
#include "helper.h"
trapframe* trap_handler(trapframe* tf){
    uart_puts("in trap handler\n");
    unsigned long scause=read_scause();
    uart_puts("scause is ");
    uart_hex(scause);
    if(scause==8){
        if((tf->a7)==0){
            uart_puts("trap due to getpid function");
            tf->a0=tf-> 
        }
        tf->sepc=tf->sepc+4;
    }
    return tf;
    while(1);
}