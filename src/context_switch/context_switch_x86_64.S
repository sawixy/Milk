.text
.global save_context, switch_context

save_context:
    mov %rsp, 0(%rdi)
    mov %rbp, 8(%rdi)
    mov %rax, 16(%rdi)
    mov %rbx, 24(%rdi)
    mov %rcx, 32(%rdi)
    mov %rdx, 40(%rdi)
    mov %rsi, 48(%rdi)
    mov %rdi, %rax
    mov 0(%rsp), %rdi
    mov %rdi, 56(%rax)
    mov %rax, %rdi
    mov %r8,  64(%rdi)
    mov %r9,  72(%rdi)
    mov %r10, 80(%rdi)
    mov %r11, 88(%rdi)
    mov %r12, 96(%rdi)
    mov %r13, 104(%rdi)
    mov %r14, 112(%rdi)
    mov %r15, 120(%rdi)
    
    lea .after_rip(%rip), %rax
    mov %rax, 128(%rdi)
.after_rip:
    ret

switch_context:
    mov 120(%rdi), %r15
    mov 112(%rdi), %r14
    mov 104(%rdi), %r13
    mov 96(%rdi), %r12
    mov 88(%rdi), %r11
    mov 80(%rdi), %r10
    mov 72(%rdi), %r9
    mov 64(%rdi), %r8
    mov 48(%rdi), %rsi
    mov 40(%rdi), %rdx
    mov 32(%rdi), %rcx
    mov 24(%rdi), %rbx
    mov 16(%rdi), %rax
    mov 8(%rdi), %rbp

    mov (%rdi), %rsp
    #mov 56(%rdi), %rdi
    jmp *128(%rdi)
