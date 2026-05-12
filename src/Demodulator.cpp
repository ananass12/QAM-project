#include "../include/Demodulator.h"

#include <complex>
#include <vector>
#include <cstdint> 
#include <cmath> 

QAMDemodulator::QAMDemodulator(int order)
{
    M = order;
}

std::vector<uint8_t> QAMDemodulator::demodulate(const std::vector<std::complex<double>>& symbols){
    std::vector<uint8_t> bits;

    switch(M){
        case 4: 
            for (auto s : symbols){
                bits.push_back(s.real() < 0);
                bits.push_back(s.imag() < 0);
            }
            break;
        case 16:  
            for (auto s : symbols){
                double r = s.real() * sqrt(10);
                double im = s.imag() * sqrt(10);
                bits.push_back(r < 0);
                bits.push_back(im < 0);
                bits.push_back(abs(r) > 2);
                bits.push_back(abs(im) > 2);
            }
            break;
        case 64: 
            for (auto s : symbols){
                double r = s.real() * sqrt(42);
                double im = s.imag() * sqrt(42);
                bits.push_back(r < 0);
                bits.push_back(im < 0);
                int amp_r = round(abs(r));
                int amp_im = round(abs(im));
                bits.push_back(amp_r > 4);
                bits.push_back(amp_im > 4);
                bits.push_back((amp_r % 4) == 3);
                bits.push_back((amp_im % 4) == 3);
            }
            break;
    }
    return bits;
}