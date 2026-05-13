#include "../include/Modulator.h"
#include "../include/Demodulator.h"
#include "../include/AWGN.h"

#include <vector>
#include <iostream>
#include <fstream>
#include <random>
#include <cstdlib>
#include <cstdint>

double calculateBER(const std::vector<uint8_t>& tx, const std::vector<uint8_t>& rx){
    int errors = 0;

    for (size_t i = 0; i < tx.size(); ++i) {
        if (tx[i] != rx[i]) {
            errors++;
        }
    }

    return (double)errors / tx.size();
}

int main(){

    printf("Выберите порядок модуляции: 4 - QPSK, 16 - QAM16, 64 - QAM64:  ");
    int M;
    std::cin >> M;

    if (M != 4 && M != 16 && M != 64) {
        std::cout << "Такой тип модуляции не поддерживается\n";
        return 1;
    }

    int modulation_order = log2(M);

    int numBits = 100002;

    std::vector<uint8_t> bits(numBits);

    for (int i = 0; i < numBits; i++){
       bits[i] = rand() % 2;
    }

    std::vector<double> noiseLevels = {0.001, 0.003, 0.01, 0.025, 0.05, 0.075, 0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1.0};

    QAMModulator modulator(modulation_order);
    QAMDemodulator demodulator(modulation_order);

    std::string fileName;

    if (M == 4)
        fileName = "../results/QAM4.txt";

    else if (M == 16)
        fileName = "../results/QAM16.txt";

    else
        fileName = "../results/QAM64.txt";

    std::ofstream file(fileName);

    for (double noise: noiseLevels) {
        auto txSymbols = modulator.modulate(bits);
        auto noisySymbols = AWGNChannel::addNoise(txSymbols, noise);
        auto rxBits = demodulator.demodulate(noisySymbols);
        double ber = calculateBER(bits, rxBits);

        file << noise << " " << ber << "\n";

        std::cout << "Значение шума " << noise << " | BER " << ber << std::endl;
    }
    file.close();

    return 0;
}