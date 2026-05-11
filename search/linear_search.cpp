#include <vector>

int linear_search(const std::vector <int> & v, int target) {
    for(size_t i = 0; i < v.size(); i++) {
        if(v[i] == target) return i;
    }
    return -1;
}