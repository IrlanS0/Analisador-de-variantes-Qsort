#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    // 1. Abrindo arquivos
    if(argc < 3) {
        printf("Uso: ./%s <arquivo_de_entrada> <arquivo_de_saida>\n", argv[0]);
        return 1;
    }
    FILE *input = fopen(argv[1], "r");
    if(!input){
        printf("Erro ao abrir o arquivo de entrada\n");
        return 1;
    };
    FILE *output = fopen(argv[2], "w");
    if(!output){
        printf("Erro ao abrir o arquivo de saída\n");
        fclose(input);
        return 1;
    }


    // Liberando memória e fechando arquivos
    fclose(input);
    fclose(output);
    return 0;
}