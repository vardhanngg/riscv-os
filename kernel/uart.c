#include "uart.h"
#include "spinlock.h"
spinlock uart_lock;
#define UART_BASE 0x10000000UL  //this is the base address for the virtual machine:virt
#define UART_RBR ((volatile unsigned char *)(UART_BASE+0x0)) //receive buffer register for receiving a char from the uart
#define UART_THR ((volatile unsigned char*)(UART_BASE+0x0))//sned a char to the uart
#define UART_LSR ((volatile unsigned char *)(UART_BASE+0x5))//to chek the status of uart

//below is for the orange pi
/*
#define UART_BASE 0xD4017000UL
#define UART_RBR ((volatile unsigned int *)(UART_BASE + 0x00))
#define UART_THR ((volatile unsigned int *)(UART_BASE + 0x00))
#define UART_LSR ((volatile unsigned int *)(UART_BASE + 0x14))
*/
#define LSR_DR 1  //to check read starus //data ready
#define LSR_TDRQ (1<<5)//transmitter data register queue,to check transmit status

char uart_getc(void){
    while(!((*UART_LSR) & LSR_DR)); //whielthe data receive bit is 0
    char c=*UART_RBR;// take a char from the uart
    if(c=='\r') //because the uart sends \r instead of \n for enter
        return '\n';
    return c;
}
void uart_putc(char c){ //send a character to the uart
    acquire(&uart_lock);
    if(c=='\n')
        while(!((*UART_LSR)&LSR_TDRQ));
            *UART_THR='\r';
    while(!((*UART_LSR)&LSR_TDRQ));
    *UART_THR=c;
    release(&uart_lock);
}
void uart_puts(const char* s){  //send a string to uart
    for(int i=0;s[i]!='\0';i=i+1){
        uart_putc(s[i]);
    }
}
void uart_puts_hex(const char *s, unsigned long value){
    uart_puts(s);
    uart_hex(value);
    uart_puts("\n");
}
void uart_hex(unsigned long h) {    //this is to print from
    uart_puts("0x");
    unsigned long n;
    for (int c = 60; c >= 0; c -= 4) {
        n = (h >> c) & 0xf;
        n += n > 9 ? 0x57 : '0';
        uart_putc(n);
    }
}


