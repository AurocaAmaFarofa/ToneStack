#include <iostream>
#include <cmath>
#include <vector>
#include <random>
#include <algorithm>
#include <cstdint>
#include <cstdio>

void pluck(std::vector<float>& out, double amostrasporsegundo, double frequencia, int comeco, int duracao);

double gerarRandom(double min, double max);

void escreverWav();

int main() {
    std::vector<float> amostras(44100, 0.0f);
    pluck(amostras, 44100, 220, 0, 1);
}

double gerarRandom(double min, double max){
    static std::random_device rd;
    static std::mt19937 gen(rd());

    std::uniform_real_distribution<double> dis(min, max);
    return dis(gen);
}

void escreverWav(const char* path, const std::vector<float>& s, int sr) {
    FILE* f = std::fopen(path, "wb");

    
}

void pluck(std::vector<float>& out, double amostrasporsegundo, double frequencia, int comeco, int duracao) {

    if (frequencia <= 0){
        return;
    }

    int periodoInt = static_cast<int>(std::round(amostrasporsegundo / frequencia));

    if (periodoInt < 2){
        return;
    }

    std::vector<float> buffer(periodoInt);
    for (int i = 0; i < periodoInt; i++)
    {
        double numeroRandom = gerarRandom(0.0, 1.0);
        buffer[i] = numeroRandom * 2 - 1;
    }

    double startIdx = std::floor(comeco * amostrasporsegundo);

    double a = std::floor(duracao * amostrasporsegundo);
    double b = out.size() - startIdx;

    int startIdxInt = static_cast<int>(std::round(startIdx));

    if (startIdx < 0) return;

    double len = std::min(a, b);

    int idx = 0;

    for (int i = 0; i < len; i++)
    {
        int proximo = (idx + 1) % periodoInt;
        float sample = buffer[idx];

        buffer[idx] = 0.996 * 0.5 * (sample + buffer[proximo]);
        out[startIdxInt + i] += sample * 0.3;
        idx = proximo;
        if (i < 20) {
            std::cout << out[i] << "\n";   
        }
    }
}