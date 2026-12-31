#ifndef SPINLOCK_H
#define SPINKLOCK_H
typedef struct  spinlock
{
    unsigned int locked;//0for free 1 for locked
}spinlock;

void acquire(spinlock* lock);
void release(spinlock*lock);
#endif  