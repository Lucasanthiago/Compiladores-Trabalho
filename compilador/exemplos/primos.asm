# Codigo MIPS gerado pelo compilador C-Minus
# Fonte: exemplos/primos.cm
# Execute no MARS (Run > Assemble, depois Go) ou no SPIM (spim -file arquivo.asm)

        .data
_nl:            .asciiz "\n"
_msg_indice:    .asciiz "\nErro em tempo de execucao: indice de vetor fora dos limites\n"
_msg_divisao:   .asciiz "\nErro em tempo de execucao: divisao por zero\n"
        .align 2

        .text
        .globl main
# ponto de entrada: chama main() e encerra
main:
        jal   f_main
        li    $v0, 10
        syscall

# funcao void crivo(1 parametro), 412 bytes de locais
f_crivo:
        addiu $sp, $sp, -8       # prologo
        sw    $ra, 4($sp)
        sw    $fp, 0($sp)
        move  $fp, $sp
        addiu $sp, $sp, -412     # variaveis locais
        # linha 7: i = 0;
        li    $t0, 0
        sw    $t0, -408($fp)
        # linha 8: while (i <= limite) {
L1:
        lw    $t0, -408($fp)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        lw    $t0, 8($fp)
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        slt   $t0, $t0, $t1
        xori  $t0, $t0, 1
        beq   $t0, $zero, L2
        # linha 9: marcado[i] = 0;
        lw    $t0, -408($fp)
        li    $t1, 101
        sltu  $t1, $t0, $t1
        beq   $t1, $zero, _erro_indice
        sll   $t0, $t0, 2
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        addiu $t0, $fp, -404
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        addu  $t0, $t0, $t1
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 0
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        sw    $t0, 0($t1)
        # linha 10: i = i + 1;
        lw    $t0, -408($fp)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 1
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        addu  $t0, $t1, $t0
        sw    $t0, -408($fp)
        j     L1
L2:
        # linha 12: i = 2;
        li    $t0, 2
        sw    $t0, -408($fp)
        # linha 13: while (i * i <= limite) {
L3:
        lw    $t0, -408($fp)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        lw    $t0, -408($fp)
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        mul   $t0, $t1, $t0
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        lw    $t0, 8($fp)
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        slt   $t0, $t0, $t1
        xori  $t0, $t0, 1
        beq   $t0, $zero, L4
        # linha 14: if (marcado[i] == 0) {
        lw    $t0, -408($fp)
        li    $t1, 101
        sltu  $t1, $t0, $t1
        beq   $t1, $zero, _erro_indice
        sll   $t0, $t0, 2
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        addiu $t0, $fp, -404
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        addu  $t0, $t0, $t1
        lw    $t0, 0($t0)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 0
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        subu  $t0, $t1, $t0
        sltiu $t0, $t0, 1
        beq   $t0, $zero, L6
        # linha 15: j = i * i;
        lw    $t0, -408($fp)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        lw    $t0, -408($fp)
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        mul   $t0, $t1, $t0
        sw    $t0, -412($fp)
        # linha 16: while (j <= limite) {
L7:
        lw    $t0, -412($fp)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        lw    $t0, 8($fp)
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        slt   $t0, $t0, $t1
        xori  $t0, $t0, 1
        beq   $t0, $zero, L8
        # linha 17: marcado[j] = 1;
        lw    $t0, -412($fp)
        li    $t1, 101
        sltu  $t1, $t0, $t1
        beq   $t1, $zero, _erro_indice
        sll   $t0, $t0, 2
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        addiu $t0, $fp, -404
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        addu  $t0, $t0, $t1
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 1
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        sw    $t0, 0($t1)
        # linha 18: j = j + i;
        lw    $t0, -412($fp)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        lw    $t0, -408($fp)
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        addu  $t0, $t1, $t0
        sw    $t0, -412($fp)
        j     L7
L8:
L6:
        # linha 21: i = i + 1;
        lw    $t0, -408($fp)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 1
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        addu  $t0, $t1, $t0
        sw    $t0, -408($fp)
        j     L3
L4:
        # linha 23: i = 2;
        li    $t0, 2
        sw    $t0, -408($fp)
        # linha 24: while (i <= limite) {
L9:
        lw    $t0, -408($fp)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        lw    $t0, 8($fp)
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        slt   $t0, $t0, $t1
        xori  $t0, $t0, 1
        beq   $t0, $zero, L10
        # linha 25: if (marcado[i] != 1) output(i);
        lw    $t0, -408($fp)
        li    $t1, 101
        sltu  $t1, $t0, $t1
        beq   $t1, $zero, _erro_indice
        sll   $t0, $t0, 2
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        addiu $t0, $fp, -404
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        addu  $t0, $t0, $t1
        lw    $t0, 0($t0)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 1
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        subu  $t0, $t1, $t0
        sltu  $t0, $zero, $t0
        beq   $t0, $zero, L12
        lw    $t0, -408($fp)
        move  $a0, $t0          # output(x): imprime x e quebra linha
        li    $v0, 1
        syscall
        la    $a0, _nl
        li    $v0, 4
        syscall
L12:
        # linha 26: i = i + 1;
        lw    $t0, -408($fp)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 1
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        addu  $t0, $t1, $t0
        sw    $t0, -408($fp)
        j     L9
L10:
f_crivo_fim:
        move  $sp, $fp           # epilogo
        lw    $fp, 0($sp)
        lw    $ra, 4($sp)
        addiu $sp, $sp, 8
        jr    $ra

# funcao void main(0 parametros), 4 bytes de locais
f_main:
        addiu $sp, $sp, -8       # prologo
        sw    $ra, 4($sp)
        sw    $fp, 0($sp)
        move  $fp, $sp
        addiu $sp, $sp, -4     # variaveis locais
        # linha 33: n = input();
        li    $v0, 5            # input(): le um inteiro
        syscall
        move  $t0, $v0
        sw    $t0, -4($fp)
        # linha 34: if (n > 100) n = 100;
        lw    $t0, -4($fp)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 100
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        slt   $t0, $t0, $t1
        beq   $t0, $zero, L14
        li    $t0, 100
        sw    $t0, -4($fp)
L14:
        # linha 35: if (n >= 2) crivo(n);
        lw    $t0, -4($fp)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 2
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        slt   $t0, $t1, $t0
        xori  $t0, $t0, 1
        beq   $t0, $zero, L15
        lw    $t0, -4($fp)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        jal   f_crivo
        addiu $sp, $sp, 4
        move  $t0, $v0
        j     L16
L15:
        # linha 36: else output(0);
        li    $t0, 0
        move  $a0, $t0          # output(x): imprime x e quebra linha
        li    $v0, 1
        syscall
        la    $a0, _nl
        li    $v0, 4
        syscall
L16:
f_main_fim:
        move  $sp, $fp           # epilogo
        lw    $fp, 0($sp)
        lw    $ra, 4($sp)
        addiu $sp, $sp, 8
        jr    $ra

# tratamento de erros em tempo de execucao
_erro_indice:
        la    $a0, _msg_indice
        j     _erro_fim
_erro_divisao:
        la    $a0, _msg_divisao
_erro_fim:
        li    $v0, 4
        syscall
        li    $v0, 10
        syscall
