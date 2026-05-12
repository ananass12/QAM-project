#include "../include/Modulator.h"

#include <complex>
#include <vector>
#include <cstdint> 
#include <cmath>

QAMModulator::QAMModulator(int order)
{
    M = order;
}

std::vector<std::complex<double>>QAMModulator::modulate(const std::vector<uint8_t>& bits){ 
    std::vector<std::complex<double>> symbols;

    switch(M){
        case 4: 
            for (int i = 0; i < bits.size(); i += 2){
                double re = (1 - 2 * bits[i]) / sqrt(2);
                double im = (1 - 2 * bits[i + 1]) / sqrt(2);
                symbols.push_back({re, im});
            }
            break;
        case 16: 
            for (int i = 0; i < bits.size(); i += 4){
                double re = (1 - 2 * bits[i]) * (2 * bits[i + 2] + 1);
                double im = (1 - 2 * bits[i + 1]) * (2 * bits[i + 3] + 1);
                symbols.push_back({re / sqrt(10),im / sqrt(10)});
            }
            break;
        case 64:  
            for (int i = 0; i < bits.size(); i += 6){
                double re = (1 - 2 * bits[i]) * (4 * bits[i + 2] + 2 * bits[i + 4] + 1);
                double im = (1 - 2 * bits[i + 1]) * (4 * bits[i + 3] + 2 * bits[i + 5] + 1);
                symbols.push_back({re / sqrt(42), im / sqrt(42)});
            }
            break;
    }
    return symbols;
}