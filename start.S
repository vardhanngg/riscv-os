.section ".text.boot"  
.global _start
_start:
    la t0,_bss_start
    la t1,_bss_end
    ble t1,t0,bss_cleared
clear_bss:
    sb zero,0(t0)
    addi t0,t0,1
    blt t0,t1,clear_bss 
bss_cleared:     /*this is for assigning 4kb each to each core before starting the kernel*/
    li t0,1          /**/
    slli t0,t0,12   /*make 4096*/
    addi t1,a0,1    /*add 1 to the core id, because stack grows downward an*/
    la t2,_core_stacks_start
    mul t0,t1,t0
    add sp,t0,t2
    tail start_kernel
    