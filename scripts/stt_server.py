#!/usr/bin/env python3
from flask import Flask, request, jsonify
from faster_whisper import WhisperModel
import base64, tempfile, os

app = Flask(__name__)

device = os.environ.get("WHISPER_DEVICE", "cpu")
compute_type = os.environ.get("WHISPER_COMPUTE", "int8")
model_size = os.environ.get("WHISPER_MODEL", "small")
model = WhisperModel(model_size, device=device, compute_type=compute_type)

LANG = {"pt":"pt","pt-BR":"pt","en":"en","en-US":"en"}

@app.get('/health')
def health():
    return jsonify({"status":"ok","service":"faster-whisper STT","model":model_size,"device":device})

@app.post('/stt')
def stt():
    params_lang = request.args.get('lang','en')
    lang = LANG.get(params_lang, 'en')
    data = request.get_json(silent=True) or {}
    audio_b64 = data.get('audio')
    if not audio_b64:
        return jsonify({"error":"missing audio"}), 400
    raw = base64.b64decode(audio_b64)
    with tempfile.NamedTemporaryFile(suffix='.wav', delete=False) as f:
        f.write(raw)
        path = f.name
    try:
        segments, info = model.transcribe(path, language=lang, beam_size=5, vad_filter=True)
        text = ''.join(seg.text for seg in segments).strip()
        return jsonify({
            "text": text,
            "language": info.language,
            "language_probability": float(info.language_probability),
            "duration": float(info.duration)
        })
    finally:
        try: os.unlink(path)
        except: pass

if __name__ == '__main__':
    app.run(host='0.0.0.0', port=8765, debug=False)

#!/usr/bin/env python3
"""
Microserviço HTTP local para Speech-to-Text usando faster-whisper
Porta: 8765
Endpoints:
  - GET /health - Health check
  - POST /stt?lang=pt - Transcrever áudio (pt-BR ou en-US)
"""

import os
import sys
import base64
import tempfile
import wave
import numpy as np
from flask import Flask, request, jsonify
from faster_whisper import WhisperModel
import io

app = Flask(__name__)

# Inicializar modelo (carregar apenas uma vez)
print("🔄 Carregando modelo Whisper (small)...")
print("   Isso pode levar alguns segundos na primeira vez...")

# Configurar device (CPU ou GPU)
device = "cpu"  # Use "cuda" se tiver GPU NVIDIA
compute_type = "int8"  # int8 para CPU, float16 para GPU

model = WhisperModel("small", device=device, compute_type=compute_type)
print(f"✅ Modelo carregado! Device: {device}, Compute type: {compute_type}")

# Mapeamento de idiomas
LANGUAGE_MAP = {
    "pt": "pt",      # português
    "pt-BR": "pt",
    "en": "en",      # inglês
    "en-US": "en",
}

@app.route('/health', methods=['GET'])
def health_check():
    """Health check endpoint"""
    return jsonify({
        "status": "ok",
        "service": "faster-whisper STT",
        "model": "small",
        "device": device
    })

@app.route('/stt', methods=['POST'])
def transcribe():
    """
    Endpoint de transcrição
    
    Query params:
      - lang: idioma (pt, pt-BR, en, en-US)
    
    Body (JSON):
      - audio: string base64 do arquivo WAV/PCM16
      - sample_rate: taxa de amostragem (opcional, padrão 16000)
    
    Response (JSON):
      - text: texto transcrito
      - confidence: confiança média (0.0 a 1.0)
      - language: idioma detectado
      - segments: lista de segmentos (opcional)
    """
    try:
        # Obter idioma
        lang_param = request.args.get('lang', 'pt')
        language = LANGUAGE_MAP.get(lang_param, 'pt')
        
        # Obter dados do request
        data = request.get_json()
        if not data or 'audio' not in data:
            return jsonify({"error": "Missing 'audio' field in JSON body"}), 400
        
        audio_b64 = data['audio']
        sample_rate = data.get('sample_rate', 16000)
        
        # Decodificar base64
        try:
            audio_data = base64.b64decode(audio_b64)
        except Exception as e:
            return jsonify({"error": f"Invalid base64 audio: {str(e)}"}), 400
        
        # Salvar em arquivo temporário
        with tempfile.NamedTemporaryFile(suffix='.wav', delete=False) as tmp_file:
            tmp_file.write(audio_data)
            tmp_path = tmp_file.name
        
        try:
            # Transcrever com faster-whisper
            segments, info = model.transcribe(
                tmp_path,
                language=language,
                beam_size=5,
                vad_filter=True,  # Filtro VAD para melhor qualidade
                vad_parameters={
                    "threshold": 0.5,
                    "min_speech_duration_ms": 250,
                    "min_silence_duration_ms": 500
                }
            )
            
            # Coletar segmentos
            segment_list = []
            full_text = ""
            total_confidence = 0.0
            count = 0
            
            for segment in segments:
                segment_info = {
                    "start": segment.start,
                    "end": segment.end,
                    "text": segment.text.strip(),
                    "confidence": segment.avg_logprob
                }
                segment_list.append(segment_info)
                full_text += segment.text
                
                # avg_logprob é negativo, converter para [0, 1]
                # Valores típicos: -0.1 (muito bom) a -2.0 (ruim)
                confidence = np.exp(segment.avg_logprob)
                total_confidence += confidence
                count += 1
            
            avg_confidence = total_confidence / count if count > 0 else 0.0
            
            # Se não detectou nada
            if not full_text.strip():
                return jsonify({
                    "text": "",
                    "confidence": 0.0,
                    "language": language,
                    "message": "No speech detected"
                })
            
            return jsonify({
                "text": full_text.strip(),
                "confidence": float(avg_confidence),
                "language": info.language,
                "language_probability": float(info.language_probability),
                "duration": float(info.duration),
                "segments": segment_list
            })
            
        finally:
            # Limpar arquivo temporário
            os.unlink(tmp_path)
    
    except Exception as e:
        print(f"❌ Erro na transcrição: {str(e)}", file=sys.stderr)
        import traceback
        traceback.print_exc()
        return jsonify({"error": str(e)}), 500

if __name__ == '__main__':
    print("\n" + "="*60)
    print("🎤 Servidor STT com faster-whisper")
    print("="*60)
    print(f"📡 Rodando em: http://localhost:8765")
    print(f"🔧 Modelo: small")
    print(f"💻 Device: {device}")
    print(f"\n🧪 Teste de health check:")
    print("   curl http://localhost:8765/health")
    print("\n📝 Endpoint de transcrição:")
    print("   POST http://localhost:8765/stt?lang=pt")
    print("="*60 + "\n")
    
    app.run(host='0.0.0.0', port=8765, debug=False)

