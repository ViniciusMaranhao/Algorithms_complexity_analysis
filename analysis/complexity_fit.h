#pragma once
#include <vector>
#include <cmath>   
#include <string>
#include <limits>  

std::string best_fit(const std::vector<int>& n, const std::vector<double>& t) {
    std::vector<std::vector<double>> f(4);

    // Funções teóricas
    for(size_t i = 0; i < n.size(); i++) {
        f[0].push_back(n[i]);                     
        f[1].push_back(log(n[i]));               
        f[2].push_back(n[i] * log(n[i]));         
        f[3].push_back(n[i] * n[i]);            
    }

    double best = 1e18;
    int idx = 0;

    for(int k = 0; k < 4; k++) {
        // calcular constante c (mínimos quadrados)
        double num = 0, den = 0;

        for(size_t i = 0; i < n.size(); i++) {
            num += t[i] * f[k][i];
            den += f[k][i] * f[k][i];
        }

        double c = num / den;

        // calcular erro
        double err = 0;
        for(size_t i = 0; i < n.size(); i++) {
            double model = c * f[k][i];
            err += pow(t[i] - model, 2);
        }

        if(err < best) {
            best = err;
            idx = k;
        }
    }

    std::string names[] = {"O(n)", "O(log n)", "O(n log n)", "O(n²)"};
    return names[idx];
}