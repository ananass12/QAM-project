#pragma once

#include <vector>
#include <complex>

using namespace std;

class QAMDemodulator {
public:
    QAMDemodulator(int order);
    vector<int>
    demodulate(const vector<complex<double>>& symbols);

private:
    int M;
    int bitsPerSymbol;

    vector<complex<double>> constellation;
    vector<vector<int>> bitMapping;
};