# Otimização de Sistemas de Monitoramento IoT: Vetor vs. Árvore AVL

Este projeto implementa e compara duas estratégias de armazenamento de dados para sensores industriais, visando resolver gargalos de performance em sistemas de alta frequência.

## 📋 Sobre o Projeto

Uma empresa de automação industrial enfrenta problemas de escalabilidade com seu sistema atual baseado em listas ordenadas. Conforme o número de sensores cresce, a inserção de dados torna-se lenta, travando o sistema.

Este trabalho propõe e valida uma nova arquitetura baseada em **Árvores Binárias Balanceadas (AVL)**, comparando-a com a abordagem legada (**Lista Ordenada/Vector**) através de benchmarks rigorosos.

### Funcionalidades Implementadas
O sistema suporta as operações:
- **Insert:** Inserção de novas leituras de temperatura.
- **Remove:** Remoção de dados por valor.
- **Range Query:** Consulta de leituras em um intervalo de temperatura (ex: 20°C a 40°C).
- **Median:** Cálculo estatístico da mediana das temperaturas.
- **Integração IoT:** Capacidade de importar dados reais de sensores (Arduino/Tinkercad).

---

## 🚀 Como Executar

### Pré-requisitos
- Compilador C++ (G++ ou MinGW)
- Python 3.12.3 (para gerar dados de teste)

### Passo 1: Gerar o Dataset
Execute o script Python para criar um arquivo com 100.000 leituras simuladas:
```bash
python tools/gerar_dados.py