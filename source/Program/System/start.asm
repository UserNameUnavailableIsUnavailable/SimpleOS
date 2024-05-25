global _start
extern main
section .text
_start:
  call main
  mov eax, 1
  mov ebx, 0
  int 0x80
section .data
argv: dd param1
      dd param2
param1: db "hello", 0
param2: db "world", 0

envp:
      dd env1
      dd env2
env1: dd "env1", 0
env2: dd "env2", 0