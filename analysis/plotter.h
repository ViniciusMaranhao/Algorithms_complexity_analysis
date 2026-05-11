#pragma once
#include <vector>
#include <fstream>
#include <string>

void save_data(const std::vector<int>& n,
               const std::vector<double>& tempo,
               const std::string& filename) {

    std::ofstream file(filename);

    file << "n,tempo\n";

    for (size_t i = 0; i < n.size(); i++) {
        file << n[i] << "," << tempo[i] << "\n";
    }

    file.close();
}