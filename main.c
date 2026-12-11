#include "uart.h"
#include "proc.h"
extern char _core_stacks_start[];
extern char _core_stacks_end[];
extern char _process_stacks_start[];
extern char _process_stacks_end[];
extern char _heap_start[];


void start_kernel(void){
    uart_puts("Hello, kernel World!\n");
    uart_puts("Core stack starts at ");
    uart_hex((unsigned long )_core_stacks_start);
    process_init();
    while(1);
}