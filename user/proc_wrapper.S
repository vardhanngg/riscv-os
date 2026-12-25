.global proc_wrapper
proc_wrapper:
    jalr ra,0(a0)  /*jump to the user process*/
    j process_complete
    j wait_here

wait_here:
    j wait_here
    