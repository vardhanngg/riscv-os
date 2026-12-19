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
        if((tf->a7)==get_procid){
            uart_puts("trap due to getpid function \n");
            if(current_process)
            tf->a0=current_process->pid;
        }
        else
        if((tf->a7)==print_hexa){
            uart_puts("trap due to printpid function \n");
            uart_puts("pid is : ");
            uart_hex(tf->a0);
        }
        tf->sepc=tf->sepc+4;
        return tf;
    }
    //tf->sepc=tf->sepc+4;
    //return tf;
    uart_puts("into while....");
    while(1);
}