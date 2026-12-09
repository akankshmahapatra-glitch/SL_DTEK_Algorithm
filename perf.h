

void clear_counters(void) {
    asm volatile ("csrw mcycle, x0");          
    asm volatile ("csrw minstret, x0");
    asm volatile ("csrw mhpmcounter3, x0");
    asm volatile ("csrw mhpmcounter4, x0");
    asm volatile ("csrw mhpmcounter5, x0");
    asm volatile ("csrw mhpmcounter6, x0");
    asm volatile ("csrw mhpmcounter7, x0");
    asm volatile ("csrw mhpmcounter8, x0");
    asm volatile ("csrw mhpmcounter9, x0");
}

void read_counters(void) {
    unsigned int v[9];
    asm volatile ("csrr %0, mcycle"       : "=r"(v[0]));
    asm volatile ("csrr %0, minstret"     : "=r"(v[1]));
    asm volatile ("csrr %0, mhpmcounter3" : "=r"(v[2]));
    asm volatile ("csrr %0, mhpmcounter4" : "=r"(v[3]));
    asm volatile ("csrr %0, mhpmcounter5" : "=r"(v[4]));
    asm volatile ("csrr %0, mhpmcounter6" : "=r"(v[5]));
    asm volatile ("csrr %0, mhpmcounter7" : "=r"(v[6]));
    asm volatile ("csrr %0, mhpmcounter8" : "=r"(v[7]));
    asm volatile ("csrr %0, mhpmcounter9" : "=r"(v[8]));

    char *names[9] = {"cycles", "instr", "hpm3", "hpm4", "hpm5",
                      "hpm6", "hpm7", "hpm8", "hpm9"};
    for (int i = 0; i < 9; i++) {
        print(names[i]); print(": "); print_dec(v[i]); printc('\n');
    }
}