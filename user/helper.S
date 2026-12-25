.global read_scause
read_scause:
    csrr a0,scause
    ret
