#include <iostream>
#include <vector>
#include <fstream>
#include <ctime>
#include "../headers/Grafos.hpp"
#include "../headers/Heuristicas.hpp" 

using namespace std;

#define endl '\n'

// Maior n testado nas heurísticas (sobrescreva com -DN_MAX=... para testes rápidos)
#ifndef N_MAX
#define N_MAX 100000
#endif

// Saída na pasta lida por generate_graphs/main.py; o executável roda a partir da raiz do repositório (make run)
#ifndef DATA_DIR
#define DATA_DIR "datas/"
#endif

int main() {
    srand(time(NULL));

    ofstream json_greedy(DATA_DIR "greedy.json");
    ofstream json_nn(DATA_DIR "nn.json");
    ofstream json_enum(DATA_DIR "enumeration.json");

    if (!json_greedy || !json_nn || !json_enum) {
        cerr << "Erro: nao foi possivel abrir os arquivos em " DATA_DIR " (rode a partir da raiz do repositorio)" << endl;
        return 1;
    }

    json_greedy << "[\n"; json_nn << "[\n";
    bool primeiro_registro = true;

    for (int n = 25; n <= N_MAX; n+=25) {
        vector<double> tempos_greedy(10), tempos_nn(10);
        vector<int> custos_greedy(10), custos_nn(10);

        for (int i = 0; i < 10; i++) {
            // Gera o grafo único na main
            Grafo g_original(n, "grafo_aleatorio", false, true); 
            int peso_original = g_original.gerar_grafo_aleatorio(n, n * 2);

	    int quant_impares = (g_original.get_vertices_impares()).size();
	    if(quant_impares == 0) {
		i--; 
		continue;
	    }
            auto [tempo_g, custo_g] = Greedy(g_original);
            tempos_greedy[i] = tempo_g;
            custos_greedy[i] = peso_original+custo_g;

            auto [tempo_nn, custo_nn] = Nearest_Neighbor(g_original);
            tempos_nn[i] = tempo_nn;
            custos_nn[i] = peso_original + custo_nn;
        }

	//Escrita no Json Greedy

       if (!primeiro_registro) json_greedy << ",\n";
        json_greedy << "  {\n";
        json_greedy << "    \"n_vertices\": " << n << ",\n";
        json_greedy << "    \"tempos_ms\": [";
        for (size_t j = 0; j < tempos_greedy.size(); j++) {
            json_greedy << tempos_greedy[j] << (j < tempos_greedy.size() - 1 ? ", " : "");
        }
        json_greedy << "],\n";
        json_greedy << "    \"custos_ciclo\": [";
        for (size_t j = 0; j < custos_greedy.size(); j++) {
            json_greedy << custos_greedy[j] << (j < custos_greedy.size() - 1 ? ", " : "");
        }
        json_greedy << "]\n  }";

        //Escrita no Json Nearest Neighbor
        if (!primeiro_registro) json_nn << ",\n";
        json_nn << "  {\n";
        json_nn << "    \"n_vertices\": " << n << ",\n";
        json_nn << "    \"tempos_ms\": [";
        for (size_t j = 0; j < tempos_nn.size(); j++) {
            json_nn << tempos_nn[j] << (j < tempos_nn.size() - 1 ? ", " : "");
        }
        json_nn << "],\n";
        json_nn << "    \"custos_ciclo\": [";
        for (size_t j = 0; j < custos_nn.size(); j++) {
	    json_nn << custos_nn[j] << (j < custos_nn.size() - 1 ? ", " : "");
        }
        json_nn << "]\n  }";

        primeiro_registro = false;
    }
    json_greedy << "\n]\n"; json_nn << "\n]\n";
    json_greedy.close(); json_nn.close();

    json_enum << "[\n";
    bool primeiro_registro_enum = true;

    for(int n = 25; n <= 75; n+=25) {
        vector<double> tempos_enum(10);
        vector<int> custos_enum(10);

        for(int i = 0; i < 10; i++) {
            Grafo g_original(n, "grafo_aleatorio", false, true); 
            int peso_original = g_original.gerar_grafo_aleatorio(n, n * 2);
            
            int quant_impares = (g_original.get_vertices_impares()).size();
            
            if(quant_impares > MaxImpar || quant_impares == 0) { 
		    i--; 
		    continue;
	    }

            auto [tempo_e, custo_e] = Enumeration(g_original);
            tempos_enum[i] = tempo_e;
            custos_enum[i] = peso_original + custo_e;
        }

        // Escrita no Json Enumeration
        if (!primeiro_registro_enum) json_enum << ",\n";
        json_enum << "  {\n";
        json_enum << "    \"n_vertices\": " << n << ",\n";
        json_enum << "    \"tempos_ms\": [";
        for (size_t j = 0; j < tempos_enum.size(); j++) {
            json_enum << tempos_enum[j] << (j < tempos_enum.size() - 1 ? ", " : "");
        }
        json_enum << "],\n";
        json_enum << "    \"custos_ciclo\": [";
        for (size_t j = 0; j < custos_enum.size(); j++) {
            json_enum << custos_enum[j] << (j < custos_enum.size() - 1 ? ", " : "");
        }
        json_enum << "]\n  }";

        primeiro_registro_enum = false;
    }
    
    json_enum << "\n]\n";
    json_enum.close();

    cout << "Arquivos de resultado gerados com sucesso." << endl;
    return 0;
}
