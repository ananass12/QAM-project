#pragma once

#include <vector>
#include <complex>

class AWGNChannel {
public:
    static std::vector<std::complex<double>> addNoise(const std::vector<std::complex<double>>& signal, double S);
};