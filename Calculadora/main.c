#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "expressao.h"

void limparBufferEntrada() {
    int caractere;
    while ((caractere = getchar()) != '\n' && caractere != EOF);
}

void exibirMenuPrincipal() {
    printf("\n=== AVALIADOR DE EXPRESSOES MATEMATICAS ===\n");
    printf("1. Converter notacao pos-fixa para infixa\n");
    printf("2. Calcular valor de expressao pos-fixa\n");
    printf("3. Encerrar programa\n");
    printf("Selecione uma opcao: ");
}

void executarConversaoParaInfixa() {
    char expressaoPosFixa[512];
    
    printf("\n--- CONVERSAO DE POS-FIXA PARA INFIXA ---\n");
    printf("Exemplos validos:\n");
    printf("  3 4 + 5 *\n");
    printf("  7 2 * 4 +\n");
    printf("  2 3 + log 5 /\n");
    printf("  45 60 + 30 cos *\n");
    printf("  0.5 2 ^ 1 +\n");
    printf("\nInforme a expressao em notacao pos-fixa: ");
    
    if (scanf(" %[^\n]", expressaoPosFixa) != 1) {
        printf("Erro na leitura da expressao!\n");
        limparBufferEntrada();
        return;
    }
    limparBufferEntrada();
    
    char *expressaoInfixa = getFormaInFixa(expressaoPosFixa);
    
    if (expressaoInfixa != NULL) {
        printf("\nExpressao pos-fixa original: %s\n", expressaoPosFixa);
        printf("Expressao infixa convertida: %s\n", expressaoInfixa);
        
        float resultado = getValorPosFixa(expressaoPosFixa);
        printf("Resultado numerico: %.4f\n", resultado);
    } else {
        printf("\nErro: A expressao pos-fixa fornecida e invalida!\n");
        printf("Verifique a sintaxe e tente novamente.\n");
    }
}

void executarCalculoExpressao() {
    char expressaoPosFixa[512];
    
    printf("\n--- CALCULO DE EXPRESSOES POS-FIXAS ---\n");
   
    printf("\nInforme a expressao em notacao pos-fixa: ");
    
    if (scanf(" %[^\n]", expressaoPosFixa) != 1) {
        printf("Erro na leitura da expressao!\n");
        limparBufferEntrada();
        return;
    }
    limparBufferEntrada();
    
    float resultado = getValorPosFixa(expressaoPosFixa);
    
    printf("\nExpressao analisada: %s\n", expressaoPosFixa);
    printf("Resultado calculado: %.4f\n", resultado);
    
    char *expressaoInfixa = getFormaInFixa(expressaoPosFixa);
    if (expressaoInfixa != NULL) {
        printf("Forma infixa equivalente: %s\n", expressaoInfixa);
    }
}

void exibirInformacoesIniciais() {
    printf("=== SISTEMA AVANCADO DE EXPRESSOES MATEMATICAS ===\n");
    printf("Operadores suportados: +  -  *  /  %%  ^\n");
    printf("Funcoes matematicas: raiz, sen, cos, tg, log\n");
    printf("Exemplo notacao pos-fixa: '3 4 + 5 *' = (3+4)*5 = 35.0000\n");
    printf("Instrucoes:\n");
    printf("- Separe elementos por espacos na notacao pos-fixa\n");
    printf("- Funcoes devem ser escritas sem parenteses: '45 sen'\n");
    printf("- Angulos estao em graus para sen, cos, tg\n\n");
}

void executarTestesAutomaticos() {
    printf("\n=== EXECUTANDO TESTES AUTOMATICOS ===\n");
    
    struct Teste {
        char *posFixa;
        char *infixaEsperada;
        float valorEsperado;
    } testes[] = {
        {"3 4 + 5 *", "(3+4)*5", 35.0},
        {"7 2 * 4 +", "7*2+4", 18.0},
        {"8 5 2 4 + * +", "8+5*(2+4)", 38.0},
        {"6 2 / 3 + 4 *", "(6/2+3)*4", 24.0},
        {"2 3 + log 5 /", "log(2+3)/5", 0.1397},
        {"45 60 + 30 cos *", "(45+60)*cos(30)", 90.93},
        {"0.5 45 sen 2 ^ +", "sen(45)^2+0.5", 1.0}
    };
    
    int numTestes = sizeof(testes) / sizeof(testes[0]);
    int testesPassados = 0;
    
    for (int i = 0; i < numTestes; i++) {
        printf("\nTeste %d: %s\n", i + 1, testes[i].posFixa);
        
        char *infixa = getFormaInFixa(testes[i].posFixa);
        float valor = getValorPosFixa(testes[i].posFixa);
        
        if (infixa != NULL) {
            printf("  Infixa obtida: %s\n", infixa);
            printf("  Valor obtido: %.4f\n", valor);
            printf("  Valor esperado: %.4f\n", testes[i].valorEsperado);
            
            if (fabs(valor - testes[i].valorEsperado) < 0.1) {
                printf("  [OK] Teste passou!\n");
                testesPassados++;
            } else {
                printf("  [ERRO] Valor incorreto!\n");
            }
        } else {
            printf("  [ERRO] Conversao para infixa falhou!\n");
        }
    }
    
    printf("\n=== RESUMO DOS TESTES ===\n");
    printf("Testes passados: %d/%d\n", testesPassados, numTestes);
    printf("Pressione Enter para continuar...");
    limparBufferEntrada();
}

int main() {
    int opcaoSelecionada;
    
    exibirInformacoesIniciais();
    
    do {
        exibirMenuPrincipal();
        if (scanf("%d", &opcaoSelecionada) != 1) {
            printf("Entrada invalida! Por favor, digite um numero.\n");
            limparBufferEntrada();
            continue;
        }
        limparBufferEntrada();
        
        switch (opcaoSelecionada) {
            case 1:
                executarConversaoParaInfixa();
                break;
            case 2:
                executarCalculoExpressao();
                break;
            case 3:
                printf("Encerrando o sistema...\n");
                printf("Obrigado por utilizar o avaliador de expressoes!\n");
                break;
            case 99: // Opção secreta para testes
                executarTestesAutomaticos();
                break;
            default:
                printf("Opcao invalida! Digite um numero entre 1 e 3.\n");
        }
        
        if (opcaoSelecionada != 3) {
            printf("\nPressione Enter para retornar ao menu...");
            limparBufferEntrada();
        }
        
    } while (opcaoSelecionada != 3);
    
    return 0;
}