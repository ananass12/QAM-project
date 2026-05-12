#pragma once

#include <vector>
#include <complex>
#include <cstdint>

class QAMDemodulator {
public:
    QAMDemodulator(int order);
    std::vector<uint8_t> demodulate( const std::vector<std::complex<double>>& symbols);
private:
    int M;
};