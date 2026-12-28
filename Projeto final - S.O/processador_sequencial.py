import sys
import time
from PIL import Image

def converter_para_escala_de_cinza(imagem):
    """
    Aplica o filtro de escala de cinza em uma imagem.

    Args:
        imagem (PIL.Image.Image): O objeto da imagem a ser processada.

    Returns:
        PIL.Image.Image: A nova imagem em escala de cinza.
    """
    # Obtém as dimensões da imagem
    largura, altura = imagem.size
    
    # Cria uma nova imagem em branco com o mesmo tamanho para o resultado
    nova_imagem = Image.new("RGB", (largura, altura))

    # Itera por cada pixel da imagem, um por um (de forma sequencial)
    for y in range(altura):
        for x in range(largura):
            # Pega os valores RGB do pixel atual
            r, g, b = imagem.getpixel((x, y))
            
            # Aplica a fórmula de luminância para calcular o valor de cinza
            # É importante converter para inteiro, pois os valores de cor são inteiros
            valor_cinza = int(0.299 * r + 0.587 * g + 0.114 * b)
            
            # Define o novo pixel na imagem de resultado com o mesmo valor para R, G e B
            nova_imagem.putpixel((x, y), (valor_cinza, valor_cinza, valor_cinza))
            
    return nova_imagem

def main():
    """
    Função principal que gerencia a execução do script.
    """
    # Verifica se os argumentos de linha de comando foram fornecidos corretamente
    if len(sys.argv) != 3:
        print("Uso: python processador_sequencial.py <imagem_de_entrada> <imagem_de_saida>")
        sys.exit(1)

    # Pega os caminhos dos arquivos a partir dos argumentos
    caminho_entrada = sys.argv[1]
    caminho_saida = sys.argv[2]

    try:
        # Tenta abrir a imagem de entrada
        imagem_original = Image.open(caminho_entrada)
        if imagem_original.mode != 'RGB':
            raise Exception("Desculpe, imagem não está no formato RGB")
    except FileNotFoundError:
        print(f"Erro: O arquivo '{caminho_entrada}' não foi encontrado.")
        sys.exit(1)

    print(f"Processando a imagem '{caminho_entrada}' de forma sequencial...")
    
    # --- Medição de Tempo ---
    # Marca o tempo de início do processamento
    inicio = time.time()

    # Chama a função que executa a conversão
    imagem_processada = converter_para_escala_de_cinza(imagem_original)
    
    # Marca o tempo de fim do processamento
    fim = time.time()
    # --- Fim da Medição de Tempo ---

    # Salva a imagem resultante no caminho especificado
    imagem_processada.save(caminho_saida)

    # Calcula e exibe o tempo total de execução em milissegundos
    tempo_execucao_ms = (fim - inicio) * 1000
    print(f"Imagem convertida com sucesso e salva em '{caminho_saida}'")
    print(f"Tempo de execução (sequencial): {tempo_execucao_ms:.2f} ms")

# Ponto de entrada do script: verifica se ele está sendo executado diretamente
if __name__ == "__main__":
    main()