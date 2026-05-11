#include <iostream>
#include <vector>
#include <algorithm> 

#include "features/timer.h"
#include "features/generator.h"
#include "analysis/complexity_fit.h"
#include "analysis/plotter.h"


void insertion_sort(std::vector<int>& v);
void merge_sort(std::vector<int>& v, int l, int r);
int linear_search(const std::vector<int>& v, int target);
int binary_search(const std::vector<int>& v, int target);


void test_sort(void (*sort_func)(std::vector<int>&),
               const std::string& name) {

    std::vector<int> sizes = {5000, 10000, 20000, 50000};
    std::vector<double> times;

    for(int n : sizes) {
        double total = 0;

        for(int i = 0; i < 5; i++) {
            auto v = generate_array(n);

            double t = measure_time([&]() {
                sort_func(v);
            });

            total += t;
        }

        times.push_back(total / 5.0);
        std::cout << name << " n=" << n << " tempo=" << times.back() << " ms\n";
    }

    std::string result = best_fit(sizes, times);
    std::cout << "Melhor ajuste (" << name << "): " << result << "\n\n";

    save_data(sizes, times, name + ".csv");
}


void test_merge_sort() {
    std::vector<int> sizes = {5000, 10000, 20000, 50000};
    std::vector<double> times;

    for(int n : sizes) {
        double total = 0;

        for(int i = 0; i < 5; i++) {
            auto v = generate_array(n);

            double t = measure_time([&]() {
                merge_sort(v, 0, v.size() - 1);
            });

            total += t;
        }

        times.push_back(total / 5.0);
        std::cout << "merge_sort n=" << n << " tempo=" << times.back() << " ms\n";
    }

    std::string result = best_fit(sizes, times);
    std::cout << "Melhor ajuste (merge_sort): " << result << "\n\n";

    save_data(sizes, times, "merge_sort.csv");
}


void test_linear_search() {
    std::vector<int> sizes = {5000, 10000, 20000, 50000};
    std::vector<double> times;

    for(int n : sizes) {
        double total = 0;

        for(int i = 0; i < 5; i++) {
            auto v = generate_array(n);
            int target = v[n / 2]; // valor existente

            double t = measure_time([&]() {
                linear_search(v, target);
            });

            total += t;
        }

        times.push_back(total / 5.0);
        std::cout << "linear_search n=" << n << " tempo=" << times.back() << " ms\n";
    }

    std::string result = best_fit(sizes, times);
    std::cout << "Melhor ajuste (linear_search): " << result << "\n\n";

    save_data(sizes, times, "linear_search.csv");
}


void test_binary_search() {
    std::vector<int> sizes = {5000, 10000, 20000, 50000};
    std::vector<double> times;

    for(int n : sizes) {
        double total = 0;

        for(int i = 0; i < 5; i++) {
            auto v = generate_array(n);

            std::sort(v.begin(), v.end()); // necessário
            int target = v[n / 2];

            double t = measure_time([&]() {
                binary_search(v, target);
            });

            total += t;
        }

        times.push_back(total / 5.0);
        std::cout << "binary_search n=" << n << " tempo=" << times.back() << " ms\n";
    }

    std::string result = best_fit(sizes, times);
    std::cout << "Melhor ajuste (binary_search): " << result << "\n\n";

    save_data(sizes, times, "binary_search.csv");
}


int main() {

    std::cout << "==== TESTE DE ORDENACAO ====\n\n";

    test_sort(insertion_sort, "insertion_sort");
    test_merge_sort();

    std::cout << "==== TESTE DE BUSCA ====\n\n";

    test_linear_search();
    test_binary_search();

    return 0;
}