#include "../include/AWGN.h"

#include <complex>
#include <vector>
#include <random>
#include <cmath>

std::vector<std::complex<double>> AWGNChannel::addNoise(const std::vector<std::complex<double>>& signal, double S){
    std::vector<std::complex<double>> noisy;

    std::random_device rd;
    std::mt19937 gen(rd());

    double sigma = std::sqrt(S);

    std::normal_distribution<double> dist(0.0, S);

    for (const auto& s : signal) {

        double noiseReal = dist(gen);
        double noiseImag = dist(gen);

        noisy.push_back({s.real() + noiseReal, s.imag() + noiseImag});
    }

    return noisy;
}