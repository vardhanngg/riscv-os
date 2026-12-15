#include "user_proc.h"
void user_process(void){
    
    __asm__ volatile("ecall":"+r"(a0));
    int pid=get_pid();
    while(1);
}