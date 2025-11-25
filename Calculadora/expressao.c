#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include "expressao.h"

#define TAMANHO_MAXIMO 512

typedef struct {
    float elementos[TAMANHO_MAXIMO];
    int indiceTopo;
} PilhaNumeros;

typedef struct {
    char elementos[TAMANHO_MAXIMO][50];
    int indiceTopo;
} PilhaStrings;

void inicializarPilhaNumeros(PilhaNumeros *pilha) {
    pilha->indiceTopo = -1;
}

int pilhaNumerosVazia(PilhaNumeros *pilha) {
    return pilha->indiceTopo == -1;
}

int pilhaNumerosCheia(PilhaNumeros *pilha) {
    return pilha->indiceTopo == TAMANHO_MAXIMO - 1;
}

void empilharNumero(PilhaNumeros *pilha, float valor) {
    if (!pilhaNumerosCheia(pilha)) {
        pilha->elementos[++pilha->indiceTopo] = valor;
    }
}

float desempilharNumero(PilhaNumeros *pilha) {
    if (!pilhaNumerosVazia(pilha)) {
        return pilha->elementos[pilha->indiceTopo--];
    }
    return 0.0f;
}

void inicializarPilhaStrings(PilhaStrings *pilha) {
    pilha->indiceTopo = -1;
}

int pilhaStringsVazia(PilhaStrings *pilha) {
    return pilha->indiceTopo == -1;
}

int pilhaStringsCheia(PilhaStrings *pilha) {
    return pilha->indiceTopo == TAMANHO_MAXIMO - 1;
}

void empilharString(PilhaStrings *pilha, const char *texto) {
    if (!pilhaStringsCheia(pilha)) {
        strcpy(pilha->elementos[++pilha->indiceTopo], texto);
    }
}

char* desempilharString(PilhaStrings *pilha) {
    if (!pilhaStringsVazia(pilha)) {
        return pilha->elementos[pilha->indiceTopo--];
    }
    return NULL;
}

char* topoPilhaStrings(PilhaStrings *pilha) {
    if (!pilhaStringsVazia(pilha)) {
        return pilha->elementos[pilha->indiceTopo];
    }
    return NULL;
}

int verificarOperador(char caractere) {
    return caractere == '+' || caractere == '-' || caractere == '*' || 
           caractere == '/' || caractere == '%' || caractere == '^';
}

int verificarFuncaoMatematica(const char *nome) {
    return strcmp(nome, "raiz") == 0 || strcmp(nome, "sen") == 0 || 
           strcmp(nome, "cos") == 0 || strcmp(nome, "tg") == 0 || 
           strcmp(nome, "log") == 0;
}

int obterPrecedencia(char operador) {
    if (operador == '+' || operador == '-') return 1;
    if (operador == '*' || operador == '/' || operador == '%') return 2;
    if (operador == '^') return 3;
    return 0;
}

float executarFuncaoMatematica(const char *funcao, float valor) {
    const double PI = 3.14159265358979323846;
    
    if (strcmp(funcao, "raiz") == 0) {
        return (valor < 0) ? 0.0f : sqrt(valor);
    }
    if (strcmp(funcao, "sen") == 0) {
        return sin(valor * PI / 180.0);
    }
    if (strcmp(funcao, "cos") == 0) {
        return cos(valor * PI / 180.0);
    }
    if (strcmp(funcao, "tg") == 0) {
        double valorCos = cos(valor * PI / 180.0);
        return (fabs(valorCos) < 1e-6) ? 0.0f : tan(valor * PI / 180.0);
    }
    if (strcmp(funcao, "log") == 0) {
        return (valor <= 0) ? 0.0f : log10(valor);
    }
    return 0.0f;
}

char identificarOperadorPrincipal(const char *expressao) {
    int tamanho = strlen(expressao);
    int parentesesAbertos = 0;
    
    for (int posicao = tamanho - 1; posicao >= 0; posicao--) {
        if (expressao[posicao] == ')') parentesesAbertos++;
        else if (expressao[posicao] == '(') parentesesAbertos--;

        if (parentesesAbertos == 0 && verificarOperador(expressao[posicao])) {
            if (expressao[posicao] == '-' && (posicao == 0 || 
                expressao[posicao-1] == '(' || verificarOperador(expressao[posicao-1]))) {
                continue;
            }
            return expressao[posicao];
        }
    }
    
    if (strstr(expressao, "sen(") || strstr(expressao, "cos(") || 
        strstr(expressao, "tg(") || strstr(expressao, "raiz(") || 
        strstr(expressao, "log(")) {
        return 'F';
    }
    return 'N';
}

void eliminarParentesesExternos(char *expressao) {
    int comprimento = strlen(expressao);
    if (comprimento < 2 || expressao[0] != '(' || expressao[comprimento-1] != ')') {
        return;
    }
    
    int balanceamento = 0;
    for (int i = 1; i < comprimento - 1; i++) {
        if (expressao[i] == '(') balanceamento++;
        else if (expressao[i] == ')') balanceamento--;
        
        if (balanceamento < 0) return;
        if (balanceamento == 0) return;
    }

    if (balanceamento == 0) {
        memmove(expressao, expressao + 1, comprimento - 2);
        expressao[comprimento - 2] = '\0';
    }
}

char *converterParaInfixa(char *expressaoPosFixa) {
    static char expressaoInfixa[TAMANHO_MAXIMO];
    PilhaStrings pilha;
    inicializarPilhaStrings(&pilha);
    
    char copiaExpressao[TAMANHO_MAXIMO];
    strcpy(copiaExpressao, expressaoPosFixa);
    
    char *elemento = strtok(copiaExpressao, " ");
    char buffer[TAMANHO_MAXIMO];
    
    while (elemento != NULL) {
        if (isdigit(elemento[0]) || (elemento[0] == '-' && isdigit(elemento[1])) || 
            (elemento[0] == '.' && isdigit(elemento[1])) || 
            strcmp(elemento, "0") == 0 || strcmp(elemento, "0.0") == 0) {
            empilharString(&pilha, elemento);
        } else if (verificarFuncaoMatematica(elemento)) {
            char *operando = desempilharString(&pilha);
            if (!operando) return NULL;
            
            eliminarParentesesExternos(operando);
            
            sprintf(buffer, "%s(%s)", elemento, operando);
            empilharString(&pilha, buffer);
        } else if (verificarOperador(elemento[0]) && strlen(elemento) == 1) {
            char *operando2 = desempilharString(&pilha);
            char *operando1 = desempilharString(&pilha);
            
            if (!operando1 || !operando2) return NULL;
            
            char operadorPrincipal1 = identificarOperadorPrincipal(operando1);
            char operadorPrincipal2 = identificarOperadorPrincipal(operando2);
            char operadorAtual = elemento[0];
            
            eliminarParentesesExternos(operando1);
            eliminarParentesesExternos(operando2);

            int precedencia1 = obterPrecedencia(operadorPrincipal1);
            int precedenciaAtual = obterPrecedencia(operadorAtual);
            
            if (operadorPrincipal1 != 'N' && operadorPrincipal1 != 'F' && 
                precedencia1 >= precedenciaAtual) {
                char bufferOperando1[TAMANHO_MAXIMO];
                sprintf(bufferOperando1, "(%s)", operando1);
                strcpy(operando1, bufferOperando1);
            }
            
            int precedencia2 = obterPrecedencia(operadorPrincipal2);
            
            if (operadorPrincipal2 != 'N' && operadorPrincipal2 != 'F') {
                if (precedencia2 < precedenciaAtual) {
                    char bufferOperando2[TAMANHO_MAXIMO];
                    sprintf(bufferOperando2, "(%s)", operando2);
                    strcpy(operando2, bufferOperando2);
                } else if (precedencia2 == precedenciaAtual) {
                    if (operadorAtual != '^' || operadorPrincipal2 != '^') {
                        char bufferOperando2[TAMANHO_MAXIMO];
                        sprintf(bufferOperando2, "(%s)", operando2);
                        strcpy(operando2, bufferOperando2);
                    }
                }
            }
            
            sprintf(buffer, "%s%c%s", operando1, operadorAtual, operando2);
            empilharString(&pilha, buffer);
        } else {
            empilharString(&pilha, elemento);
        }
        elemento = strtok(NULL, " ");
    }
    
    char *resultadoFinal = desempilharString(&pilha);
    if (resultadoFinal && pilhaStringsVazia(&pilha)) {
        strcpy(expressaoInfixa, resultadoFinal);
        eliminarParentesesExternos(expressaoInfixa);
        return expressaoInfixa;
    }
    
    return NULL;
}

float calcularExpressaoPosFixa(char *expressaoPosFixa) {
    PilhaNumeros pilha;
    inicializarPilhaNumeros(&pilha);
    
    char copiaExpressao[TAMANHO_MAXIMO];
    strcpy(copiaExpressao, expressaoPosFixa);
    
    char *elemento = strtok(copiaExpressao, " ");
    
    while (elemento != NULL) {
        if (isdigit(elemento[0]) || (elemento[0] == '-' && isdigit(elemento[1])) || 
            (elemento[0] == '.' && isdigit(elemento[1])) || 
            strcmp(elemento, "0") == 0 || strcmp(elemento, "0.0") == 0) {
            empilharNumero(&pilha, atof(elemento));
        } else if (verificarFuncaoMatematica(elemento)) {
            if (pilhaNumerosVazia(&pilha)) return 0.0f;
            float operando = desempilharNumero(&pilha);
            float resultado = executarFuncaoMatematica(elemento, operando);
            empilharNumero(&pilha, resultado);
        } else if (verificarOperador(elemento[0]) && strlen(elemento) == 1) {
            if (pilhaNumerosVazia(&pilha)) return 0.0f;
            float operando2 = desempilharNumero(&pilha);
            if (pilhaNumerosVazia(&pilha)) return 0.0f;
            float operando1 = desempilharNumero(&pilha);
            float resultado;
            
            switch (elemento[0]) {
                case '+': resultado = operando1 + operando2; break;
                case '-': resultado = operando1 - operando2; break;
                case '*': resultado = operando1 * operando2; break;
                case '/': 
                    resultado = (operando2 == 0) ? 0.0f : operando1 / operando2; 
                    break;
                case '%': 
                    resultado = (operando2 == 0) ? 0.0f : fmod(operando1, operando2); 
                    break;
                case '^': resultado = pow(operando1, operando2); break;
                default: resultado = 0.0f;
            }
            empilharNumero(&pilha, resultado);
        }
        elemento = strtok(NULL, " ");
    }
    
    if (!pilhaNumerosVazia(&pilha)) {
        return desempilharNumero(&pilha);
    }
    
    return 0.0f;
}

char *getFormaInFixa(char *Str) {
    if (Str == NULL || strlen(Str) == 0) {
        return NULL;
    }
    return converterParaInfixa(Str);
}

float getValorPosFixa(char *StrPosFixa) {
    if (StrPosFixa == NULL || strlen(StrPosFixa) == 0) {
        return 0.0f;
    }
    return calcularExpressaoPosFixa(StrPosFixa);
}