%define SYS_WRITE 1
%define STDOUT 1
%define SYS_EXIT 60

segment .data
hello: db "Hello, World", 10
hello_size: equ $ - hello

global _start
segment .text
_start:
    ;; write
    mov rax, SYS_WRITE
    mov rdi, STDOUT
    mov rsi, hello
    mov rdx, hello_size
    syscall

    ;; exit
    mov rax, SYS_EXIT
    mov rdi, 0
    syscall

    ret
