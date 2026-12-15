BITS 32
org 0x00010000
db 0x7F,"ELF"  
dd 1           
dd 0           
dd $$          
dw 2           
dw 3           
dd _start      
dd _start      
dd 4           
_start:        
push byte  0xb 
pop   eax      
mov   ebx, str 
               
int   0x80     
dw 0x20        
dw 1           
str:           
db "/bin/sh",0 

filesize equ $ - $$ 
