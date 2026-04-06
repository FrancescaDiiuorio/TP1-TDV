#include "FuerzaBruta.h"
#include <iostream>
#include <algorithm>
using namespace std;




double calcularCosto(const vector<int>& seq, const vector<vector<double>>& energia) {
    if (seq.empty()) return 1e18; // Valor gigante para ramas invalidas
    double total = 0;
    for (int i = 0; i < seq.size(); i++) {
        total += energia[i][seq[i]];
    }
    return total;
}

// 0 1       n
//[1,3, ... ,4] 
//[9,3, ... ,2]
//[1,2, ... ,1]
//[1,2, ... ,1]

// n filas
// m columnas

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

vector<int> FuerzaBrutaAUX(const vector<vector<double>>& energia, vector<int> SeqActual, int filaActual, int columnaActual){
    //Tamano de la matriz nxm
    int n = energia.size();
    int m = energia[0].size();
    vector<int> res(n);
    SeqActual.push_back(columnaActual);
    
    if (filaActual == n-1) {return SeqActual;}


    else 
    {
        // Sigo en la misma columna
        vector<int> SeqActual_1 = SeqActual;
        SeqActual_1.push_back(columnaActual);
        SeqActual_1 = FuerzaBrutaAUX(energia, SeqActual_1, filaActual + 1, columnaActual);

        // Bajo a la diagonal izquierda, si no me paso de rango de columnas (rama valida)
        vector<int> SeqActual_2 = {};
        if(columnaActual >= 1){
            SeqActual_2 = SeqActual;
            SeqActual_2.push_back(columnaActual - 1);
            SeqActual_2 = FuerzaBrutaAUX(energia, SeqActual_2, filaActual + 1, columnaActual - 1);
        }

        // Bajo a la diagonal derecha
        vector<int> SeqActual_3 = {};
        if(columnaActual < m - 1){ 
            SeqActual_3 = SeqActual;
            SeqActual_3.push_back(columnaActual + 1);
            SeqActual_3 = FuerzaBrutaAUX(energia, SeqActual_3, filaActual + 1, columnaActual + 1);
        }

        res = SeqminimaEnergia(SeqActual_1, SeqActual_2, SeqActual_3, energia);

        return res;

    }    
}

vector<int> encontrarSeamFuerzaBruta(const vector<vector<double>>& energia) {

    //Tamano de la matriz nxm
    int m = energia[0].size();
    vector<int> mejorSeam;
    double minEnergiaGlobal = 1e18;

    //Ejecutamos FB para cada arbol
    for (int i = 0; i < m; i++)
    {
        //Sequencia actual
        vector<int> res = FuerzaBrutaAUX(energia, {}, 0, i);

        double energiaActual = calcularCosto(res, energia);
        
        if (energiaActual < minEnergiaGlobal) {
            minEnergiaGlobal = energiaActual;
            mejorSeam = res;

        }
    }
    
    return mejorSeam;
}

