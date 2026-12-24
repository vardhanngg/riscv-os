#include "user_proc.h"
#include "helper.h"
void user_process(void){
    //register unsigned long a0,a7;
    //a0=
    //__asm__ volatile("ecall":"+r"(a0));
    int pid=get_pid();
    //__asm__ volatile ("ecall");
    print_hex(pid);
    //process_complete();
    //while(1);
}
