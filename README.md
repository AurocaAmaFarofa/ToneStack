# Tonestack

Uma pedalboard de guitarra no computador. Você pluga a guitarra, o som passa por pedais programados neste projeto, na ordem que você escolher, e sai pelo fone.

O objetivo é ter um aplicativo fora do navegador processando o som, controlado por uma tela no navegador. Hoje ainda é tudo no navegador. O plano completo está no [ROADMAP.md](ROADMAP.md).

## Estado atual

Hoje o app tem:

- **Knobs de regulagem**, para ajustar o som.
- **Pedal de delay**, com Time, Feedback e Mix.
- **Notas artificiais**, já que a guitarra ainda não está conectada ao computador.

As notas de teste estão definidas em `TEST_RIFF` (`web/src/audio/testSignal.js`). Cada nota é gerada pela função `pluck()`, que usa o algoritmo **Karplus-Strong** para simular uma palhetada.

A função `createTestRiffBuffer()` gera o áudio de cada nota da lista e junta tudo em um buffer, que o navegador toca.

## Próximos passos

### Conectar a guitarra

Falta um conector para ligar a guitarra ao computador. Enquanto isso, o app usa as notas artificiais.

### Motor de áudio nativo (Rust ou C++)

Mais pra frente, o processamento do som sai do navegador e vai para um programa próprio, em **Rust** ou **C++**, para ter menos atraso entre a palhetada e o som. O navegador continua como painel de controle.

## Como rodar

O código do app fica na pasta `web/` (React + Vite).

```bash
cd web
npm install
npm run dev
```
