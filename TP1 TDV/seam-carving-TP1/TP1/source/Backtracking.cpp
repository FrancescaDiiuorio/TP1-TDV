#include "Backtracking.h"
#include <iostream>
#include <algorithm>
using namespace std;

namespace {

double calcularCosto(const vector<int>& seq, const vector<vector<double>>& energia) {
    if (seq.empty()) return 1e18; // Valor gigante para ramas invalidas
    double total = 0;
    for (int i = 0; i < seq.size(); i++) {
        total += energia[i][seq[i]];
    }
    return total;
}

double calcularMinEnergiaGlobal(const vector<vector<double>> &energia, int n, int m){
    double res = 0;
    double fila_min = energia[0][0];
    int columna_min = 0;
    for(int i = 0 ; i < m; i++){
        if(energia[0][i] < fila_min){
            fila_min = energia[0][i];
            columna_min = i;
        }
    }
    res += fila_min;
    for(int j = 1; j < n; j++){
        if(columna_min == 0){
            if(columna_min+1 < m){
                double proximo = min(energia[j][columna_min], energia[j][columna_min+1]);
                res += proximo;
                fila_min = proximo;
                if(energia[j][columna_min+1] == proximo){
                    columna_min++;
                }
            }
        }
        else if(columna_min == m-1){
            if(columna_min -1 >= 0){
                double proximo = min(energia[j][columna_min], energia[j][columna_min-1]);
                res+= proximo;
                fila_min = proximo;
                if(energia[j][columna_min-1] == proximo){
                    columna_min--;
                }
            }
        }else{
            double proximo = min({energia[j][columna_min], energia[j][columna_min-1], energia[j][columna_min+1]});
            res+=proximo;
            fila_min = proximo;
            if(energia[j][columna_min-1] == proximo){columna_min--;}
            if(energia[j][columna_min+1] == proximo){ columna_min++;}

        }
    }
    return res;
}

vector<int> SeqminimaEnergia(const vector<int> &SeqActual_1,
                          const vector<int> &SeqActual_2,
                          const vector<int> &SeqActual_3,
                          const vector<vector<double>>& energia) {

    int n = SeqActual_1.size();

    double energia_1 = calcularCosto(SeqActual_1, energia);
    double energia_2 = calcularCosto(SeqActual_2, energia);
    double energia_3 = calcularCosto(SeqActual_3, energia);

    double minEnergia = min({energia_1, energia_2, energia_3});

    if (minEnergia == energia_1) return SeqActual_1;
    if (minEnergia == energia_2) return SeqActual_2;
    return SeqActual_3;
}

} // namespace

vector<int> backtrackingAUX(const vector<vector<double>> & energia, vector<int> seqActual, double minEnergiaGlobal, int filaActual, int columnaActual, double costo_acumulado_actual){
    int n = energia.size();
    int m = energia[0].size();
    vector<int> res(m);
    
    if(filaActual == n){
        return seqActual;
    }
    else{
        seqActual.push_back(columnaActual);
        costo_acumulado_actual += energia[filaActual][columnaActual];
        if(costo_acumulado_actual <= minEnergiaGlobal){

            // Sigo en la misma columna
            vector<int> SeqActual_1 = seqActual;
            // SeqActual_1.push_back(columnaActual);
            SeqActual_1 = backtrackingAUX(energia, SeqActual_1, minEnergiaGlobal, filaActual + 1, columnaActual, costo_acumulado_actual);

            // Bajo a la diagonal izquierda, si no me paso de rango de columnas (rama valida)
            vector<int> SeqActual_2 = {};
            if(columnaActual >= 1){
                SeqActual_2 = seqActual;
                //SeqActual_2.push_back(columnaActual - 1);
                SeqActual_2 = backtrackingAUX(energia, SeqActual_2,minEnergiaGlobal, filaActual + 1, columnaActual - 1, costo_acumulado_actual);
            }

            // Bajo a la diagonal derecha
            vector<int> SeqActual_3 = {};
            if(columnaActual < m - 1){ 
                SeqActual_3 = seqActual;
                //SeqActual_3.push_back(columnaActual + 1);
                SeqActual_3 = backtrackingAUX(energia, SeqActual_3,minEnergiaGlobal, filaActual + 1, columnaActual + 1, costo_acumulado_actual);
            }
            res = SeqminimaEnergia(SeqActual_1, SeqActual_2, SeqActual_3, energia);
            return res;

        }else{
            return {};
        }
    }
}

vector<int> encontrarSeamBacktracking(const vector<vector<double>>& energia) {

    int n = energia.size();
    int m = energia[0].size();
    double minEnergiaGlobal = calcularMinEnergiaGlobal(energia, n, m);

    vector<int> mejorSeam = {};

    for(int i = 0; i < m; i++){
        vector<int> seq_actual = backtrackingAUX(energia, {}, minEnergiaGlobal, 0, i, 0);
        double energiaActual = calcularCosto(seq_actual, energia);
        
        if (energiaActual <= minEnergiaGlobal) {
            minEnergiaGlobal = energiaActual;
            mejorSeam = seq_actual;
        }
    }
    return mejorSeam;


}
