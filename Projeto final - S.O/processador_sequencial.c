#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Definições necessárias para que a biblioteca stb_image implemente suas funções
// Elas devem ser definidas em APENAS UM arquivo .c antes de incluir os headers
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

int main(int argc, char *argv[]) {
    // 1. Verifica se os argumentos de linha de comando foram fornecidos
    if (argc != 3) {
        fprintf(stderr, "Uso: %s <imagem_de_entrada> <imagem_de_saida>\n", argv[0]);
        return 1;
    }

    char *caminho_entrada = argv[1];
    char *caminho_saida = argv[2];

    // Variáveis para armazenar as dimensões e canais da imagem
    int largura, altura, canais;

    printf("Processando a imagem '%s' de forma sequencial...\n", caminho_entrada);

    // --- Medição de Tempo ---
    clock_t inicio = clock();

    // 2. Carrega a imagem do disco
    // A função retorna um ponteiro para os dados dos pixels em memória
    unsigned char *img = stbi_load(caminho_entrada, &largura, &altura, &canais, 0);
    if (img == NULL) {
        fprintf(stderr, "Erro ao carregar a imagem. Verifique o caminho.\n");
        return 1;
    }

    // Calcula o tamanho total da imagem em bytes
    size_t tamanho_img = largura * altura * canais;

    // 3. Aloca memória para a nova imagem em escala de cinza
    // A imagem de saída também terá 3 canais (R, G, B), todos com o mesmo valor de cinza
    unsigned char *img_cinza = malloc(tamanho_img);
    if (img_cinza == NULL) {
        fprintf(stderr, "Erro ao alocar memória para a imagem em escala de cinza.\n");
        stbi_image_free(img); // Libera a memória da imagem original antes de sair
        return 1;
    }

    // 4. Itera por cada pixel para aplicar a conversão
    // A imagem é um array 1D, então iteramos de pixel em pixel
    for (unsigned char *p = img, *pg = img_cinza; p != img + tamanho_img; p += canais, pg += canais) {
        // Aplica a fórmula de luminância usando os ponteiros para os canais R, G e B
        // p[0] é R, p[1] é G, p[2] é B
        unsigned char valor_cinza = (unsigned char)(0.299 * p[0] + 0.587 * p[1] + 0.114 * p[2]);

        // Define todos os canais do pixel de saída com o mesmo valor de cinza
        pg[0] = valor_cinza;
        pg[1] = valor_cinza;
        pg[2] = valor_cinza;

        // Se a imagem original tiver um canal alfa (transparência), ele é copiado
        if (canais == 4) {
            pg[3] = p[3];
        }
    }

    // 5. Salva a imagem processada no disco
    // stbi_write_jpg(caminho, largura, altura, canais, dados, qualidade)
    stbi_write_jpg(caminho_saida, largura, altura, canais, img_cinza, 100);

    // --- Fim da Medição de Tempo ---
    clock_t fim = clock();

    // Libera a memória alocada para ambas as imagens. ESSENCIAL em C!
    stbi_image_free(img);
    free(img_cinza);

    // Calcula o tempo de execução em milissegundos
    double tempo_execucao_ms = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000.0;
    
    printf("Imagem convertida com sucesso e salva em '%s'\n", caminho_saida);
    printf("Tempo de execução (sequencial): %.2f ms\n", tempo_execucao_ms);

    return 0;
}