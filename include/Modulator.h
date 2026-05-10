#pragma once

#include <vector>
#include <complex>

using namespace std;

class QAMModulator {
public:
    QAMModulator(int order);
    vector<complex<double>>
    modulate(const vector<int>& bits);

private:
    int M;
    int bitsPerSymbol;

    complex<double> mapBitsToSymbol(const vector<int>& bits);
};