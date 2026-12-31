#include "trap.h"
#include "uart.h"
#include "proc.h"
#include "helper.h"
trapframe* trap_handler(trapframe* tf){
    uart_puts_hex("in trap handler on hart ",tf->hartid);
    unsigned long scause=read_scause();
    uart_puts("scause is ");
    uart_hex(scause);
    if(scause==8){
        if((tf->a7)==get_procid){
            uart_puts("\ntrap due to getpid function \n");
            if(current_process)
            tf->a0=current_process->pid;
        }
        else
        if((tf->a7)==print_hexa){
            uart_puts("\ntrap due to printpid function \n");
            uart_puts("pid is : ");
            uart_hex(tf->a0);
        }
        else
        if((tf->a7)==process_completed){
            uart_puts("\nprocess with pid ");
            uart_hex(current_process->pid);
            uart_puts("\ncompleted\n");
            current_process->status=idle;
            process* next_p=find_next_process();
            if(!next_p){
                uart_puts("didnt find next process so in traps while....");
                while(1);
            }
            
            next_p->tf.hartid=tf->hartid; //to select the correct stack
            current_process=next_p;
            //current_process->status=ready;
            return &current_process->tf;
            //return &current_process;
        }   
        tf->sepc=tf->sepc+4;
        return tf;
    }
    //tf->sepc=tf->sepc+4;
    //return tf;
    uart_puts("dont know reason of trap into while....");
    while(1);
}