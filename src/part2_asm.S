/* part2: variant 6, max |x| in 2D int32 array, Linux x86-64, GNU as */
.text
.globl lab_absmax_asm
.type lab_absmax_asm,@function
lab_absmax_asm:
    push %rbx
    push %rbp
    push %r12
    push %r13
    push %r14
    push %r15
    mov %rdi,%r8          /* скрытый указатель на результат */
    mov %rcx,%r9          /* cols */
    mov %rdx,%r10         /* rows */
    test %r10,%r10
    jz .Lempty
    test %r9,%r9
    jz .Lempty
    test %rsi,%rsi
    jz .Lbad
    mov %r10,%rax
    mul %r9               /* rows * cols, проверка переполнения */
    test %rdx,%rdx
    jnz .Lover
    xor %r12d,%r12d       /* лучший модуль */
    xor %r13d,%r13d       /* лучшее значение */
    xor %r14d,%r14d       /* лучшая строка */
    xor %r15d,%r15d       /* лучший столбец */
    xor %ebx,%ebx         /* текущая строка */
    xor %ebp,%ebp         /* текущий столбец */
.Lrow:
.Lcol:
    mov (%rsi),%r11d
    mov %r11d,%eax
    mov %eax,%edx
    sar $31,%edx          /* маска знака */
    xor %edx,%eax
    sub %edx,%eax         /* |x| как uint32 */
    cmp %r12d,%eax
    jbe .Lnext            /* при равенстве остаётся первый */
    mov %eax,%r12d
    mov %r11d,%r13d
    mov %rbx,%r14
    mov %rbp,%r15
.Lnext:
    add $4,%rsi
    inc %rbp
    cmp %r9,%rbp
    jb .Lcol
    xor %ebp,%ebp
    inc %rbx
    cmp %r10,%rbx
    jb .Lrow
    mov %r13d,(%r8)
    movl $0,4(%r8)
    mov %r14,8(%r8)
    mov %r15,16(%r8)
    mov %r8,%rax
    jmp .Ldone
.Lempty:
    movl $0,(%r8)
    movl $-2,4(%r8)
    movq $0,8(%r8)
    movq $0,16(%r8)
    mov %r8,%rax
    jmp .Ldone
.Lbad:
    movl $0,(%r8)
    movl $-1,4(%r8)
    movq $0,8(%r8)
    movq $0,16(%r8)
    mov %r8,%rax
    jmp .Ldone
.Lover:
    movl $0,(%r8)
    movl $-3,4(%r8)
    movq $0,8(%r8)
    movq $0,16(%r8)
    mov %r8,%rax
.Ldone:
    pop %r15
    pop %r14
    pop %r13
    pop %r12
    pop %rbp
    pop %rbx
    ret
.size lab_absmax_asm,.-lab_absmax_asm
.section .note.GNU-stack,"",@progbits
