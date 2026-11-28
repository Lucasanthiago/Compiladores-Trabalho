# Codigo MIPS gerado pelo compilador C-Minus
# Fonte: exemplos/expressoes.cm
# Execute no MARS (Run > Assemble, depois Go) ou no SPIM (spim -file arquivo.asm)

        .data
_nl:            .asciiz "\n"
_msg_indice:    .asciiz "\nErro em tempo de execucao: indice de vetor fora dos limites\n"
_msg_divisao:   .asciiz "\nErro em tempo de execucao: divisao por zero\n"
        .align 2
g_a:             .word 0      # int a
g_b:             .word 0      # int b

        .text
        .globl main
# ponto de entrada: chama main() e encerra
main:
        jal   f_main
        li    $v0, 10
        syscall

# funcao void main(0 parametros), 4 bytes de locais
f_main:
        addiu $sp, $sp, -8       # prologo
        sw    $ra, 4($sp)
        sw    $fp, 0($sp)
        move  $fp, $sp
        addiu $sp, $sp, -4     # variaveis locais
        # linha 9: output(1 + 2 * 3);
        li    $t0, 1
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 2
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 3
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        mul   $t0, $t1, $t0
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        addu  $t0, $t1, $t0
        move  $a0, $t0          # output(x): imprime x e quebra linha
        li    $v0, 1
        syscall
        la    $a0, _nl
        li    $v0, 4
        syscall
        # linha 10: output(10 - 4 - 4);
        li    $t0, 10
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 4
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        subu  $t0, $t1, $t0
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 4
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        subu  $t0, $t1, $t0
        move  $a0, $t0          # output(x): imprime x e quebra linha
        li    $v0, 1
        syscall
        la    $a0, _nl
        li    $v0, 4
        syscall
        # linha 11: output((2 < 3) + (3 > 4));
        li    $t0, 2
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 3
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        slt   $t0, $t1, $t0
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 3
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 4
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        slt   $t0, $t0, $t1
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        addu  $t0, $t1, $t0
        move  $a0, $t0          # output(x): imprime x e quebra linha
        li    $v0, 1
        syscall
        la    $a0, _nl
        li    $v0, 4
        syscall
        # linha 12: output(5 / 2 - 2);
        li    $t0, 5
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 2
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        beq   $t0, $zero, _erro_divisao
        div   $t1, $t0
        mflo  $t0
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 2
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        subu  $t0, $t1, $t0
        move  $a0, $t0          # output(x): imprime x e quebra linha
        li    $v0, 1
        syscall
        la    $a0, _nl
        li    $v0, 4
        syscall
        # linha 13: output(5 >= 5);
        li    $t0, 5
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 5
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        slt   $t0, $t1, $t0
        xori  $t0, $t0, 1
        move  $a0, $t0          # output(x): imprime x e quebra linha
        li    $v0, 1
        syscall
        la    $a0, _nl
        li    $v0, 4
        syscall
        # linha 14: a = b = c = 9;
        li    $t0, 9
        sw    $t0, -4($fp)
        sw    $t0, g_b
        sw    $t0, g_a
        # linha 15: output(a);
        lw    $t0, g_a
        move  $a0, $t0          # output(x): imprime x e quebra linha
        li    $v0, 1
        syscall
        la    $a0, _nl
        li    $v0, 4
        syscall
        # linha 16: output(b);
        lw    $t0, g_b
        move  $a0, $t0          # output(x): imprime x e quebra linha
        li    $v0, 1
        syscall
        la    $a0, _nl
        li    $v0, 4
        syscall
        # linha 17: output(c / 3);
        lw    $t0, -4($fp)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 3
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        beq   $t0, $zero, _erro_divisao
        div   $t1, $t0
        mflo  $t0
        move  $a0, $t0          # output(x): imprime x e quebra linha
        li    $v0, 1
        syscall
        la    $a0, _nl
        li    $v0, 4
        syscall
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
