global _start

section .text
_start:
    ; ---------------------------
    ; 1. PRESERVE CPU STATE (CRITICAL)
    ; ---------------------------
    pushfq
    push rax
    push rbx
    push rcx
    push rdx
    push rdi
    push rsi
    push r8
    push r9
    push r10
    push r11
    push r12

    ; ---------------------------
    ; 2. print "....WOODY....\n"
    ; ---------------------------
    mov rax, 1                  ; sys_write rax = syscall number
    mov rdi, 1                  ; stdout rdi = arg1
    lea rsi, [rel msg]          ; rsi = arg2
    mov rdx, msg_len            ; rdx = number of bytes to write
    syscall

    ; ---------------------------
    ; 3. mprotect(text_addr, size, RWX)
    ; ---------------------------
    mov rdi, [rel text_addr]
    mov rax, rdi
    and rdi, -4096          ; page start

    mov rsi, [rel text_size]
    add rsi, rax            ; end = addr + size
    sub rsi, rdi            ; length = end - page_start

    mov rdx, 7              ; rdx = arg3
    mov rax, 10
    syscall

    ; ---------------------------
    ; 4. mprotect(payload_addr, size, RWX)
    ; ---------------------------
    mov rdi, [rel payload_addr]
    mov rax, rdi
    and rdi, -4096

    mov rsi, [rel payload_size]
    add rsi, rax
    sub rsi, rdi

    mov rdx, 7
    mov rax, 10
    syscall

    ; ---------------------------
    ; 5. SETUP DECRYPTION POINTERS
    ; ---------------------------
    mov rsi, [rel payload_addr] ; rsi = data pointer
    mov rcx, [rel payload_size] ; rcx = total size remaining
    lea rbx, [rel key]          ; rbx = key pointer

xtea_chunk_loop:
    cmp rcx, 8
    jl xtea_tail                ; If less than 8 bytes left, jump to the XOR tail

    ; --- XTEA DECRYPT BLOCK (8 bytes) ---
    mov r8d, dword [rsi]        ; v0 = data[0]
    mov r9d, dword [rsi+4]      ; v1 = data[1]
    mov r10d, 0xC6EF3720        ; sum = delta * 32
    mov r11d, 0x9E3779B9        ; delta
    mov r12d, 32                ; 32 rounds

xtea_round:
    ; v1 -= (((v0 << 4) ^ (v0 >> 5)) + v0) ^ (sum + key[(sum>>11) & 3])
    mov eax, r10d               ; eax = sum
    shr eax, 11                 ; sum >> 11
    and eax, 3                  ; (sum >> 11) & 3
    mov edx, dword [rbx + rax*4]; key[(sum>>11) & 3]
    add edx, r10d               ; sum + key[...]

    mov eax, r8d                ; v0
    shl eax, 4                  ; v0 << 4
    mov edi, r8d
    shr edi, 5                  ; v0 >> 5
    xor eax, edi                ; (v0 << 4) ^ (v0 >> 5)
    add eax, r8d                ; ... + v0
    xor eax, edx                ; ... ^ (sum + key)

    sub r9d, eax                ; v1 -= ...

    ; sum -= delta
    sub r10d, r11d

    ; v0 -= (((v1 << 4) ^ (v1 >> 5)) + v1) ^ (sum + key[sum & 3])
    mov eax, r10d               ; eax = sum
    and eax, 3                  ; sum & 3
    mov edx, dword [rbx + rax*4]; key[sum & 3]
    add edx, r10d               ; sum + key[...]

    mov eax, r9d                ; v1
    shl eax, 4                  ; v1 << 4
    mov edi, r9d
    shr edi, 5                  ; v1 >> 5
    xor eax, edi                ; (v1 << 4) ^ (v1 >> 5)
    add eax, r9d                ; ... + v1
    xor eax, edx                ; ... ^ (sum + key)

    sub r8d, eax                ; v0 -= ...

    dec r12d
    jnz xtea_round

    ; Write decrypted 8 bytes back to memory
    mov dword [rsi], r8d
    mov dword [rsi+4], r9d

    add rsi, 8                  ; Move data pointer forward 8 bytes
    sub rcx, 8                  ; Decrease remaining size by 8
    jmp xtea_chunk_loop         ; Loop to next 8-byte chunk

xtea_tail:
    ; --- XOR TAIL BLOCK ---
    ; Matches your C code: data[i] ^= key[i % 16]
    cmp rcx, 0
    je done_decrypt

    ; Calculate key index: i = (text_size - rcx)
    mov rax, [rel payload_size]
    sub rax, rcx                ; rax = i (current byte index)
    and rax, 15                 ; rax = i % 16 (since key is 16 bytes)

    ; Decrypt single byte
    mov dl, byte [rbx + rax]    ; dl = key[i % 16]
    mov al, byte [rsi]          ; al = data[i]
    xor al, dl                  ; XOR byte
    mov byte [rsi], al          ; Write back to memory

    inc rsi                     ; move to next byte
    dec rcx                     ; decrease remaining size
    jmp xtea_tail               ; repeat until rcx is 0

done_decrypt:
    ; ---------------------------
    ; 6. DECOMPRESS PAYLOAD BACK INTO .text
    ; ---------------------------
    mov rsi, [rel payload_addr]
    mov rdi, [rel text_addr]
    mov r8, [rel payload_addr]
    add r8, [rel payload_size]

decompress_loop:
    cmp rsi, r8
    jae done

    mov al, byte [rsi]
    inc rsi
    test al, 0x80
    jnz repeated_run

    movzx rcx, al
    inc rcx

literal_copy:
    mov dl, byte [rsi]
    mov byte [rdi], dl
    inc rsi
    inc rdi
    dec rcx
    jnz literal_copy
    jmp decompress_loop

repeated_run:
    and eax, 0x7F
    movzx rcx, al
    inc rcx
    mov dl, byte [rsi]
    inc rsi

repeat_byte:
    mov byte [rdi], dl
    inc rdi
    dec rcx
    jnz repeat_byte
    jmp decompress_loop

done:
    ; ---------------------------
    ; 7. RESTORE CPU STATE (REVERSE ORDER)
    ; ---------------------------
    pop r12
    pop r11
    pop r10
    pop r9
    pop r8
    pop rsi
    pop rdi
    pop rdx
    pop rcx
    pop rbx
    pop rax
    popfq

    ; ---------------------------
    ; 8. JUMP TO ORIGINAL ENTRY
    ; ---------------------------
    mov rax, [rel original_entry]
    jmp rax

; ---------------------------
; DATA SECTION
; ---------------------------
msg: db "....WOODY....", 10
msg_len equ $ - msg

; Patched values (Your C code overwrites these)
text_addr:      dq 0x1111111111111111
text_size:      dq 0x2222222222222222
original_entry: dq 0x3333333333333333
payload_addr:   dq 0x4444444444444444
payload_size:   dq 0x5555555555555555

; 16-byte key placeholder
key:
    db 0xDE,0xAD,0xBE,0xEF, 0xCA,0xFE,0xBA,0xBE
    db 0xFE,0xED,0xFA,0xCE, 0x12,0x34,0x56,0x78
key_end:
