# Codigo MIPS gerado pelo compilador C-Minus
# Fonte: exemplos/ordena.cm
# Execute no MARS (Run > Assemble, depois Go) ou no SPIM (spim -file arquivo.asm)

        .data
_nl:            .asciiz "\n"
_msg_indice:    .asciiz "\nErro em tempo de execucao: indice de vetor fora dos limites\n"
_msg_divisao:   .asciiz "\nErro em tempo de execucao: divisao por zero\n"
        .align 2
g_x:             .space 40   # int x[10]

        .text
        .globl main
# ponto de entrada: chama main() e encerra
main:
        jal   f_main
        li    $v0, 10
        syscall

# funcao int minloc(3 parametros), 12 bytes de locais
f_minloc:
        addiu $sp, $sp, -8       # prologo
        sw    $ra, 4($sp)
        sw    $fp, 0($sp)
        move  $fp, $sp
        addiu $sp, $sp, -12     # variaveis locais
        # linha 9: k = low;
        lw    $t0, 12($fp)
        sw    $t0, -8($fp)
        # linha 10: menor = a[low];
        lw    $t0, 12($fp)
        sll   $t0, $t0, 2
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        lw    $t0, 16($fp)
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        addu  $t0, $t0, $t1
        lw    $t0, 0($t0)
        sw    $t0, -12($fp)
        # linha 11: i = low + 1;
        lw    $t0, 12($fp)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 1
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        addu  $t0, $t1, $t0
        sw    $t0, -4($fp)
        # linha 12: while (i < high) {
L1:
        lw    $t0, -4($fp)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        lw    $t0, 8($fp)
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        slt   $t0, $t1, $t0
        beq   $t0, $zero, L2
        # linha 13: if (a[i] < menor) {
        lw    $t0, -4($fp)
        sll   $t0, $t0, 2
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        lw    $t0, 16($fp)
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        addu  $t0, $t0, $t1
        lw    $t0, 0($t0)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        lw    $t0, -12($fp)
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        slt   $t0, $t1, $t0
        beq   $t0, $zero, L4
        # linha 14: menor = a[i];
        lw    $t0, -4($fp)
        sll   $t0, $t0, 2
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        lw    $t0, 16($fp)
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        addu  $t0, $t0, $t1
        lw    $t0, 0($t0)
        sw    $t0, -12($fp)
        # linha 15: k = i;
        lw    $t0, -4($fp)
        sw    $t0, -8($fp)
L4:
        # linha 17: i = i + 1;
        lw    $t0, -4($fp)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 1
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        addu  $t0, $t1, $t0
        sw    $t0, -4($fp)
        j     L1
L2:
        # linha 19: return k;
        lw    $t0, -8($fp)
        move  $v0, $t0
        j     f_minloc_fim
f_minloc_fim:
        move  $sp, $fp           # epilogo
        lw    $fp, 0($sp)
        lw    $ra, 4($sp)
        addiu $sp, $sp, 8
        jr    $ra

# funcao void sort(3 parametros), 12 bytes de locais
f_sort:
        addiu $sp, $sp, -8       # prologo
        sw    $ra, 4($sp)
        sw    $fp, 0($sp)
        move  $fp, $sp
        addiu $sp, $sp, -12     # variaveis locais
        # linha 25: i = low;
        lw    $t0, 12($fp)
        sw    $t0, -4($fp)
        # linha 26: while (i < high - 1) {
L5:
        lw    $t0, -4($fp)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        lw    $t0, 8($fp)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 1
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        subu  $t0, $t1, $t0
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        slt   $t0, $t1, $t0
        beq   $t0, $zero, L6
        # linha 28: k = minloc(a, i, high);
        lw    $t0, 16($fp)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        lw    $t0, -4($fp)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        lw    $t0, 8($fp)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        jal   f_minloc
        addiu $sp, $sp, 12
        move  $t0, $v0
        sw    $t0, -8($fp)
        # linha 29: t = a[k];
        lw    $t0, -8($fp)
        sll   $t0, $t0, 2
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        lw    $t0, 16($fp)
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        addu  $t0, $t0, $t1
        lw    $t0, 0($t0)
        sw    $t0, -12($fp)
        # linha 30: a[k] = a[i];
        lw    $t0, -8($fp)
        sll   $t0, $t0, 2
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        lw    $t0, 16($fp)
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        addu  $t0, $t0, $t1
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        lw    $t0, -4($fp)
        sll   $t0, $t0, 2
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        lw    $t0, 16($fp)
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        addu  $t0, $t0, $t1
        lw    $t0, 0($t0)
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        sw    $t0, 0($t1)
        # linha 31: a[i] = t;
        lw    $t0, -4($fp)
        sll   $t0, $t0, 2
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        lw    $t0, 16($fp)
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        addu  $t0, $t0, $t1
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        lw    $t0, -12($fp)
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        sw    $t0, 0($t1)
        # linha 32: i = i + 1;
        lw    $t0, -4($fp)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 1
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        addu  $t0, $t1, $t0
        sw    $t0, -4($fp)
        j     L5
L6:
f_sort_fim:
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
        # linha 39: i = 0;
        li    $t0, 0
        sw    $t0, -4($fp)
        # linha 40: while (i < 10) {
L7:
        lw    $t0, -4($fp)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 10
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        slt   $t0, $t1, $t0
        beq   $t0, $zero, L8
        # linha 41: x[i] = input();
        lw    $t0, -4($fp)
        li    $t1, 10
        sltu  $t1, $t0, $t1
        beq   $t1, $zero, _erro_indice
        sll   $t0, $t0, 2
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        la    $t0, g_x
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        addu  $t0, $t0, $t1
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $v0, 5            # input(): le um inteiro
        syscall
        move  $t0, $v0
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        sw    $t0, 0($t1)
        # linha 42: i = i + 1;
        lw    $t0, -4($fp)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 1
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        addu  $t0, $t1, $t0
        sw    $t0, -4($fp)
        j     L7
L8:
        # linha 44: sort(x, 0, 10);
        la    $t0, g_x
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 0
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 10
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        jal   f_sort
        addiu $sp, $sp, 12
        move  $t0, $v0
        # linha 45: i = 0;
        li    $t0, 0
        sw    $t0, -4($fp)
        # linha 46: while (i < 10) {
L9:
        lw    $t0, -4($fp)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 10
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        slt   $t0, $t1, $t0
        beq   $t0, $zero, L10
        # linha 47: output(x[i]);
        lw    $t0, -4($fp)
        li    $t1, 10
        sltu  $t1, $t0, $t1
        beq   $t1, $zero, _erro_indice
        sll   $t0, $t0, 2
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        la    $t0, g_x
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        addu  $t0, $t0, $t1
        lw    $t0, 0($t0)
        move  $a0, $t0          # output(x): imprime x e quebra linha
        li    $v0, 1
        syscall
        la    $a0, _nl
        li    $v0, 4
        syscall
        # linha 48: i = i + 1;
        lw    $t0, -4($fp)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 1
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        addu  $t0, $t1, $t0
        sw    $t0, -4($fp)
        j     L9
L10:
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
