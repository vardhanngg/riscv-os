#ifndef TRAP_H
#define TRAP_H
#include "proc.h"

void setup_trap(void);
trapframe* trap_handler(trapframe* tf);
void trap_exit(struct trapframe*);

#endif TRAP_H