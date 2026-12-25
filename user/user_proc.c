#include "user_proc.h"
#include "helper.h"
#include "uart.h"
void user_process(void){
    //register unsigned long a0,a7;
    //a0=
    //__asm__ volatile("ecall":"+r"(a0));
    int pid=get_pid();
    //uart_puts("\nhi im in userproc\n");//proves that we can access the uart base address uding umode
    //__asm__ volatile ("ecall");
    print_hex(pid);
    //process_complete();
    //while(1);
}
