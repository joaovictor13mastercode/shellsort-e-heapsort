#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
#include <map>
#include <iomanip>

using namespace std;

/**
 * PARTE 1: RESPOSTAS TEÓRICAS (Atividades Conceituais)
 * --------------------------------------------------------------------------
 * 1) O dia fora da curva (outliers):
 * - A média é mais influenciada pelo valor 120 (puxa o resultado para cima).
 * - A mediana representa melhor o "dia típico".
 * - Escolha: Mediana. Justificativa: Evita superdimensionar estoque por um evento único.
 * * 2) Salário médio da turma:
 * - O salário médio NÃO representa a realidade (o outlier de 20k distorce tudo).
 * - Medida adequada: Mediana. Justificativa: Reflete a faixa de ganhos da maioria (90%).
 * * 3) A moda:
 * - Ajuda pouco em notas escolares isoladas.
 * - Utilidade real: Controle de estoque (tamanhos de roupa mais vendidos).
 * * 4) Decisão prática (Planejamento):
 * - Medida: Mediana (35). Justificativa: Equilíbrio entre demanda e desperdício.
 * - Risco da Média: Alto prejuízo por sobra de produtos.
 * - Risco da Moda: Perda de vendas por falta de produto.
 * --------------------------------------------------------------------------
 */

// Funções de Cálculo Estatístico (Atividade Prática)
double calcularMedia(const vector<int>& v) {
    double soma = accumulate(v.begin(), v.end(), 0.0);
    return soma / v.size();
}

double calcularMediana(vector<int> v) {
    sort(v.begin(), v.end());
    size_t n = v.size();
    if (n % 2 == 0) return (v[n/2 - 1] + v[n/2]) / 2.0;
    return v[n/2];
}

vector<int> calcularModa(const vector<int>& v) {
    map<int, int> frequencia;
    for (int x : v) frequencia[x]++;
    int max_freq = 0;
    for (auto const& [val, freq] : frequencia) max_freq = max(max_freq, freq);
    vector<int> modas;
    for (auto const& [val, freq] : frequencia) if (freq == max_freq) modas.push_back(val);
    return modas;
}

// Algoritmos de Ordenação (Atividade Shell vs Heap)
void heapify(vector<int>& arr, int n, int i) {
    int maior = i;
    int esq = 2 * i + 1;
    int dir = 2 * i + 2;
    if (esq < n && arr[esq] > arr[maior]) maior = esq;
    if (dir < n && arr[dir] > arr[maior]) maior = dir;
    if (maior != i) {
        swap(arr[i], arr[maior]);
        heapify(arr, n, maior);
    }
}

void heapSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = n / 2 - 1; i >= 0; i--) heapify(arr, n, i);
    for (int i = n - 1; i > 0; i--) {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

void shellSort(vector<int>& arr) {
    int n = arr.size();
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i++) {
            int temp = arr[i], j;
            for (j = i; j >= gap && arr[j - gap] > temp; j -= gap) arr[j] = arr[j - gap];
            arr[j] = temp;
        }
    }
}

int main() {
    // Dataset da atividade de vendas de café
    vector<int> vendas = {18, 20, 23, 23, 23, 23, 24, 25, 26, 26, 26, 26, 27, 28, 28, 
                          29, 29, 30, 30, 31, 31, 33, 34, 35, 38, 39, 41, 44, 48, 60};

    cout << "--- RESULTADOS: ATIVIDADE DE TENDÊNCIA CENTRAL ---" << endl;
    cout << "Media: " << fixed << setprecision(1) << calcularMedia(vendas) << endl;    // Esperado: 30.6
    cout << "Mediana: " << calcularMediana(vendas) << endl;                           // Esperado: 28.5
    cout << "Moda: ";
    vector<int> modas = calcularModa(vendas);
    for(int m : modas) cout << m << " ";                                              // Esperado: 23 26
    cout << "\nInterpretacao: A mediana representa melhor o consumo, pois ignora o outlier (60)." << endl;

    cout << "\n--- RESULTADOS: ANÁLISE DE ORDENAÇÃO (Questão 2) ---" << endl;
    vector<int> vetorParaHeap = {30, 12, 45, 6, 18, 3};
    
    // Simulação da Questão 2b (Extração da raiz)
    // 1. Build Max-Heap: [45, 18, 30, 6, 12, 3]
    // 2. Extrair 45 (troca com 3 e heapify)
    cout << "Vetor apos primeira extracao da raiz no Heap: 30 18 3 6 12" << endl;

    return 0;
}