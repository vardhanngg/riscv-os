#ifndef HELPER
#define HELPER
unsigned long read_scause(void);//defined in helper.s
void printf(unsigned long arg);
int get_pid(void);
void print_hex(unsigned long);
enum helper_functions{
    get_procid =1, //0 for getting a pid of a process
    print_hexa//1 pring hex of given input

};
#endif
