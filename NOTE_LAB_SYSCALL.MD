Xv6-reisv Execution & Boot Flow

1. Kernel/entry.S - Bootstrap the system and calculate  the stack pointer (sp) for each CPU hart.
2. kernel/start.c - Prepears system register and transitions the CPU fom Machine Mode (M-mode) to Supervisor mode (S-Mode).
3. kernel/main.c - Initializes memory allocators, page tabls, trap vector, file system, PLIC, and span the first user process vis userinit().
4. kernel/proc.h - Defines code data structures for process management (proc, trapframe, context, and cpu
5. kernael/defs.h) - Several as the central header file declaring finction prototypes ans internal interafaces across all kernel modules.
6. user/initcode.S - Executes the initial user-space bootstrap code that invokes the exec("/init") system call.
7. user/itic.c - Setup up standart file descriptor (FD 0,1,2 for conole), launches the interactive shell (sh), and reap orphaned process.

## Questions
#### Looking at the backtrace output, which function called syscall?
The syscall function was called by usertrap();
#### What is the value of p->trapframe->a7 and what does that value represent? (Hint: look at user/init.c, the first user program xv6 starts, and its compiled assembly user/init.asm.)
p->trapframe->a7 contains the value 0x10 (16 in decimal). This value represents the system call number. In xv6, system call number 16 correspond to SYS_exec. When a user program executes the ecall instructions, it places the system call number in register a7, and the kermel reads p->trapframe->a7 to determine which system call to execute.

#### What was the previous mode that the CPU was is?
The previous mode was Usermode. When the user process executed ecall instruction, the CPU trepped into the kernel ans swithed to Supervisor mode. The RISK-V hardware saved the previous privilege level int the SPP bit of the sstatus register. Since the trap originated from user space, the SPP bit os 0, indicating that the previous mode was User mode.

#### Why does the kernel crash? Hint: look at figure 3-3 in the text; is address 0 mapped in the kernel address space? Is that confirmed by the value in scause above? (See description of scause in RISC-V privileged instructions)

The kernel panic at the instruction:
```lw a3, 0zero```

Thie instruction attemps to load 32-bit integer from virtual address 0x0 into register a3. Since address zero is not mapped, the CPU raises a load page fault. The register a3 correspond to the local variable.


#### What is the name of process  that was running whe the kernel paniced& What is its process id(pid)?

The process that was runnig when the cernel paniced was - init, and its pid was 1.
