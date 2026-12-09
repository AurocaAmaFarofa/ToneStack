// Cadeia de efeitos do "amp":
// input -> drive (pré-ganho) -> distorção (waveshaper) -> graves -> médios -> agudos -> master -> saída
// Qualquer fonte (arquivo, som de teste e, depois, a guitarra) conecta em `input`.

function makeDistortionCurve(amount) {
  // amount 0..100 -> curva tanh mais ou menos agressiva
  const k = 1 + amount * 0.5
  const n = 2048
  const curve = new Float32Array(n)
  const norm = Math.tanh(k)
  for (let i = 0; i < n; i++) {
    const x = (i * 2) / (n - 1) - 1
    curve[i] = Math.tanh(k * x) / norm
  }
  return curve
}

export function createAmpChain(ctx) {
  const input = ctx.createGain()
  const drive = ctx.createGain()
  const shaper = ctx.createWaveShaper()
  shaper.oversample = '4x'
  // a distorção deixa o sinal bem mais alto; este ganho fixo nivela com o som limpo
  const postGain = ctx.createGain()
  postGain.gain.value = 0.3

  const mixGain = ctx.createGain()
  mixGain.gain.value = 1

  const bass = ctx.createBiquadFilter()
  bass.type = 'lowshelf'
  bass.frequency.value = 120

  const mid = ctx.createBiquadFilter()
  mid.type = 'peaking'
  mid.frequency.value = 800
  mid.Q.value = 0.8

  const treble = ctx.createBiquadFilter()
  treble.type = 'highshelf'
  treble.frequency.value = 3200

  const delay = ctx.createDelay()
  delay.delayTime.value = 0.1 // segundos

  const feedback = ctx.createGain()
  feedback.gain.value = 0.6

  const delaySend = ctx.createGain()
  delaySend.gain.value = 1

  const master = ctx.createGain()
  const analyser = ctx.createAnalyser()
  analyser.fftSize = 2048

  drive.connect(shaper)
  shaper.connect(postGain)
  postGain.connect(bass)
  bass.connect(mid)
  mid.connect(treble)
  treble.connect(master)

  // Delay pedal
  treble.connect(delaySend)
  delaySend.connect(delay)
  delay.connect(mixGain)
  mixGain.connect(master)

  master.connect(analyser)
  analyser.connect(ctx.destination)
  delay.connect(feedback)
  feedback.connect(delay)

  let bypassed = false
  input.connect(drive)

  return {
    input,
    analyser,
    setDrive(amount) {
      shaper.curve = makeDistortionCurve(amount)
      // compensa um pouco o volume quando o drive sobe
      drive.gain.value = 1 + amount / 20
    },
    setBass(db) {
      bass.gain.value = db
    },
    setMid(db) {
      mid.gain.value = db
    },
    setTreble(db) {
      treble.gain.value = db
    },
    setMaster(v) {
      master.gain.value = v
    },
    setMix(v) {
      mixGain.gain.value = v
    },
    setMixDelayTime(v) {
      delay.delayTime.value = v
    },
    setMixDelayFeedback(v) {
      feedback.gain.value = v
    },
    setBypass(on) {
      if (on === bypassed) return
      input.disconnect()
      input.connect(on ? master : drive)
      bypassed = on
    },
    setDelayOn(on) {
      delaySend.gain.value = on
    },
  }
}
