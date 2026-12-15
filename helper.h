#ifndef HELPER
#define HELPER
unsigned long read_scause(void);
void printf(unsigned long arg);
int get_pid(void);
enum helper_functions{
    get_pid
};
#endif
