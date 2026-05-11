#include <vector>

int binary_search(const std::vector<int>& v, int target) {
    int left = 0, right = v.size() - 1;

    while(left <= right) {
        int mid = (left + right) / 2;

        if(v[mid] == target) return mid;
        else if(v[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}