#include "user_proc.h"
void user_process(void){
    __asm__ volatile("ecall");
    while(1);
}