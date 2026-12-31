#include "spinlock.h"
//__atomic_exchange_n(address, new_value, memory_order);
void acquire(spinlock* lock){
    while(__atomic_exchange_n(&lock->locked,1,__ATOMIC_ACQUIRE)!=0);
}
void release(spinlock *lock){
    __atomic_store_n(&lock->locked,0,__ATOMIC_RELEASE);
}