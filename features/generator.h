#pragma once
#include <vector>
#include <cstdlib>

std::vector<int> generate_array(int n) {
    std::vector<int> v(n);
    for(int i = 0; i < n; i++) {
        v[i] = rand() % 100000;
    }
    return v;
}