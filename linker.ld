OUTPUT_ARCH(riscv)
ENTRY(_start)
SECTIONS{
    /* for virt  0x80200000  ,  for the pi  0x40000000  */
    . = 0x80200000 ;
    _start = .;
    .text :{
        *(.text.boot)
        *(.text)
    }
    .rodata :{
        *(.rodata*)
    }
    .data :{
        *(.data*)
        *(.sdata*)
    }
    .bss :{
        _bss_start = . ;
        *(.bss*)
        *(.sbss*)
        _bss_end = . ;
    }

    /*for each core 4kb*/
    . = ALIGN(16);
    _core_stacks_start = .;
    . = . +(8* 0x1000);
    _core_stacks_end = .;

/*for each process 4kb*/
    . = ALIGN(16);
    _process_stacks_start = . ;
    . = . +(8* 0x1000);
    _process_stacks_end = .;

/*heap start add.*/
    . = ALIGN(16);
    _heap_start = .;

}