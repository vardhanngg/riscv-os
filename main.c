#include "uart.h"
#include "proc.h"
#include "user_proc.h"
#include "trap.h"
#include "helper.h"
extern char _core_stacks_start[];
extern char _core_stacks_end[];
extern char _process_stacks_start[];
extern char _process_stacks_end[];
extern char _heap_start[];


void start_kernel(void){
    uart_puts("Hello, kernel World!\n");
    uart_puts("Core stack starts at ");
    uart_hex((unsigned long )_core_stacks_start);
    uart_puts("\n");
    setup_trap();
    process_init();//initialise all the processes
    //setup_trap();
    //extern void trap_entry(void);//defined in the trap.s
    struct process* created_process = process_create(user_process);
    current_process=created_process;
    if(!created_process){
        uart_puts("process creation failed");
        while(1);    
    }
    process_create(user_process);
    process_create(user_process);process_create(user_process);process_create(user_process);process_create(user_process);process_create(user_process);process_create(user_process);process_create(user_process);process_create(user_process);process_create(user_process);
    created_process->status=running;//because the first process is directly being called here so i am manually setting to running
    trap_exit(&(created_process->tf));//did this first time because i dont know how to get to umode for the first time the kernel starts
    
    while(1);
}