// testSignal.js
// Tudo que gera o som "falso" de guitarra fica aqui.
//
// Como o App.jsx usa este arquivo:
//   1. importa createTestRiffBuffer
//   2. chama createTestRiffBuffer(ctx) e guarda o resultado em bufferRef
//   3. o play() toca o que estiver em bufferRef

// ---------------------------------------------------------------
// 1. AS NOTAS DO RIFF
// Cada nota tem:
//   freq  = frequência em Hz (é isso que define qual nota soa)
//   start = em que segundo a nota começa
// Notas tocadas no mesmo `start` soam juntas (viram um acorde).
// ---------------------------------------------------------------
export const TEST_RIFF = [
  // E5 (Mi) no segundo 0
  { freq: 82.41, start: 0 }, // E2
  { freq: 123.47, start: 0 }, // B2
  { freq: 164.81, start: 0 }, // E3

  // A5 (Lá) no segundo 1
  { freq: 110.0, start: 1 }, // A2
  { freq: 164.81, start: 1 }, // E3
  { freq: 220.0, start: 1 }, // A3

  // D5 (Ré) no segundo 2
  { freq: 146.83, start: 2 }, // D3
  { freq: 220.0, start: 2 }, // A3
  { freq: 293.66, start: 2 }, // D4

  // E5 (Mi) de novo no segundo 3
  { freq: 82.41, start: 3 }, // E2
  { freq: 123.47, start: 3 }, // B2
  { freq: 164.81, start: 3 }, // E3
]

// ---------------------------------------------------------------
// 2. GERAR O SOM DE UMA NOTA (síntese Karplus-Strong)
// Escreve uma nota dentro de `out` (um array de amostras de áudio).
//   out        = onde o som vai ser escrito
//   sampleRate = quantas amostras por segundo (normalmente 44100 ou 48000)
//   freq       = frequência da nota em Hz
//   start      = segundo em que a nota começa
//   duration   = quantos segundos a nota dura
// ---------------------------------------------------------------
export function pluck(out, sampleRate, freq, start, duration) {
  // Tamanho da "corda": quanto menor, mais aguda a nota.
  const period = Math.round(sampleRate / freq)

  // A palhetada: enche a corda com ruído aleatório entre -1 e 1.
  const string = new Float32Array(period)
  for (let i = 0; i < period; i++) {
    string[i] = Math.random() * 2 - 1
  }

  // Em qual amostra a nota começa, e quantas amostras ela ocupa
  // (sem passar do fim de `out`).
  const startIdx = Math.floor(start * sampleRate)
  const len = Math.min(Math.floor(duration * sampleRate), out.length - startIdx)

  // Percorre a corda em loop. A cada passo tira a média com a amostra vizinha
  // e multiplica por 0.996: o som fica mais suave e vai morrendo, como uma corda real.
  let idx = 0
  for (let i = 0; i < len; i++) {
    const next = (idx + 1) % period
    const sample = string[idx]
    string[idx] = 0.996 * 0.5 * (sample + string[next])
    out[startIdx + i] += sample * 0.3 // += para somar com outras notas (acordes)
    idx = next
  }
}

// ---------------------------------------------------------------
// 3. MONTAR O RIFF INTEIRO NUM BUFFER DE ÁUDIO
//   ctx     = o AudioContext
//   notes   = lista de notas (se não passar nada, usa TEST_RIFF)
//   seconds = duração total do buffer
// Devolve um AudioBuffer pronto para tocar com createBufferSource().
// ---------------------------------------------------------------
export function createTestRiffBuffer(ctx, notes = TEST_RIFF, seconds = 4) {
  const buffer = ctx.createBuffer(1, ctx.sampleRate * seconds, ctx.sampleRate)
  const data = buffer.getChannelData(0) // as amostras do canal 0 (mono)

  for (const note of notes) {
    pluck(data, ctx.sampleRate, note.freq, note.start, 1.0)
  }

  return buffer
}
