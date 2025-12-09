#ifndef VECTOR_SORT_H
#define VECTOR_SORT_H

#include "SistemaSensor.h"
#include <algorithm>
#include <vector>

// Implementação da Lista Ordenada usando o vector padrão do C++
// Essa é a estratégia "ruim" que vamos comparar com a AVL
class VectorSort : public SistemaSensor {
private:
    std::vector<Leitura> dados;

public:
    std::string getNomeEstrategia() override {
        return "Lista Ordenada (Vector)";
    }

    // Aqui é o gargalo: Inserção O(N)
    // Para manter ordenado, tenho que achar a posição e empurrar todo o resto para frente
    void insert(Leitura leitura) override {
        // upper_bound faz busca binária para achar onde inserir (rápido)
        auto it = std::upper_bound(dados.begin(), dados.end(), leitura);
        
        // O problema é aqui: o .insert() tem que deslocar a memória
        dados.insert(it, leitura);
    }

    // Remoção também é O(N) porque precisa deslocar elementos para tampar o buraco
    void remove(float temperatura) override {
        // remove_if joga os elementos para o final e retorna o novo fim
        auto it = std::remove_if(dados.begin(), dados.end(), 
            [temperatura](const Leitura& l) {
                return l.temperatura == temperatura;
            });
        
        // Apaga o lixo que sobrou no final
        if (it != dados.end()) {
            dados.erase(it, dados.end());
        }
    }

    void printSorted() override {
        for (const auto& l : dados) {
            std::cout << "[" << l.temperatura << " C] ";
        }
        std::cout << std::endl;
    }

    // Pega os k primeiros (menores)
    std::vector<Leitura> getMin(int k) override {
        std::vector<Leitura> resultado;
        if (dados.empty()) return resultado;

        int limite = std::min((int)dados.size(), k);
        for (int i = 0; i < limite; i++) {
            resultado.push_back(dados[i]);
        }
        return resultado;
    }

    // Pega os k últimos (maiores)
    std::vector<Leitura> getMax(int k) override {
        std::vector<Leitura> resultado;
        if (dados.empty()) return resultado;

        int n = dados.size();
        int limite = std::min(n, k);
        
        // Percorre de trás pra frente
        for (int i = 0; i < limite; i++) {
            resultado.push_back(dados[n - 1 - i]);
        }
        return resultado;
    }

    // Busca por intervalo
    std::vector<Leitura> rangeQuery(float minTemp, float maxTemp) override {
        std::vector<Leitura> resultado;
        
        Leitura lMin = {0, minTemp};
        Leitura lMax = {0, maxTemp};

        // Como está ordenado, uso busca binária para achar o começo e o fim
        auto itInicio = std::lower_bound(dados.begin(), dados.end(), lMin);
        auto itFim = std::upper_bound(dados.begin(), dados.end(), lMax);

        // Copia só o trecho que interessa
        for (auto it = itInicio; it != itFim; ++it) {
            resultado.push_back(*it);
        }
        
        return resultado;
    }

    // A única vantagem do vetor: acesso direto ao meio O(1)
    float median() override {
        if (dados.empty()) return 0.0;
        
        int n = dados.size();
        if (n % 2 != 0) {
            return dados[n / 2].temperatura;
        } else {
            return (dados[n / 2 - 1].temperatura + dados[n / 2].temperatura) / 2.0;
        }
    }
};

#endif