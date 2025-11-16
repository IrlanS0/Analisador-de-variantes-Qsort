#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct
{
    int *vetor;
    uint32_t size;
} info_vetor;

/*
    @brief: Liberar a memória alocada
*/
void free_memory(info_vetor **info, uint32_t total_vet)
{
    if (!info)
        return;
    for (uint32_t i = 0; i < total_vet; i++)
    {
        if (info[i])
        {
            free(info[i]->vetor);
            free(info[i]);
        }
    }
    free(info);
}

/*
    @brief: Carrega a memória com as informacoes do arquivo
*/
info_vetor **loading_memory(FILE *input, uint32_t *total_vet_out)
{
    uint32_t total_vet;
    if (fscanf(input, "%u", &total_vet) != 1)
    {
        printf("Erro ao ler numero de vetores\n");
        return NULL;
    };
    fgetc(input);

    info_vetor **info = (info_vetor**)malloc(sizeof(info_vetor*) * total_vet);
    if (!info)
    {
        printf("Erro ao alocar memória para: vetor de informacoes\n");
        return NULL;
    };

    for (uint32_t i = 0; i < total_vet; i++)
    {
        uint32_t tmp_vet;
        if (fscanf(input, "%u", &tmp_vet) != 1)
        {
            printf("Erro ao ler numero de vetores\n");
            free_memory(info, i); 
            return NULL;
        };
        fgetc(input);

        // Aloca a struct info[i] antes de usá-la
        info[i] = (info_vetor*)malloc(sizeof(info_vetor));
        if (!info[i])
        {
            printf("Erro ao alocar memória para: informacoes[%u]\n", i);
            free_memory(info, i);
            return NULL;
        };

        info[i]->size = tmp_vet;
        info[i]->vetor = (int*)malloc(sizeof(int) * tmp_vet);
        if (!info[i]->vetor)
        {
            printf("Erro ao alocar memória para: vetor de informacoes[%u]\n", i);
            free_memory(info, i + 1); 
            exit(1);
        }

        // Loop interno para ler o vetor
        for (uint32_t j = 0; j < tmp_vet; j++)
        {
            int value;
            if (fscanf(input, "%d", &value) != 1)
            {
                printf("VETOR[%d]|NUMERO[%d]:Erro ao ler valor [%d] do vetor\n", i, j, j);
                free_memory(info, i + 1);
                return NULL;
            };
            info[i]->vetor[j] = value;
        }
        fgetc(input);
    }

    *total_vet_out = total_vet;
    return info;
}

void print_vetores(info_vetor **info, uint32_t total_vet, FILE *output) {
    for (uint32_t i = 0; i < total_vet; i++) {
        fprintf(output,"Vetor %u (Tamanho %u): [ ", i, info[i]->size);
        for (uint32_t j = 0; j < info[i]->size; j++) {
            fprintf(output, "%d ", info[i]->vetor[j]);
        }
        fprintf(output, "]\n");
    }
}

int main(int argc, char *argv[])
{
    // 1. Abrindo arquivos
    if (argc < 3)
    {
        printf("Uso: ./%s <arquivo_de_entrada> <arquivo_de_saida>\n", argv[0]);
        return 1;
    }
    FILE *input = fopen(argv[1], "r");
    if (!input)
    {
        printf("Erro ao abrir o arquivo de entrada\n");
        return 1;
    };
    FILE *output = fopen(argv[2], "w");
    if (!output)
    {
        printf("Erro ao abrir o arquivo de saída\n");
        fclose(input);
        return 1;
    }

    // 2. Carregando memoria
    uint32_t total_vet = 0;
    info_vetor **info = loading_memory(input, &total_vet);
    if (!info)
    {
        printf("Erro ao carregar informacoes\n");
        fclose(input);
        fclose(output);
        return 1;
    };
    printf("Dados carregados com sucesso! Total de vetores: %u\n", total_vet);
    print_vetores(info, total_vet, output);

    // Liberando memória e fechando arquivos
    free_memory(info, total_vet);
    fclose(input);
    fclose(output);
    return 0;
}