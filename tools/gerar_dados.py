# Arquivo: gerar_dados.py
import random

QTD_DADOS = 100000  # Começamos com 10 mil. Depois testamos 100 mil.
NOME_ARQUIVO = "data/dataset_10k.txt" # Ajuste o caminho se rodar de outro lugar

print(f"Gerando {QTD_DADOS} leituras em {NOME_ARQUIVO}...")

with open(NOME_ARQUIVO, "w") as f:
    for i in range(QTD_DADOS):
        # Simula temperatura entre 10.0 e 80.0 graus
        temp = round(random.uniform(10.0, 80.0), 2)
        # Formato: TIMESTAMP TEMPERATURA
        f.write(f"{i} {temp}\n")

print("Concluido!")