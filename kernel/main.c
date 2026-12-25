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
extern char hart1_entry[];
static unsigned long sbi_hart_start_call(unsigned long hartid,unsigned long start_address,unsigned long opaque){
    register unsigned long a0 asm("a0")=hartid;//the hart we want to start
    register unsigned long a1 asm ("a1")=start_address;//some parameter we pass so that the opensbi will put it in a1 for use to use when the hart starts
    register unsigned long a2 asm("a2")=opaque;//things we want  to pass to the ecall so that it places it in reg a1 for us to use later
    register unsigned long a6 asm("a6")=0;//in a6 we should pss the function id(fid),for hart start , its 0
    register unsigned long a7 asm("a7")=0x48534D;//extention id eid for the HSM, hart state management
    
    __asm__ volatile ("ecall"
                        :"+r"(a0),"+r"(a1)
                        :"r"(a2),"r"(a6),"r"(a7)
                        :"memory"
                        );
    return a0; 
}
void hart_main(){
    setup_trap();
    uart_puts("\nhart1 started\n");
    while(1);
}
void start_kernel(void){
    unsigned long err=sbi_hart_start_call(1,(unsigned long)hart1_entry,(unsigned long)_core_stacks_start+(2*4096));//2*4096 because tthats the top most address of the hart 1 as it grows downwards
    if(err!=0){
        uart_puts("\nhart failed to start\n");
        uart_hex(err);
    }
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
        uart_puts("\nprocess creation failed\n");
        while(1);    
    }
    process_create(user_process);
    process_create(user_process);process_create(user_process);process_create(user_process);process_create(user_process);process_create(user_process);process_create(user_process);process_create(user_process);process_create(user_process);process_create(user_process);
    created_process->status=running;//because the first process is directly being called here so i am manually setting to running
    trap_exit(&(created_process->tf));//did this first time because i dont know how to get to umode for the first time the kernel starts
    
    while(1);
}