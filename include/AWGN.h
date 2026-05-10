#pragma once

#include <vector>
#include <complex>

using namespace std;

class AWGNChannel {
public:
    static vector<complex<double>>
    addNoise(const vector<complex<double>>& signal);
};