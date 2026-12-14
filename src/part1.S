/* part1: variant 6, modifier C, Linux x86-64, GNU as */
.section .data
.globl input; .type input,@object; input: .word 1,2,3,4,5,6,7,8,9,10; .size input,.-input
.globl res_base; .type res_base,@object; res_base: .byte 0; .size res_base,1
.globl res_mod; .type res_mod,@object; res_mod: .byte 0; .size res_mod,1
.globl ok; .type ok,@object; ok: .byte 0; .size ok,1
.globl mismatches; .type mismatches,@object; .p2align 3; mismatches: .quad 0; .size mismatches,8
.globl seed; .type seed,@object; seed: .long 0x12345678; .size seed,4
.text
.globl solve_base; .type solve_base,@function
solve_base:
    xor %eax,%eax
    xor %edx,%edx
    mov $10,%ecx
    lea input(%rip),%rsi
1:  testw $1,(%rsi)
    jnz 2f
    inc %eax
    jmp 3f
2:  inc %edx
3:  add $2,%rsi
    loop 1b
    cmp %edx,%eax
    sete %al
    movzbl %al,%eax
    ret
.size solve_base,.-solve_base
.globl solve_mod; .type solve_mod,@function
solve_mod:
    lea input+20(%rip),%rax
    push %rax
    lea input(%rip),%rsi
    xor %eax,%eax
    xor %edx,%edx
1:  testw $1,(%rsi)
    jnz 2f
    inc %eax
    jmp 3f
2:  inc %edx
3:  add $2,%rsi
    cmp (%rsp),%rsi
    jne 1b
    add $8,%rsp
    cmp %edx,%eax
    sete %al
    movzbl %al,%eax
    ret
.size solve_mod,.-solve_mod
next_rand:
    mov seed(%rip),%eax
    mov %eax,%edx
    shl $13,%edx
    xor %edx,%eax
    mov %eax,%edx
    shr $17,%edx
    xor %edx,%eax
    mov %eax,%edx
    shl $5,%edx
    xor %edx,%eax
    mov %eax,seed(%rip)
    ret
fill:
    lea input(%rip),%rdi
    mov $10,%ecx
1:  call next_rand
    mov %ax,(%rdi)
    add $2,%rdi
    loop 1b
    ret
check:
    call solve_base
    mov %al,res_base(%rip)
    call solve_mod
    mov %al,res_mod(%rip)
    movzbl res_base(%rip),%eax
    cmpb res_mod(%rip),%al
    sete %al
    mov %al,ok(%rip)
    ret
selfcheck:
    movq $0,mismatches(%rip)
    cmpl $0,seed(%rip)
    jne 1f
    movl $1,seed(%rip)
1:  mov $1000000,%ebx
2:  call fill
    call check
    cmpb $0,ok(%rip)
    jne 3f
    incq mismatches(%rip)
3:  dec %ebx
    jnz 2b
    ret
.globl _start
_start:
#ifdef SELFCHECK
    call selfcheck
    cmpq $0,mismatches(%rip)
    sete %al
    mov %al,ok(%rip)
#else
    call check
#endif
    movzbl ok(%rip),%edi
    xor $1,%edi
.globl done
done:
    mov $60,%eax
    syscall
.section .note.GNU-stack,"",@progbits
