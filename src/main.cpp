#include <iostream>
#include <fstream>
#include <vector>
#include <chrono> // Biblioteca para medir o tempo (ms e us)
#include "../include/VectorSort.h"
#include "../include/AVLTree.h"

// Lê o arquivo gerado pelo Python ou pelo Tinkercad
std::vector<Leitura> carregarArquivo(std::string caminho) {
    std::vector<Leitura> dados;
    std::ifstream file(caminho);
    
    if (!file.is_open()) {
        std::cout << "ERRO: Nao achei o arquivo " << caminho << "\n";
        return dados;
    }

    long ts;
    float temp;
    while (file >> ts >> temp) {
        dados.push_back({ts, temp});
    }
    
    file.close();
    std::cout << ">> Arquivo carregado: " << dados.size() << " leituras.\n";
    return dados;
}

// Função que roda os testes para qualquer estratégia (Polimorfismo)
void rodarTeste(SistemaSensor* sistema, const std::vector<Leitura>& cargaDados) {
    std::cout << "--------------------------------------------------\n";
    std::cout << "Testando: " << sistema->getNomeEstrategia() << "\n";
    std::cout << "--------------------------------------------------\n";

    // 1. Teste de Inserção (Carga pesada)
    auto inicio = std::chrono::high_resolution_clock::now();
    
    for (const auto& leitura : cargaDados) {
        sistema->insert(leitura);
    }
    
    auto fim = std::chrono::high_resolution_clock::now();
    auto duracao = std::chrono::duration_cast<std::chrono::milliseconds>(fim - inicio).count();
    
    std::cout << "Tempo de Insercao: " << duracao << " ms\n";

    // 2. Teste de Consulta (Simula uso real)
    inicio = std::chrono::high_resolution_clock::now();
    
    int consultas = 100;
    for(int i=0; i<consultas; i++) {
        sistema->rangeQuery(20.0, 40.0);
    }

    fim = std::chrono::high_resolution_clock::now();
    duracao = std::chrono::duration_cast<std::chrono::milliseconds>(fim - inicio).count();
    
    std::cout << "Tempo de Consulta (" << consultas << "x): " << duracao << " ms\n";
}

int main() {
    // Carrega dados na memória para o teste ser justo para os dois
    std::string caminhoArquivo = "data/dataset_10k.txt"; // Ou dados_tinkercad.txt
    std::vector<Leitura> dataset = carregarArquivo(caminhoArquivo);

    if (dataset.empty()) return 1;

    // Teste 1: Lista (Vector)
    SistemaSensor* lista = new VectorSort();
    rodarTeste(lista, dataset);
    delete lista;

    std::cout << "\n";

    // Teste 2: Árvore AVL
    SistemaSensor* arvore = new AVLTree();
    rodarTeste(arvore, dataset);
    delete arvore;

    return 0;
}