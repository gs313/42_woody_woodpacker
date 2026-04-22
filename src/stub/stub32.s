BITS 32
global _start

section .text

_start:
    pushad                ; 🔥 Save ALL original registers

    ; ---------------------------
    ; PRINT "BBBB" 
    ; ---------------------------
    jmp short print_str
do_print:
    pop ecx
    mov eax, 4            ; sys_write
    mov ebx, 1            ; stdout
    mov edx, 14            ; length
    int 0x80
    jmp short mprotect_setup

print_str:
    call do_print
    db "....WOODY....", 10 ;

mprotect_setup:
    ; ---------------------------
    ; mprotect(page_start, total_size, RWX)
    ; ---------------------------
    mov eax, 125          ; sys_mprotect
    
    mov ebx, 0x11111111   ; text_addr 
    mov ecx, ebx          
    and ebx, 0xFFFFF000   ; Aligned page start
    
    sub ecx, ebx          ; Offset into the page
    add ecx, 0x22222222   ; text_size 
    
    mov edx, 7            ; PROT_READ | PROT_WRITE | PROT_EXEC
    int 0x80

    ; ---------------------------
    ; DECRYPT LOOP 
    ; ---------------------------
    mov esi, 0x11111111   ; text_addr 
    mov ecx, 0x22222222   ; text_size 
    xor edx, edx          ; edx = key index counter

    jmp short get_key
do_decrypt:
    pop edi               ; edi = key_data

decrypt_loop:
    cmp ecx, 0
    je done

    mov al, [esi]         
    mov bl, [edi + edx]   
    xor al, bl            
    mov [esi], al         

    inc esi                
    inc edx                
    and edx, 15           ; Modulo 16

    dec ecx                
    jmp decrypt_loop

get_key:
    call do_decrypt
key_data:
    ; 16-byte marker for C to patch
    db 0xDE, 0xAD, 0xBE, 0xEF, 0xCA, 0xFE, 0xBA, 0xBE
    db 0xFE, 0xED, 0xFA, 0xCE, 0x12, 0x34, 0x56, 0x78

done:
    popad                 ; 🔥 Restore ALL original registers
    
    ; ---------------------------
    ; JUMP BACK TO ORIGINAL ENTRY
    ; ---------------------------
    push 0x33333333       ; original_entry (patched by C)
    ret                   ; Pops the entry point into EIP seamlessly