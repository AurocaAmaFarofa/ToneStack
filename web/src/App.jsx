import { useEffect, useRef, useState } from 'react'
import { createAmpChain } from './audio/ampChain'
import { createTestRiffBuffer } from './audio/testSignal'

const DEFAULTS = {
  drive: 0,
  bass: 0,
  mid: 0,
  treble: 0,
  master: 0.1,
  mix: 0,
  delayTime: 0,
  delayFeedback: 0,
}

function Knob({ label, value, min, max, step, unit = '', onChange }) {
  return (
    <label style={{ display: 'block', margin: '8px 0' }}>
      {label}: {value}
      {unit}
      <br />
      <input
        type="range"
        min={min}
        max={max}
        step={step}
        value={value}
        onChange={(e) => onChange(Number(e.target.value))}
        style={{ width: 300 }}
      />
    </label>
  )
}

function App() {
  const ctxRef = useRef(null)
  const ampRef = useRef(null)
  const sourceRef = useRef(null)
  const bufferRef = useRef(null)
  const canvasRef = useRef(null)
  const animationRef = useRef(null)
  const analyserRef = useRef(null)

  const [params, setParams] = useState(DEFAULTS)
  const [bypass, setBypass] = useState(false)
  const [delayOn, setDelayOn] = useState(false)
  const [playing, setPlaying] = useState(false)
  const [sourceName, setSourceName] = useState('Riff de teste')

  // O AudioContext só pode começar depois de um clique do usuário.
  function ensureAudio() {
    if (!ctxRef.current) {
      const ctx = new AudioContext()
      ctxRef.current = ctx
      ampRef.current = createAmpChain(ctx)
      bufferRef.current = createTestRiffBuffer(ctx)
      analyserRef.current = ampRef.current.analyser
      applyParams(params, bypass)
    }
    return ctxRef.current
  }

  function applyParams(p, bp) {
    const amp = ampRef.current
    if (!amp) return
    amp.setDrive(p.drive)
    amp.setBass(p.bass)
    amp.setMid(p.mid)
    amp.setTreble(p.treble)
    amp.setMaster(p.master)
    amp.setBypass(bp)
    amp.setDelayOn(delayOn)
    amp.setMix(p.mix)
    amp.setMixDelayTime(p.delayTime)
    amp.setMixDelayFeedback(p.delayFeedback)
  }

  useEffect(() => {
    applyParams(params, bypass)
  }, [params, bypass, delayOn])

  useEffect(() => {
    if (!playing) return
    drawWave()
    return () => cancelAnimationFrame(animationRef.current) // cancela a onda atual pra desenhar a próxima
  }, [playing])

  function stop() {
    sourceRef.current?.stop()
    sourceRef.current = null
    setPlaying(false)
  }

  /* Funcionamento com uma guitarra real
    Guitarra -> Pc -> MediaStream = getUserMedia() -> MediaStreamAudioSourceNode -> AmpChain
  */

  async function play() {
    const ctx = ensureAudio()
    await ctx.resume()
    stop()
    const src = ctx.createBufferSource() // aqui é armazenado o buffer da função do karplus-strong
    src.buffer = bufferRef.current // bufferRef.current guarda o audio que será reproduzido,
    // o src.buffer é onde armazenamos esse audio
    src.loop = true
    src.connect(ampRef.current.input) // src.connect é onde enviamos o audio para a cadeia de amplificação
    src.start()
    sourceRef.current = src
    setPlaying(true)
  }

  async function loadFile(e) {
    const file = e.target.files?.[0]
    if (!file) return
    const ctx = ensureAudio()
    bufferRef.current = await ctx.decodeAudioData(await file.arrayBuffer())
    setSourceName(file.name)
    if (playing) play()
  }

  function selectTestRiff() {
    const ctx = ensureAudio()
    bufferRef.current = createTestRiffBuffer(ctx)
    setSourceName('Riff de teste')
    if (playing) play()
  }

  function drawWave() {
    const canvas = canvasRef.current // pega a canva atual do site
    const analyser = analyserRef.current // faz a mesma coisa do canva aqui

    if (!canvas || !analyser) return

    const canvasCtx = canvas.getContext('2d')
    const bufferLength = analyser.fftSize
    const dataArray = new Float32Array(bufferLength)

    function frame() {
      animationRef.current = requestAnimationFrame(frame) // colocar a aniumação do canva atual como uma requisição do frame
      analyser.getFloatTimeDomainData(dataArray) // amostras atuais de (-1 até 1)

      canvasCtx.clearRect(0, 0, canvas.width, canvas.height)
      canvasCtx.lineWidth = 2
      canvasCtx.strokeStyle = 'rgb(0, 149, 255)'
      canvasCtx.beginPath() // começa um novo traço e esquece o anterior

      const corteWidth = canvas.width / bufferLength // 800/2048 = 0.39px

      let x = 0

      for (let i = 0; i < bufferLength; i++) {
        const y = dataArray[i] * (canvas.height / 2) + canvas.height / 2
        if (i === 0) {
          canvasCtx.moveTo(x, y) // levanta e abaixa a caneta que desenha
        } else {
          canvasCtx.lineTo(x, y) // arrasta a caenta riscando o canva
        }
        x += corteWidth
      }
      canvasCtx.stroke()

      /* Começa em 0, pega a prmiemria amostra e calcula o y da altura
      desenha um ponto e avança com o corteWidth um pixel na horizontal pra
      desenhar o próximo ponto, e depois pegamos a próxima amostra e repetirmos
      o processo novamente, em um loop.
      */
    }

    frame()
  }

  const set = (key) => (v) => setParams((p) => ({ ...p, [key]: v }))

  return (
    <div style={{ padding: 24, textAlign: 'left', maxWidth: 500 }}>
      <h1>ToneStack</h1>
      <h3>Fonte</h3>
      <p>Tocando: {sourceName}</p>
      <button onClick={selectTestRiff}>Usar riff de teste</button>{' '}
      <input type="file" accept="audio/*" onChange={loadFile} />
      <p>
        <button onClick={playing ? stop : play}>
          {playing ? 'Parar' : 'Tocar'}
        </button>{' '}
        <label>
          <input
            type="checkbox"
            checked={bypass}
            onChange={(e) => setBypass(e.target.checked)}
          />{' '}
          Bypass (som limpo)
        </label>
        <label>
          <span>{delayOn ? 'Delay ligado' : 'Delay desligado'}</span>
          <input
            type="checkbox"
            checked={delayOn}
            onChange={(e) => setDelayOn(e.target.checked)}
          />
        </label>
      </p>
      <h3>Amp</h3>
      <Knob
        label="Drive"
        value={params.drive}
        min={0}
        max={100}
        step={1}
        onChange={set('drive')}
      />
      <Knob
        label="Graves"
        value={params.bass}
        min={-15}
        max={15}
        step={0.5}
        unit=" dB"
        onChange={set('bass')}
      />
      <Knob
        label="Médios"
        value={params.mid}
        min={-15}
        max={15}
        step={0.5}
        unit=" dB"
        onChange={set('mid')}
      />
      <Knob
        label="Agudos"
        value={params.treble}
        min={-15}
        max={15}
        step={0.5}
        unit=" dB"
        onChange={set('treble')}
      />
      <Knob
        label="Master"
        value={params.master}
        min={0}
        max={3}
        step={0.01}
        onChange={set('master')}
      />
      <Knob
        label="Mix Delay"
        value={params.mix}
        min={0}
        max={1}
        step={0.01}
        unit=" s"
        onChange={set('mix')}
      />
      <Knob
        label="Delay Time"
        value={params.delayTime}
        min={0}
        max={1}
        step={0.01}
        unit=" s"
        onChange={set('delayTime')}
      />
      <Knob
        label="Delay Feedback"
        value={params.delayFeedback}
        min={0}
        max={1}
        step={0.01}
        unit=" s"
        onChange={set('delayFeedback')}
      />
      <button onClick={() => setParams(DEFAULTS)}>Resetar</button>
      <div
        style={{ display: 'flex', justifyContent: 'center', padding: '20px' }}
      >
        <canvas
          ref={canvasRef}
          width={800}
          height={400}
          style={{ background: '#111', borderRadius: '8px' }}
        />
      </div>
    </div>
  )
}

export default App
