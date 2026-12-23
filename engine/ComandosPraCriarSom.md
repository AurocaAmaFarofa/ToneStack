# Como rodar o programa (Windows / macOS / Linux)

São três programas, cada um em um arquivo:

| Arquivo | O que faz |
|---|---|
| `corda.cpp` | toca uma corda (Karplus-Strong) em tempo real |
| `bipe.cpp` | toca um bipe de 440 Hz em tempo real, bom pra testar se o som está saindo |
| `main.cpp` | cria o arquivo `pluck.wav`, que você toca depois |

São sempre dois passos: **compilar** (o `g++` transforma o código em programa) e **rodar**.
Mudou o código? Compile de novo. Não mudou? É só rodar.

**Antes de tudo, entre na pasta `engine`**, a partir da pasta do projeto:

```bash
cd engine
```

## O que significa cada parte do comando

```
g++ -std=c++17 -Wall corda.cpp -o corda
```

- `g++`: o compilador
- `-std=c++17`: a versão do C++ que usamos
- `-Wall`: mostra avisos sobre possíveis problemas
- `corda.cpp`: o código que será compilado
- `-o corda`: o nome do programa que será criado

`&&` quer dizer "só faça o próximo se o anterior deu certo".

## macOS

Se ainda não tiver o compilador, instale uma vez só:

```bash
xcode-select --install
```

```bash
# corda: compila e toca
g++ -std=c++17 -Wall corda.cpp -o corda && ./corda

# bipe: compila e toca
g++ -std=c++17 -Wall bipe.cpp -o bipe && ./bipe

# main: compila, cria o pluck.wav e toca o arquivo
g++ -std=c++17 -Wall main.cpp -o engine && ./engine && afplay pluck.wav
```

## Linux

Se ainda não tiver o compilador, instale uma vez só (Ubuntu/Debian):

```bash
sudo apt install g++ alsa-utils
```

```bash
# corda: compila e toca
# -lpthread, -lm e -ldl são bibliotecas do sistema que o miniaudio usa no Linux
g++ -std=c++17 -Wall corda.cpp -o corda -lpthread -lm -ldl && ./corda

# bipe: compila e toca
g++ -std=c++17 -Wall bipe.cpp -o bipe -lpthread -lm -ldl && ./bipe

# main: compila, cria o pluck.wav e toca o arquivo
g++ -std=c++17 -Wall main.cpp -o engine && ./engine && aplay pluck.wav
```

## Windows (PowerShell)

Precisa do `g++` do MinGW-w64, que pode ser instalado pelo [MSYS2](https://www.msys2.org).
Para conferir se está instalado, rode `g++ --version`.

Rode uma linha de cada vez, porque o PowerShell antigo não aceita `&&`.
Aqui usamos `gnu++17` porque, com `c++17`, o MinGW não reconhece o `M_PI` do `bipe.cpp`.

```powershell
# corda: compila e depois toca
g++ -std=gnu++17 -Wall corda.cpp -o corda.exe
.\corda.exe

# bipe: compila e depois toca
g++ -std=gnu++17 -Wall bipe.cpp -o bipe.exe
.\bipe.exe

# main: compila, cria o pluck.wav e abre o arquivo no player
g++ -std=gnu++17 -Wall main.cpp -o engine.exe
.\engine.exe
start pluck.wav
```

## Deu problema?

- **`no such file or directory: 'corda.cpp'`**: o terminal está na pasta errada. Rode `cd engine`.
- **Aparece `warning`**: é só um aviso, o programa é criado mesmo assim.
- **Aparece `error`**: o programa não foi criado. Comece pelo primeiro erro da lista, porque os outros podem ser consequência dele.
- **Rodou, mas não saiu som**: aumente o volume, confira se o som não está indo para um fone Bluetooth e teste o `bipe`.
