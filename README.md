# Tonestack

Um amplificador de guitarra no navegador. A ideia é simples: com a ajuda de um conector para o computador, você pluga a guitarra e ouve o som saindo pelo fone.

A proposta inicial é fazer o aplicativo web e, depois, evoluir para uma interface própria, bem simples.

## Estado atual

Hoje o app tem:

- **Knobs de regulagem**, para ajustar o som.
- **Notas artificiais**, já que a guitarra ainda não está conectada ao computador.

As notas de teste estão definidas em `TEST_RIFF` (`web/src/audio/testSignal.js`). Cada nota é gerada pela função `pluck()`, que usa o algoritmo **Karplus-Strong** para simular uma palhetada.

A função `createTestRiffBuffer()` gera o áudio de cada nota da lista e junta tudo em um buffer, que o navegador toca.

## Próximos passos

### Conectar a guitarra

Falta um conector para ligar a guitarra ao computador. Enquanto isso, o app usa as notas artificiais.

### Processar o som de verdade (C++ / Rust + WebAssembly)

Para processar o som real da guitarra, a ideia é aprender mais pra frente **C++** ou **Rust**. Com eles, dá para compilar o código para **WebAssembly**, que roda no navegador com desempenho próximo ao nativo.

Acredito que esse seja o caminho para tratar o áudio da guitarra de verdade, mas ainda vamos confirmar isso ao longo do aprendizado.

## Como rodar

O código do app fica na pasta `web/` (React + Vite).

```bash
cd web
npm install
npm run dev
```
