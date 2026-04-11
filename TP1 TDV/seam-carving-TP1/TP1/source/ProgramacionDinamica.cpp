#include "ProgramacionDinamica.h"
#include <iostream>
#include <algorithm>
using namespace std;

namespace {


} // namespace

double PD_AUX(const vector<vector<double>> & energia, int filaActual, int columnaActual, vector<vector<double>> &memo, vector<vector<int>> &padres){
    int n = energia.size();
    int m = energia[0].size();
    vector<int> res(m);
    
    if(filaActual == n-1){
        return energia[filaActual][columnaActual];
    }

    // Chequeamos si ya calculamos el subcamino de menor energia
    if(memo[filaActual][columnaActual] != -1){
        return memo[filaActual][columnaActual];

    }
    else{

            // Sigo en la misma columna
            double recto_abajo = PD_AUX(energia, filaActual + 1, columnaActual, memo, padres);

            // Bajo a la diagonal izquierda, si no me paso de rango de columnas (rama valida)
            double izq = 1e18;
            if(columnaActual >= 1){
                izq = PD_AUX(energia, filaActual + 1, columnaActual - 1, memo, padres);
            }

            // Bajo a la diagonal derecha
            double der = 1e18;
            if(columnaActual < m - 1){ 
                der = PD_AUX(energia, filaActual + 1, columnaActual + 1, memo, padres);
            }

            // Buscamos subcamino con menor energia 
            double minEnergia = min({recto_abajo, izq, der});
            memo[filaActual][columnaActual] = energia[filaActual][columnaActual] + minEnergia;
            

            if (minEnergia == recto_abajo) padres[filaActual][columnaActual] = columnaActual;
            else if (minEnergia == izq) padres[filaActual][columnaActual] = columnaActual - 1;
            else{
                padres[filaActual][columnaActual] = columnaActual + 1;
            }
            return memo[filaActual][columnaActual];
            
    }
}

vector<int> encontrarSeamPD(const vector<vector<double>>& energia) {
   
    int n = energia.size();
    int m = energia[0].size();

    // Matriz memo que guarda en la posicion (i,j) la menor energia acumulada hasta esa posicion.
    vector<vector<double>> memo(n, vector<double>(m,-1));

    // Matriz que segun la columna por la que arranquemos, nos dicta el camino a seguir para conseguir el camino minimo posible. 
    vector<vector<int>> matriz_padres(n, vector<int>(m,-1));

    vector<int> mejorSeam = {};
    double minEnergiaGlobal = 1e18;
    for(int i = 0; i < m; i++){
        double minima_energia_total = PD_AUX(energia, 0, i, memo, matriz_padres);
        if(minima_energia_total <= minEnergiaGlobal){
            minEnergiaGlobal = minima_energia_total;
        }
        
    }
    int i;
    bool lo_encontre = false;
    while(i < m && !lo_encontre){
        if(memo[0][i] == minEnergiaGlobal){
            mejorSeam.push_back(i);
            lo_encontre = true;
        }else{
            i++;
        }
        
    }
    for(int j = 0; j < n-1; j++){
        mejorSeam.push_back(matriz_padres[j][i]);
        i = matriz_padres[j][i];
        
    }
    return mejorSeam;
    
}





