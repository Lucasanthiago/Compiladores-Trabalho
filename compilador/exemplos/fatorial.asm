# Codigo MIPS gerado pelo compilador C-Minus
# Fonte: exemplos/fatorial.cm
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

# funcao int fatorial(1 parametro), 0 bytes de locais
f_fatorial:
        addiu $sp, $sp, -8       # prologo
        sw    $ra, 4($sp)
        sw    $fp, 0($sp)
        move  $fp, $sp
        # linha 4: if (n <= 1)
        lw    $t0, 8($fp)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 1
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        slt   $t0, $t0, $t1
        xori  $t0, $t0, 1
        beq   $t0, $zero, L2
        # linha 5: return 1;
        li    $t0, 1
        move  $v0, $t0
        j     f_fatorial_fim
L2:
        # linha 6: return n * fatorial(n - 1);
        lw    $t0, 8($fp)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        lw    $t0, 8($fp)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        li    $t0, 1
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        subu  $t0, $t1, $t0
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        jal   f_fatorial
        addiu $sp, $sp, 4
        move  $t0, $v0
        lw    $t1, 0($sp)
        addiu $sp, $sp, 4
        mul   $t0, $t1, $t0
        move  $v0, $t0
        j     f_fatorial_fim
f_fatorial_fim:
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
        # linha 12: n = input();
        li    $v0, 5            # input(): le um inteiro
        syscall
        move  $t0, $v0
        sw    $t0, -4($fp)
        # linha 13: output(fatorial(n));
        lw    $t0, -4($fp)
        addiu $sp, $sp, -4
        sw    $t0, 0($sp)
        jal   f_fatorial
        addiu $sp, $sp, 4
        move  $t0, $v0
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
