// Primeiro teste de tempo real: toca um bipe de 440 Hz pela caixa de som.
// Nenhum arquivo .wav é criado. O som é fabricado aos poucos, dentro do callback.

#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

#include <cmath>
#include <cstdio>
#include <random>
#include <cstdlib>
#include <vector>

const double TAXA = 44100.0;       // amostras por segundo
const double FREQUENCIA = 440.0;   // a nota Lá
const double DURACAO = 2.0;        // segundos

// Guarda onde estamos na onda. Fica fora do callback pra lembrar entre uma chamada e outra.
struct Estado {
    double fase = 0.0;      // posição dentro de um ciclo da onda (0 até 1) ou seja cada amostra
    long amostrasTocadas = 0;
};

struct Pluck {
    std::vector<float> buffer;   // a corda
    int idx = 0;                 // onde estamos nela
    float segundos = 3;

    Pluck(double taxa, double frequencia) {
        // taxa é o sampleRate
        // float amostras = segundos * taxa;

        // tamanho da corda
        float amostrasPorCiclo = taxa / frequencia;

        // multiplicar o tempo em segundos pela taxa de amostragem e
        // pelo numero de canais

        // tamanho da corda
        size_t periodo = static_cast<size_t>(std::round(amostrasPorCiclo));

        buffer.resize(periodo);
        // esse resize() serve pra saber quantas amostras cabem em 1
        // ciclo completo
    }

    void palhetar() {
        //encher cada posição com ruído entre -1 e 1
        // buffer.size() depois do buffer.resize(periodo) é = ao periodo
        idx = 0;
        // enquanto for menor que o tamanho da corda
        for (int i = 0; i < buffer.size(); i++) {
            buffer[i] = ((float)rand() / RAND_MAX) * 2.0f - 1.0f;
        }
    }  

    float proxima() {
            // aqui é onde a corda vibra cada passo1
            int proximo = (idx + 1) % buffer.size();
            float sample = buffer[idx];
            buffer[idx] = 0.996 * 0.5 * (sample + buffer[proximo]);
            idx = proximo;

            return sample * 0.3f;
        }  
};

// Explicação resumida
// O callback fabrica pacotes de números, e a fase é a memória que faz um pacote emendar no outro sem emenda audível.

// A placa de som chama essa função sozinha, várias vezes por segundo.
// Ela diz: "preciso de `quantidade` amostras, preenche aí em `saida`".
void callback(ma_device* dispositivo, void* saida, const void* entrada, ma_uint32 quantidade) {
    // Nossa callback precisa receber varias cordas
    std::vector<Pluck>* cordas = (std::vector<Pluck>*)dispositivo->pUserData;
    float* out = (float*)saida;

    for (ma_uint32 i = 0; i < quantidade; i++) {

        out[i] = corda->proxima();

        /*
        out[i] = 0.2f * std::sin(2.0 * M_PI * estado->fase); // Essa linha fabrica uma amostra
        // O que escrevemos dentro dessa função é o que vai sair no fone
        // Senoide é uma onda que sobe e desce, o ciclo completo é uma subida e uma decida
        // Esse ciclo vai de 0 a 1, o "sin" vai pegar a faze atual desse valor de 0 a 1,
        // O "sin" meio que pega a faze da nota e ele devolve um valor de -1 a 1
        // Que, nós, multiplicamos por 2.π pra fazer dar um ciclo completo 

        // E por que usamos 2π, que é ≈ 6,28 , que então na faze que estamos calculando
        // onde o som vai realmente sair, ele completa um ciclo da nota que é de -1 a 1
        /* 
            sin(0)      = 0    começo
            sin(π/2)    = 1    topo
            sin(π)      = 0    meio
            sin(3π/2)   = -1   fundo
            sin(2π)     = 0    acabou o ciclo
        */
        // Então é como uma converção de 0 e 1 pra -1 e 1 pro nosso programa entender como
        // gerar o som.

        /*
            Exemplo real de como as amostras funcionam 
            Faze sempre aumenta 0,00998 por faze, por conta de 440 / 44100
            amostra	fase	ângulo (fase × 2π)	saída (0,2 × sin)
            0	0,00000	    0,0000	            0,0000
            1	0,00998	    0,0627	            0,0125
            2	0,01995	    0,1254	            0,0250
            3	0,02993	    0,1881	            0,0374
            4	0,03991	    0,2508	            0,0496
            5	0,04989	    0,3134	            0,0617
            6   0,05987     0,3761              0,0752
        */

        /*

        estado->fase += FREQUENCIA / TAXA; // 440 / 44100 ≈ 0.00998
        // Cada amostra que anda, anda cerca de 1% do ciclo
        if (estado->fase >= 1.0) estado->fase -= 1.0; // deu a volta, recomeça
        // Na ultima amostra, basicamente quando o numero passa do limite de 1
        // o nosso sistema pega essa faze e coloca o que passou pra depois da volta
        // então se sobrou 1,0077 por exemplo -> ele retorna 0,0077 pra próxima amostra
        // do ciclo
        estado->amostrasTocadas++;

        */
        
    }

    for (Pluck* corda : *cordas){
        
    }
}

int main() {
    // Pluck corda(TAXA, FREQUENCIA);

    std::vector<Pluck> cordas;
    cordas.push_back(Pluck(TAXA, 261.63)); // Dó
    cordas.push_back(Pluck(TAXA, 329.63)); // Mi
    cordas.push_back(Pluck(TAXA, 392.00)); // Sol

    ma_device_config config = ma_device_config_init(ma_device_type_playback);
    config.playback.format = ma_format_f32;  // amostras em float, igual ao pluck()
    config.playback.channels = 1;            // mono
    config.sampleRate = (ma_uint32)TAXA;
    config.dataCallback = callback;
    config.pUserData = &cordas[0];

    ma_device dispositivo;
    if (ma_device_init(nullptr, &config, &dispositivo) != MA_SUCCESS) {
        std::printf("Nao consegui abrir a saida de audio.\n");
        return 1;
    }

    ma_device_start(&dispositivo);
    std::printf("Tocando %.0f Hz por %.0f segundos...\n", FREQUENCIA, DURACAO);

    cordas[0].palhetar();
    ma_sleep((ma_uint32)(DURACAO * 1000)); // espera enquanto o callback trabalha sozinho

    cordas[1].palhetar();
    ma_sleep((ma_uint32)(DURACAO * 1000)); // sem ele o programa fecha na hora
    //e não da pra escutar a nota

    cordas[2].palhetar();
    ma_sleep((ma_uint32)(DURACAO * 1000));

    ma_device_uninit(&dispositivo);
    std::printf("Pronto.\n");
    return 0;
}
