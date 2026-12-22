#include <iostream>
#include <cmath>
#include <vector>
#include <random>
#include <algorithm>
#include <cstdint>
#include <cstdio>

void pluck(std::vector<float>& out, double amostrasporsegundo, double frequencia, int comeco, int duracao);

double gerarRandom(double min, double max);

// FUnções que escrevem em little-endian

static void write_u16(FILE* f, uint32_t v){
    uint8_t b[2] = {
        uint8_t(v & 0xFF), uint8_t((v >> 8) & 0xFF)
    }; 
    // aqui escrevemos em cada 8 bits uma das letras que foram passadas na função 
    // seguindo o padrão do byte menos significativo primeiro
    std::fwrite(b, 1, 2, f); // aqui colocamos elas no arquivo
}

void drive(std::vector<float>& sinal, float ganho){
    float anterior = 0.0f;
    float anterior2 = 0.0f;
    float grave = 0.0f;

    for (size_t i = 0; i < sinal.size(); i++){
        // Antes de distorcer o som vamos aplicar um filtro para notas graves
        grave += 0.03f * (sinal[i] - grave);
        float x = sinal[i] - grave;

        float distorcido = std::tanh(x * ganho); // Usei a função tanh() pra fazer uma suavização melhor
        // substituimos o limitador de antes que era a função de suavizar o som, e agora usamos essa função pra
        // calcular a tangente hiperbolica de um numero real
        // Basicamente essa função SEMPRE vai retornar um valor entre -1 e 1, o que é exatamente o que precisamos
        // e isso, além do mais, não corta o som. Resumindo, para o código, ele vai "Achatar" o que passar do limite


        anterior += 0.3f * (distorcido - anterior); // Aqui eu usei o 0.3 como filtro pra tirar o chiado do com
        // isso aqui funciona como um corte de agudos, por conta do 0.3f, ele pega notas a partir de aproximadamente
        // uns 3mil heartz e faz vezes a nota distorcida menos a nota anterior, assim diminuindo agudos

        anterior2 += 0.35f * (anterior - anterior2); // isso aqui age como um segundo filtro

        sinal[i] = anterior2 * 0.5f; // Esse aqui é como vai ficar o volume final
    }
}

void delay(std::vector<float>& amostras, double amostrasporsegundo, double tempo, float feedback, float mix){
    int amostrasNaFrente = tempo * amostrasporsegundo; // Se o tempo do delay for de 0.5 segundos, vai ficar
    // 0.5 * 44100 = 22050

    for (size_t i = 0; i + amostrasNaFrente < amostras.size(); i++){
        amostras[i + amostrasNaFrente] += amostras[i] * mix;
        if (i > amostrasNaFrente) {
            return;
        }
    }
}

static void write_u32(FILE* f, uint32_t v){
    uint8_t b[4] = {
        uint8_t(v & 0xFF), uint8_t((v >> 8) & 0xFF),
        uint8_t((v >> 16) & 0xFF), uint8_t((v >> 24) & 0xFF)
    }; 
    // aqui escrevemos em cada 8 bits uma das letras que foram passadas na função 
    // seguindo o padrão do byte menos significativo primeiro
    std::fwrite(b, 1, 4, f); // aqui colocamos elas no arquivo
}

void escreverWav(const char* path, const std::vector<int16_t>& samples, uint32_t sampleRate, uint16_t channels);

std::vector<int16_t> paraInt16(const std::vector<float>& in) {
    std::vector<int16_t> out(in.size());
    for (size_t i = 0; i < in.size(); i++) {
        float v = std::clamp(in[i], -1.0f, 1.0f);
        out[i] = static_cast<int16_t>(v * 32767);
    }
    return out;
}

int main() {
    // Aqui na main é como se fosse varios pedais conectados, primeiro conecta o pluck pra gerar o som, depois conecta o drive
    // E por conta que temos nas funcões o "&" no lugar onde colocamos as amostras, meio que isso faz com que a gente mude o
    // valor original da variavel de função pra função, assim funcionando como se fossem pedais conectados.
    const int duracao = 5; // segundos
    std::vector<float> amostras(44100 * duracao, 0.0f); // 2 segundos
    pluck(amostras, 44100, 165, 0, duracao); // nota 165 Hz, começa em 0s, dura 2s
    pluck(amostras, 44100, 110, 0, duracao); // Segunda nota para o powerAcord com o mesmo inicio da primeira
    drive(amostras, 50.0f);         // aplica drive com ganho 2.0
    // delay(amostras, 44100, 0.3, 0.0f, 2.0f);
    escreverWav("pluck.wav", paraInt16(amostras), 44100, 1);
    std::cout << "pluck.wav criado\n";
}

double gerarRandom(double min, double max){
    static std::random_device rd;
    static std::mt19937 gen(rd());

    std::uniform_real_distribution<double> dis(min, max);
    return dis(gen);
}

void escreverWav(const char* path, const std::vector<int16_t>& samples, uint32_t sampleRate, uint16_t channels) {
    // Um arquivo .wav exige little-endian, ou seja -> o byte menos significativo vem primeiro
    // O .wav tem que obrigatóriamente existir um cabeçalho com as informações do wav, em 44 bytes -> depois vem as amostras que geram o som
    FILE* f = std::fopen(path, "wb"); // std::fopen é pra abrir o arquivo, path pra indicar o caminho com a variavel
    // o "wb" significa write binary, pra escrever em binario
    
    if (!f){
        std::cout << "Falha ao acessar arquivo."; // a função "fopen" retorna false caso de erros
        return;
    }

    // Como nosso arquivo de audio wav ele sera MONO, deve ser em 16-bit
    const uint16_t btsPorSample = 16; // uint16_t é um tipo de tamanho fixo em arquivos binarios, como é binario o tamanho importa
    const uint16_t blockAlign = channels * btsPorSample / 8; // Bytes por frame -> Frame é uma amostra de cada canal -> como nosso arquivo é um unico canal (16-bit) a conta fica
    // 1 (mono) são 16 bits -> 1 x 16 / 8 -> resulta em 2
    // no 2 (estéreo) o som é guardado pra... cada lado do fone basicamente.

    const uint32_t byteRate = sampleRate * blockAlign; // Bytes por segundo -> nosso sample rate é de 44100, o blockAlign é 2, então temos 88200 bytes por segundo
    const uint32_t dataSize = uint32_t(samples.size() * sizeof(int16_t)); // Tamanho total das amostras em bytes

    // Agora escrevemos o cabeçalho
    std::fwrite("RIFF", 1, 4, f); // aqui chamamos a função
    // ao passarmos o "RIFF" que será um array de 5 bytes (R I F F \0) ele vira um ponteiro para a primeira letra "R"
    //o segundo argumento passa que cada item ali ocupa exatamente 1 byte (tamanho exato de um char)
    // o terceiro argumento passa a quantidade de bytes que queremos gravar
    // o ultimo argumento é o ponteiro que está apontando para o nosso arquivo aberto atualmente na linha 31 (FILE* f = ...)
    
    /*
        Formato de cabeçalho do arquivo WAV 
        Offset (bytes)	Tamanho	Campo	Descrição / Exemplo comum
        0 – 3	4 bytes	ChunkID	Texto "RIFF" em ASCII (0x52494646).
        4 – 7	4 bytes	ChunkSize	Tamanho total do arquivo em bytes menos 8 (tamanho_total - 8).
        8 – 11	4 bytes	Format	Texto "WAVE" em ASCII (0x57415645).
        12 – 15	4 bytes	Subchunk1ID	Texto "fmt " (com espaço) em ASCII (0x666d7420).
        16 – 19	4 bytes	Subchunk1Size	Tamanho do bloco fmt (geralmente 16 para PCM).
        20 – 21	2 bytes	AudioFormat	Formato do áudio (1 = PCM linear; 3 = IEEE float).
        22 – 23	2 bytes	NumChannels	Número de canais (1 = mono, 2 = estéreo).
        24 – 27	4 bytes	SampleRate	Taxa de amostragem em Hz (ex.: 44100 ou 48000).
        28 – 31	4 bytes	ByteRate	Bytes por segundo: SampleRate * NumChannels * BitsPerSample / 8.
        32 – 33	2 bytes	BlockAlign	Bytes por amostra de todos os canais: NumChannels * BitsPerSample / 8.
        34 – 35	2 bytes	BitsPerSample	Profundidade de bits por amostra (ex.: 8, 16, 24).
        36 – 39	4 bytes	Subchunk2ID	Texto "data" em ASCII (0x64617461).
        40 – 43	4 bytes	Subchunk2Size	Tamanho dos dados de áudio em bytes: NumSamples * NumChannels * BitsPerSample / 8.
    */

    write_u32(f, 36 + dataSize); // Aqui colocamos o tamanho do nosso arquivo final
    std::fwrite("WAVE", 1, 4, f);

    // aqui vamos escrever o formato de arquivo Chunk "fmt" (formato de audio)
    std::fwrite("fmt ", 1, 4, f); // 12 - 15
    write_u32(f, 16); // tamanho do chunck (PMC = 16) 16 - 19
    write_u16(f, 1); // formato linear, PMC sem compressão 20 - 21
    write_u16(f, channels); // numero de canais, no nosso caso mono (1) 22 - 23
    write_u32(f, sampleRate); // Taxa de amostragem em Hz, no caso 44100 24-27
    write_u32(f, byteRate); // Bytes por segundo 28 - 31
    write_u16(f, blockAlign); // Bytes por amostra de todos os canais 32 - 33 
    write_u16(f, btsPorSample); // Quantos bits por amostra (8, 16 ou 24) nosso caso é 16

    // Agora o Chunck Data (As amostras do audio)
    std::fwrite("data", 1, 4, f);
    write_u32(f, dataSize);
    for (int16_t s : samples) write_u16(f, uint16_t(s)); // escreve cada amostra de audio em bytes

    std::fclose(f);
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
    
    // Buffer circular
    for (int i = 0; i < len; i++)
    {
        int proximo = (idx + 1) % periodoInt;
        float sample = buffer[idx]; // valor atual da corda que está a tocar

        buffer[idx] = 0.996 * 0.5 * (sample + buffer[proximo]); // suavização do som
        out[startIdxInt + i] += sample * 0.3; // escreve a saida
        idx = proximo;
    }
}