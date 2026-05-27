global outb

; outb - send a byte to an I/O port
outb:
    mov al, [esp + 8] ; Byte to send
    mov dx, [esp + 4] ; Port to send to
    out dx, al        ; Send byte to port
    ret
