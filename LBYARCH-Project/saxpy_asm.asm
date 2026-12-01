section .text
global saxpy_asm

; A = xmm1
; X = xmm2
; Y = xmm3
; Z = xmm0

saxpy_asm:
    ; Setup stack frame
    PUSH rbp
    MOV rbp, rsp
    ADD rbp, 16

    MOV r10, [rbp + 32]             ; Store Z's starting address in r10
    XOR edx, edx                    ; Initialize index     
    
    ; Check for n <= 0
    CMP ecx, 0
    JLE end

loop:
    ; Store X and Y values
    MOVSS xmm2, [r8 + rdx * 4]
    MOVSS xmm3, [r9 + rdx * 4]
    
    ; Compute
    MULSS xmm2, xmm1                ; A*X
    VADDSS xmm0, xmm2, xmm3         ; A*X+Y
    MOVSS [r10 + rdx * 4], xmm0     ; Z = A*X+Y
    
    INC edx
    CMP edx, ecx
    JL loop
    
end:
    POP rbp
    ret