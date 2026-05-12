#pragma once

#include <vector>
#include <complex>
#include <cstdint>

class QAMModulator {
public:
    QAMModulator(int order);
    std::vector<std::complex<double>> modulate(const std::vector<uint8_t>& bits);
private:
    int M;
};