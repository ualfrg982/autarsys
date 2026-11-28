.section .text
.global interrupt_default_entry
.type interrupt_default_entry, @function
interrupt_default_entry:
    cli
1:
    hlt
    jmp 1b
.size interrupt_default_entry, .-interrupt_default_entry

.global keyboard_irq1_entry
.type keyboard_irq1_entry, @function
keyboard_irq1_entry:
    /* Preserve all integer registers; C is compiled without SIMD/MMX. */
    pushq %rax
    pushq %rcx
    pushq %rdx
    pushq %rbx
    pushq %rbp
    pushq %rsi
    pushq %rdi
    pushq %r8
    pushq %r9
    pushq %r10
    pushq %r11
    pushq %r12
    pushq %r13
    pushq %r14
    pushq %r15

    movq %rsp, %r12
    andq $-16, %rsp
    cld
    call keyboard_irq1_handler
    movq %r12, %rsp

    popq %r15
    popq %r14
    popq %r13
    popq %r12
    popq %r11
    popq %r10
    popq %r9
    popq %r8
    popq %rdi
    popq %rsi
    popq %rbp
    popq %rbx
    popq %rdx
    popq %rcx
    popq %rax
    iretq
.size keyboard_irq1_entry, .-keyboard_irq1_entry

.section .note.GNU-stack,"",@progbits
