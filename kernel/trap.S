.section .text
.global trap_entry
.align 2 /*so that the addresses are powers of 2^2 ie 4*/

trap_entry:

/*swapping sp and sscratch values*/
/*in the sscratch we have the address of the curr. processes tf , so that will be used to save all the registers before handling the trap*/
    csrrw sp,sscratch,sp

/* Save all general-purpose registers into trapframe */
    sd gp,    0(sp)
    sd tp,    8(sp)
    sd ra,   16(sp)

    sd t0,   32(sp)
    sd t1,   40(sp)
    sd t2,   48(sp)
    sd t3,   56(sp)
    sd t4,   64(sp)
    sd t5,   72(sp)
    sd t6,   80(sp)

    sd s0,   88(sp)
    sd s1,   96(sp)
    sd s2,  104(sp)
    sd s3,  112(sp)
    sd s4,  120(sp)
    sd s5,  128(sp)
    sd s6,  136(sp)
    sd s7,  144(sp)
    sd s8,  152(sp)
    sd s9,  160(sp)
    sd s10, 168(sp)
    sd s11, 176(sp)

    sd a0,  184(sp)
    sd a1,  192(sp)
    sd a2,  200(sp)
    sd a3,  208(sp)
    sd a4,  216(sp)
    sd a5,  224(sp)
    sd a6,  232(sp)
    sd a7,  240(sp)
/*now we finally save the offsset 24 which is the sp*/
    csrr t0,sscratch
    sd t0,24(sp)
/*save sepc*/
    csrr t0,sepc
    sd t0,248(sp)
/*save sstatus*/
    csrr t0,sstatus
    sd t0,256(sp)
/*load the hartid which is in offset 264 into the tp, also tp is anyways saved to memory at offset 8 so no issues*/
    ld tp,264(sp)
/*save sp (curr process's tf) into a0 to call trap handler*/
    mv a0,sp 
    /*now to switch the stack back to core 0s stack for now */
    /*each cores top is at (core_st_addr )+ (coreid +1)x 4096*/
    la t0,_core_stacks_start
    addi t1,tp,1
 
    li t2,4096
    mul t2,t2,t1
    add sp,t0,t2
    
    call trap_handler

.global trap_exit
trap_exit:
    /*get back all the register values of the paused process into the actual registers*/
    csrw sscratch,a0  
    /*y?we r saving the the address of trapframe of the process thats going to run next after exiting into the umode.
    this helps us use this a0 ,i.e. the address of the tf of the curr process during the trap_entry*/
    

    /* Restore sepc and sstatus CSRs */
    ld t0, 248(a0)/*loading sepc*/
    csrw sepc, t0

    ld t0, 256(a0)
    csrw sstatus, t0

    /* Restore general-purpose registers */
    ld gp,    0(a0)
    ld tp,    8(a0)
    ld ra,   16(a0)
    ld sp,   24(a0)

    ld t0,   32(a0)
    ld t1,   40(a0)
    ld t2,   48(a0)
    ld t3,   56(a0)
    ld t4,   64(a0)
    ld t5,   72(a0)
    ld t6,   80(a0)

    ld s0,   88(a0)
    ld s1,   96(a0)
    ld s2,  104(a0)
    ld s3,  112(a0)
    ld s4,  120(a0)
    ld s5,  128(a0)
    ld s6,  136(a0)
    ld s7,  144(a0)
    ld s8,  152(a0)
    ld s9,  160(a0)
    ld s10, 168(a0)
    ld s11, 176(a0)

    ld a1,  192(a0)
    ld a2,  200(a0)
    ld a3,  208(a0)
    ld a4,  216(a0)
    ld a5,  224(a0)
    ld a6,  232(a0)
    ld a7,  240(a0)
    ld a0, 184(a0)

    /*return to umode*/
    sret
.global setup_trap

setup_trap: /*make stvec point to the trapentry*/
    la t0,trap_entry
    csrw stvec,t0
    ret
    

