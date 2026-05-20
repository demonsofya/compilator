extern GetStdHandle
extern WriteConsoleA
extern ReadConsoleA
extern ExitProcess

extern SQRT
extern OUT_FUNCTION
extern IN_FUNCTION

global _start


section .data
STD_INPUT_HANDLE equ -10
STD_OUTPUT_HANDLE equ -11

BUFFER_SIZE equ 100
buffer_for_input   times BUFFER_SIZE db 0
buffer_for_output  times BUFFER_SIZE db 0

section .text
_start:
call MAIN
xor rcx, rcx
call ExitProcess




; starting new function

MAIN:
push rbp
mov rbp, rsp
mov rax, 0 ;pushing number
push rax ; printing equalization
mov rax, 0 ;pushing number
push rax ; printing equalization
mov rax, 0 ;pushing number
push rax ; printing equalization
call IN_FUNCTION ; printing IN
mov [rbp + -8], rax ; moving rax in var x
call IN_FUNCTION ; printing IN
mov [rbp + -16], rax ; moving rax in var y
call IN_FUNCTION ; printing IN
mov [rbp + -24], rax ; moving rax in var z


;starting IF
mov rax, [rbp + -8] ; moving var x in rax
push rax ;first param of comparison
mov rax, 0 ;pushing number
pop rbx
cmp rbx, rax
jne end_if_0
; jmping to end of of if


;starting IF
mov rax, [rbp + -16] ; moving var y in rax
push rax ;first param of comparison
mov rax, 0 ;pushing number
pop rbx
cmp rbx, rax
jne end_if_1
; jmping to end of of if

;starting IF-ELSE


;starting IF
mov rax, [rbp + -24] ; moving var z in rax
push rax ;first param of comparison
mov rax, 0 ;pushing number
pop rbx
cmp rbx, rax
jne end_if_2
; jmping to end of of if
mov rax, 0 ;pushing number
call OUT_FUNCTION
mov rax, 1 ;pushing number
mov rsp, rbp
pop rbp
ret
end_if_2:

;end of IF

jmp end_if_else_1
end_if_1:
mov rax, -1 ;pushing number
push rax ;pushing first arg of division
mov rax, [rbp + -24] ; moving var z in rax
pop rbx  ;poping first arg of division
xchg rbx, rax
xor rdx, rdx
test rax, rax
jns not_signed_mul_div_0
not rax
inc rax
test rbx, rbx
js signed_second_and_first_mul_div_operator_0
mul rbx
dec rax
not rax
jmp end_mul_div_0
signed_second_and_first_mul_div_operator_0:
not rbx
inc rbx
mul rbx
jmp end_mul_div_0
not_signed_mul_div_0:
test rbx, rbx
js signed_only_second_div_mul_operator_0
mul rbx
jmp end_mul_div_0
signed_only_second_div_mul_operator_0:
not rbx
inc rbx
mul rbx
dec rax
not rax
end_mul_div_0:
push rax ;pushing first arg of division
mov rax, [rbp + -16] ; moving var y in rax
pop rbx  ;poping first arg of division
xchg rbx, rax
xor rdx, rdx
test rax, rax
jns not_signed_mul_div_1
not rax
inc rax
test rbx, rbx
js signed_second_and_first_mul_div_operator_1
div rbx
dec rax
not rax
jmp end_mul_div_1
signed_second_and_first_mul_div_operator_1:
not rbx
inc rbx
div rbx
jmp end_mul_div_1
not_signed_mul_div_1:
test rbx, rbx
js signed_only_second_div_mul_operator_1
div rbx
jmp end_mul_div_1
signed_only_second_div_mul_operator_1:
not rbx
inc rbx
div rbx
dec rax
not rax
end_mul_div_1:
call OUT_FUNCTION
mov rax, 1 ;pushing number
mov rsp, rbp
pop rbp
ret
end_if_else_1:

;end of IF-ELSE

end_if_0:

;end of IF

mov rax, [rbp + -16] ; moving var y in rax
push rax ;pushing first arg of division
mov rax, [rbp + -16] ; moving var y in rax
pop rbx  ;poping first arg of division
xchg rbx, rax
xor rdx, rdx
test rax, rax
jns not_signed_mul_div_2
not rax
inc rax
test rbx, rbx
js signed_second_and_first_mul_div_operator_2
mul rbx
dec rax
not rax
jmp end_mul_div_2
signed_second_and_first_mul_div_operator_2:
not rbx
inc rbx
mul rbx
jmp end_mul_div_2
not_signed_mul_div_2:
test rbx, rbx
js signed_only_second_div_mul_operator_2
mul rbx
jmp end_mul_div_2
signed_only_second_div_mul_operator_2:
not rbx
inc rbx
mul rbx
dec rax
not rax
end_mul_div_2:
push rax ;pushing first arg of binary operation Ã»Õ”—
mov rax, 4 ;pushing number
push rax ;pushing first arg of division
mov rax, [rbp + -8] ; moving var x in rax
pop rbx  ;poping first arg of division
xchg rbx, rax
xor rdx, rdx
test rax, rax
jns not_signed_mul_div_3
not rax
inc rax
test rbx, rbx
js signed_second_and_first_mul_div_operator_3
mul rbx
dec rax
not rax
jmp end_mul_div_3
signed_second_and_first_mul_div_operator_3:
not rbx
inc rbx
mul rbx
jmp end_mul_div_3
not_signed_mul_div_3:
test rbx, rbx
js signed_only_second_div_mul_operator_3
mul rbx
jmp end_mul_div_3
signed_only_second_div_mul_operator_3:
not rbx
inc rbx
mul rbx
dec rax
not rax
end_mul_div_3:
push rax ;pushing first arg of division
mov rax, [rbp + -24] ; moving var z in rax
pop rbx  ;poping first arg of division
xchg rbx, rax
xor rdx, rdx
test rax, rax
jns not_signed_mul_div_4
not rax
inc rax
test rbx, rbx
js signed_second_and_first_mul_div_operator_4
mul rbx
dec rax
not rax
jmp end_mul_div_4
signed_second_and_first_mul_div_operator_4:
not rbx
inc rbx
mul rbx
jmp end_mul_div_4
not_signed_mul_div_4:
test rbx, rbx
js signed_only_second_div_mul_operator_4
mul rbx
jmp end_mul_div_4
signed_only_second_div_mul_operator_4:
not rbx
inc rbx
mul rbx
dec rax
not rax
end_mul_div_4:
pop rbx ;poping first arg of binary operation
xchg rbx, rax
sub rax, rbx; printing operation
push rax ; printing equalization


;starting IF
mov rax, [rbp + -32] ; moving var d in rax
push rax ;first param of comparison
mov rax, 0 ;pushing number
pop rbx
cmp rbx, rax
jge end_if_3
; jmping to end of of if
mov rax, 451 ;pushing number
call OUT_FUNCTION
mov rax, 1 ;pushing number
mov rsp, rbp
pop rbp
ret
end_if_3:

;end of IF



;starting IF
mov rax, [rbp + -32] ; moving var d in rax
push rax ;first param of comparison
mov rax, 0 ;pushing number
pop rbx
cmp rbx, rax
jne end_if_4
; jmping to end of of if
mov rax, -1 ;pushing number
push rax ;pushing first arg of division
mov rax, [rbp + -16] ; moving var y in rax
pop rbx  ;poping first arg of division
xchg rbx, rax
xor rdx, rdx
test rax, rax
jns not_signed_mul_div_5
not rax
inc rax
test rbx, rbx
js signed_second_and_first_mul_div_operator_5
mul rbx
dec rax
not rax
jmp end_mul_div_5
signed_second_and_first_mul_div_operator_5:
not rbx
inc rbx
mul rbx
jmp end_mul_div_5
not_signed_mul_div_5:
test rbx, rbx
js signed_only_second_div_mul_operator_5
mul rbx
jmp end_mul_div_5
signed_only_second_div_mul_operator_5:
not rbx
inc rbx
mul rbx
dec rax
not rax
end_mul_div_5:
push rax ;pushing first arg of binary operation œÀﬁ—
mov rax, [rbp + -32] ; moving var d in rax
call SQRT ; counting square root
pop rbx ;poping first arg of binary operation
xchg rbx, rax
add rax, rbx; printing operation
push rax ;pushing first arg of division
mov rax, [rbp + -8] ; moving var x in rax
pop rbx  ;poping first arg of division
xchg rbx, rax
xor rdx, rdx
test rax, rax
jns not_signed_mul_div_6
not rax
inc rax
test rbx, rbx
js signed_second_and_first_mul_div_operator_6
div rbx
dec rax
not rax
jmp end_mul_div_6
signed_second_and_first_mul_div_operator_6:
not rbx
inc rbx
div rbx
jmp end_mul_div_6
not_signed_mul_div_6:
test rbx, rbx
js signed_only_second_div_mul_operator_6
div rbx
jmp end_mul_div_6
signed_only_second_div_mul_operator_6:
not rbx
inc rbx
div rbx
dec rax
not rax
end_mul_div_6:
push rax ;pushing first arg of division
mov rax, 2 ;pushing number
pop rbx  ;poping first arg of division
xchg rbx, rax
xor rdx, rdx
test rax, rax
jns not_signed_mul_div_7
not rax
inc rax
test rbx, rbx
js signed_second_and_first_mul_div_operator_7
div rbx
dec rax
not rax
jmp end_mul_div_7
signed_second_and_first_mul_div_operator_7:
not rbx
inc rbx
div rbx
jmp end_mul_div_7
not_signed_mul_div_7:
test rbx, rbx
js signed_only_second_div_mul_operator_7
div rbx
jmp end_mul_div_7
signed_only_second_div_mul_operator_7:
not rbx
inc rbx
div rbx
dec rax
not rax
end_mul_div_7:
call OUT_FUNCTION
mov rax, 1 ;pushing number
mov rsp, rbp
pop rbp
ret
end_if_4:

;end of IF

mov rax, -1 ;pushing number
push rax ;pushing first arg of division
mov rax, [rbp + -16] ; moving var y in rax
pop rbx  ;poping first arg of division
xchg rbx, rax
xor rdx, rdx
test rax, rax
jns not_signed_mul_div_8
not rax
inc rax
test rbx, rbx
js signed_second_and_first_mul_div_operator_8
mul rbx
dec rax
not rax
jmp end_mul_div_8
signed_second_and_first_mul_div_operator_8:
not rbx
inc rbx
mul rbx
jmp end_mul_div_8
not_signed_mul_div_8:
test rbx, rbx
js signed_only_second_div_mul_operator_8
mul rbx
jmp end_mul_div_8
signed_only_second_div_mul_operator_8:
not rbx
inc rbx
mul rbx
dec rax
not rax
end_mul_div_8:
push rax ;pushing first arg of binary operation œÀﬁ—
mov rax, [rbp + -32] ; moving var d in rax
call SQRT ; counting square root
pop rbx ;poping first arg of binary operation
xchg rbx, rax
add rax, rbx; printing operation
push rax ;pushing first arg of division
mov rax, [rbp + -8] ; moving var x in rax
pop rbx  ;poping first arg of division
xchg rbx, rax
xor rdx, rdx
test rax, rax
jns not_signed_mul_div_9
not rax
inc rax
test rbx, rbx
js signed_second_and_first_mul_div_operator_9
div rbx
dec rax
not rax
jmp end_mul_div_9
signed_second_and_first_mul_div_operator_9:
not rbx
inc rbx
div rbx
jmp end_mul_div_9
not_signed_mul_div_9:
test rbx, rbx
js signed_only_second_div_mul_operator_9
div rbx
jmp end_mul_div_9
signed_only_second_div_mul_operator_9:
not rbx
inc rbx
div rbx
dec rax
not rax
end_mul_div_9:
push rax ;pushing first arg of division
mov rax, 2 ;pushing number
pop rbx  ;poping first arg of division
xchg rbx, rax
xor rdx, rdx
test rax, rax
jns not_signed_mul_div_10
not rax
inc rax
test rbx, rbx
js signed_second_and_first_mul_div_operator_10
div rbx
dec rax
not rax
jmp end_mul_div_10
signed_second_and_first_mul_div_operator_10:
not rbx
inc rbx
div rbx
jmp end_mul_div_10
not_signed_mul_div_10:
test rbx, rbx
js signed_only_second_div_mul_operator_10
div rbx
jmp end_mul_div_10
signed_only_second_div_mul_operator_10:
not rbx
inc rbx
div rbx
dec rax
not rax
end_mul_div_10:
call OUT_FUNCTION
mov rax, -1 ;pushing number
push rax ;pushing first arg of division
mov rax, [rbp + -16] ; moving var y in rax
pop rbx  ;poping first arg of division
xchg rbx, rax
xor rdx, rdx
test rax, rax
jns not_signed_mul_div_11
not rax
inc rax
test rbx, rbx
js signed_second_and_first_mul_div_operator_11
mul rbx
dec rax
not rax
jmp end_mul_div_11
signed_second_and_first_mul_div_operator_11:
not rbx
inc rbx
mul rbx
jmp end_mul_div_11
not_signed_mul_div_11:
test rbx, rbx
js signed_only_second_div_mul_operator_11
mul rbx
jmp end_mul_div_11
signed_only_second_div_mul_operator_11:
not rbx
inc rbx
mul rbx
dec rax
not rax
end_mul_div_11:
push rax ;pushing first arg of binary operation Ã»Õ”—
mov rax, [rbp + -32] ; moving var d in rax
call SQRT ; counting square root
pop rbx ;poping first arg of binary operation
xchg rbx, rax
sub rax, rbx; printing operation
push rax ;pushing first arg of division
mov rax, [rbp + -8] ; moving var x in rax
pop rbx  ;poping first arg of division
xchg rbx, rax
xor rdx, rdx
test rax, rax
jns not_signed_mul_div_12
not rax
inc rax
test rbx, rbx
js signed_second_and_first_mul_div_operator_12
div rbx
dec rax
not rax
jmp end_mul_div_12
signed_second_and_first_mul_div_operator_12:
not rbx
inc rbx
div rbx
jmp end_mul_div_12
not_signed_mul_div_12:
test rbx, rbx
js signed_only_second_div_mul_operator_12
div rbx
jmp end_mul_div_12
signed_only_second_div_mul_operator_12:
not rbx
inc rbx
div rbx
dec rax
not rax
end_mul_div_12:
push rax ;pushing first arg of division
mov rax, 2 ;pushing number
pop rbx  ;poping first arg of division
xchg rbx, rax
xor rdx, rdx
test rax, rax
jns not_signed_mul_div_13
not rax
inc rax
test rbx, rbx
js signed_second_and_first_mul_div_operator_13
div rbx
dec rax
not rax
jmp end_mul_div_13
signed_second_and_first_mul_div_operator_13:
not rbx
inc rbx
div rbx
jmp end_mul_div_13
not_signed_mul_div_13:
test rbx, rbx
js signed_only_second_div_mul_operator_13
div rbx
jmp end_mul_div_13
signed_only_second_div_mul_operator_13:
not rbx
inc rbx
div rbx
dec rax
not rax
end_mul_div_13:
call OUT_FUNCTION
mov rax, 1 ;pushing number
mov rsp, rbp
pop rbp
ret
mov rsp, rbp
pop rbp
ret
hlt