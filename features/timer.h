#pragma once
#include <chrono>

using namespace std::chrono;

template<typename Func>
double measure_time(Func f) {
    auto start = high_resolution_clock::now();
    f();
    auto stop = high_resolution_clock::now();
    return duration<double, std::milli>(stop - start).count();
}