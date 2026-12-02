; Dacanay, Alwayne Esteviel
; Gemal, Ryan June

section .rodata
    scale_255 dd 255.0          ; single-precision float constant (255.0f)

section .text
    global imgCvtGrayFloatToInt

;   rcx = height, rdx = width
;   r8  = pointer to input float array (src)
;   r9  = pointer to output uint8_t array (dst)

imgCvtGrayFloatToInt:
    movsxd rax, ecx
    movsxd r10, edx
    imul rax, r10               ; rax = height * width

    test rax, rax
    jle .done                   ; exit if total pixels <= 0

    movss xmm1, [rel scale_255] ; Load 255.0f into xmm1
    xor r10, r10                ; counter i = 0

.loop:
    movss xmm0, [r8 + r10*4]    ; load src[i] into xmm0
    mulss xmm0, xmm1            ; xmm0 = src[i] * 255.0f
    cvtss2si r11d, xmm0         ; convert scalar float to 32-bit int (round to nearest)
    mov [r9 + r10], r11b        ; store low 8 bits (uint8_t) into dst[i]

    inc r10                     ; i++
    cmp r10, rax                ; i < total_pixels
    jl .loop

.done:
    ret