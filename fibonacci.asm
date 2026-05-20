extern GetStdHandle
extern WriteConsoleA
extern ReadConsoleA
extern ExitProcess

global _start

section .data

STD_INPUT_HANDLE equ -10
STD_OUTPUT_HANDLE equ -11

BUFFER_SIZE equ 100
buffer_for_input   times BUFFER_SIZE db 0
buffer_for_output  times BUFFER_SIZE db 0
buffer_for_out_end equ $
read               times BUFFER_SIZE db 0

section .text
_start:
call MAIN
xor rcx, rcx
call ExitProcess

OUT_FUNCTION:
        mov r8, 1                   ; count of characters in number
        push rdi
        push rbx
        mov rdi, buffer_for_out_end     ; curr position in buffer_for_output

        xor rbx, rbx
        xchg rbx, rdx

        test rax, rax
        js .signed_num
        push 1                      ; signed
        jmp .write_one_dec_num_to_num_buffer

    .signed_num:
        ;mov [rdi], '-'
        ;dec rdi
        ;inc r8
        push -1                     ; not signed

        not rax
        inc rax                     ; abs of signed num

    .write_one_dec_num_to_num_buffer:
        mov rcx, 10
        div rcx                     ; rax = rax / 10, rdx = rax % 10

        add dl, '0'
        mov [rdi], dl

        inc r8
        dec rdi

        xor rdx, rdx
        cmp eax, 0
        jne .write_one_dec_num_to_num_buffer

        pop rdx
        cmp rdx, -1                 ; checking if num were signed
        jne .not_signed_num
        mov [rdi], '-'
        dec rdi
        inc r8

        .not_signed_num:
        mov [rdi], '|'
        mov r9, rdi                            ; curr position of num start in buffer
        pop rdi
        pop rbx

        push rax
        push rdx
        push r9
        xor r9, r9

        mov rcx, STD_OUTPUT_HANDLE           ; STD_OUTPUT_HANDLE = -11
        call GetStdHandle                    ; stdout = rax = GetStdHandle (STD_OUTPUT_HANDLE = -11) 
        mov rcx, rax                         ; rcx = stdout

        xor r9, r9                           ; address to write num of printed = 0
        pop rdx
        call WriteConsoleA

        pop rdx
        pop rax

        ret


IN_FUNCTION:
        mov rcx, STD_INPUT_HANDLE           ; STD_OUTPUT_HANDLE = -11
        call GetStdHandle       ; stdout = rax = GetStdHandle (STD_OUTPUT_HANDLE = -11)
        mov rcx, rax            ; rcx = stdout

        xor rax, rax

        call READ_SYMBOL
        cmp dl, '-'
        jz .signed_num
        push 1
        cmp dl, '0'
        jb .stop_reading_symbols
        cmp dl, '9'
        ja .stop_reading_symbols
        sub dl, '0'
        mov al, dl
        jmp .read_one_symbol
    .signed_num:
        push -1
        
    .read_one_symbol:
        call READ_SYMBOL        

        cmp dl, '0'
        jb .stop_reading_symbols
        cmp dl, '9'
        ja .stop_reading_symbols

        xor r8, r8
        mov r8b, 10d
        mul r8b
        sub dl, '0'
        add rax, rdx

        jmp .read_one_symbol

    .stop_reading_symbols:
        call READ_SYMBOL              ; skipping \r
        ;call OUT_FUNCTION
        ;mov rax, 5
        ;call OUT_FUNCTION
        pop rdx
        mul rdx
        ret

READ_SYMBOL:
        mov rdx, buffer_for_input
        mov r8, 1               ; reading one symbol only 
        mov r9, read               ; NULL for CONSOLE_READCONSOLE_CONTROL (needed for ansi)
        push rax
        push rcx
        push 0

        call ReadConsoleA

        add rsp, 8             ; pop 0 
        pop rcx
        pop rax

        mov rdx, buffer_for_input
        movzx rdx, byte [rdx]
        
        ret


; starting new function

MAIN:
push rbp
mov rbp, rsp
mov rax, 0 ;pushing number
push rax ; printing equalization
call IN_FUNCTION ; printing IN
mov [rbp + -8], rax ; moving rax in var y



;starting function call
mov rax, [rbp + -8] ; moving var y in rax


;printing param num 1

push rax
call FIBONACCI ;Calling function
add rsp, 8*1
call OUT_FUNCTION
mov rsp, rbp
pop rbp
ret


; starting new function

FIBONACCI:
push rbp
mov rbp, rsp


;starting IF
mov rax, [rbp + 16] ; moving var x in rax
push rax ;first param of comparison
mov rax, 2 ;pushing number
pop rbx
cmp rbx, rax
jg end_if_0
; jmping to end of of if
mov rax, 1 ;pushing number
mov rsp, rbp
pop rbp
ret
end_if_0:

;end of IF




;starting function call
mov rax, [rbp + 16] ; moving var x in rax
push rax ;pushing first arg of binary operation Ã»Õ”—
mov rax, 2 ;pushing number
pop rbx ;poping first arg of binary operation
xchg rbx, rax
sub rax, rbx; printing operation


;printing param num 1

push rax
call FIBONACCI ;Calling function
add rsp, 8*1
push rax ;pushing first arg of binary operation œÀﬁ—



;starting function call
mov rax, [rbp + 16] ; moving var x in rax
push rax ;pushing first arg of binary operation Ã»Õ”—
mov rax, 1 ;pushing number
pop rbx ;poping first arg of binary operation
xchg rbx, rax
sub rax, rbx; printing operation


;printing param num 1

push rax
call FIBONACCI ;Calling function
add rsp, 8*1
pop rbx ;poping first arg of binary operation
xchg rbx, rax
add rax, rbx; printing operation
mov rsp, rbp
pop rbp
ret
mov rsp, rbp
pop rbp
ret
hlt