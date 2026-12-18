# Carteiro Chinês: exato vs. heurísticas

Trabalho final de **Teoria e Aplicações em Grafos** (Ciência da Computação, UFPI), feito em equipe.

O problema do carteiro chinês pede o menor passeio fechado que percorre todas as arestas de um grafo. Quando o grafo tem vértices de grau ímpar, é preciso duplicar caminhos entre eles. A etapa cara é escolher **como emparelhar os vértices ímpares**. Este projeto compara três estratégias para esse emparelhamento:

| Estratégia | Arquivo | Ideia |
| :--- | :--- | :--- |
| Enumeração | `src/Enumeration.cpp` | Testa todos os emparelhamentos perfeitos. Resultado ótimo, custo $(k-1)!!$ para $k$ ímpares (limitado a `MaxImpar = 20`). |
| Gulosa | `src/Greedy.cpp` | Escolhe sempre o par de menor distância ainda disponível. |
| Vizinho mais próximo | `src/Nearest_Neighbor.cpp` | Liga cada vértice ímpar ao ímpar livre mais próximo. |

## Experimento

- Grafos aleatórios com $n$ vértices e $2n$ arestas (`Grafo::gerar_grafo_aleatorio`).
- Heurísticas: $n = 25, 50, \dots, 100\,000$, com 10 grafos por tamanho.
- Enumeração: $n = 25, 50, 75$, apenas em grafos com até 20 vértices ímpares.
- Para cada execução são registrados o tempo (ms) e o custo total do ciclo. Os resultados ficam em `datas/*.json`.
- `generate_graphs/` gera os gráficos de `graphs/` (Matplotlib) e ajusta uma regressão baseada na aproximação de Stirling para o duplo fatorial ([documentação](generate_graphs/reg_super_fat/super_fat_doc.md)).

<p align="center">
  <img src="graphs/title/08_custo_recorte_tres_abordagens.png" width="48%" />
  <img src="graphs/title/04_tempo_global_log.png" width="48%" />
</p>

## Como rodar

```bash
make            # compila src/*.cpp (g++ -O3 -std=c++17)
make run        # roda os experimentos e grava os JSON em datas/
pip install -r requirements.txt
make plot       # gera os gráficos em graphs/ a partir de datas/
make pipeline   # run + plot
```

Rode a partir da raiz do repositório. A execução completa vai até $n = 100\,000$ e é demorada. Para um teste rápido, limite o tamanho máximo:

```bash
g++ -O3 -std=c++17 -DN_MAX=500 src/*.cpp -o carteiro_chines && ./carteiro_chines
```

`make run` sobrescreve os JSON de `datas/`. As pastas `graphs/title/` e `graphs/not_title/` guardam as versões dos gráficos usadas no relatório.

## Estrutura

```
src/              implementação do grafo e das três estratégias
headers/          Grafos.hpp, Heuristicas.hpp
datas/            resultados dos experimentos (JSON)
generate_graphs/  scripts Python dos gráficos e da regressão
graphs/           gráficos gerados (com e sem título)
```

Veja também [Grafos](https://github.com/hanrri/Grafos), a biblioteca de grafos em C++ que inclui um solver do carteiro chinês.

## Licença

[MIT](LICENSE)
