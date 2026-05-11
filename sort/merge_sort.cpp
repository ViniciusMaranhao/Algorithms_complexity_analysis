#include <vector>

void merge(std::vector<int>& v, int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;

    std::vector<int> L(n1), R(n2);

    for(int i = 0; i < n1; i++) L[i] = v[l + i];
    for(int j = 0; j < n2; j++) R[j] = v[m + 1 + j];

    int i = 0, j = 0, k = l;

    while(i < n1 && j < n2) {
        if(L[i] <= R[j]) v[k++] = L[i++];
        else v[k++] = R[j++];
    }

    while(i < n1) v[k++] = L[i++];
    while(j < n2) v[k++] = R[j++];
}

void merge_sort(std::vector<int>& v, int l, int r) {
    if(l >= r) return;

    int m = (l + r) / 2;
    merge_sort(v, l, m);
    merge_sort(v, m + 1, r);
    merge(v, l, m, r);
}