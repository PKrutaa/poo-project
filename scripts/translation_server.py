#!/usr/bin/env python3
from flask import Flask, request, jsonify
import argostranslate.package as pkg
import argostranslate.translate as tr

app = Flask(__name__)

pkg.update_package_index()
available = pkg.get_available_packages()
def ensure(from_code, to_code):
    langs = tr.get_installed_languages()
    pairs = {(l.code, t.to_lang.code) for l in langs for t in l.translations_to}
    if (from_code, to_code) in pairs:
        return
    p = next((p for p in available if p.from_code==from_code and p.to_code==to_code), None)
    if p:
        pkg.install_from_path(p.download())

ensure('en','pt')
ensure('pt','en')
langs = tr.get_installed_languages()

MAP = {"pt":"pt","pt-BR":"pt","en":"en","en-US":"en"}

@app.get('/health')
def health():
    return jsonify({"status":"ok","service":"argos-translate", "installed_languages":[l.code for l in tr.get_installed_languages()]})

@app.post('/translate')
def translate():
    data = request.get_json(silent=True) or {}
    text = data.get('text','')
    from_code = MAP.get(request.args.get('from','en'), 'en')
    to_code = MAP.get(request.args.get('to','pt'), 'pt')
    if not text:
        return jsonify({"original":"","translated":"","from":from_code,"to":to_code})
    langs = tr.get_installed_languages()
    src = next((l for l in langs if l.code==from_code), None)
    tgt = next((l for l in langs if l.code==to_code), None)
    if not src or not tgt:
        return jsonify({"error":"language not installed"}), 400
    translator = src.get_translation(tgt)
    return jsonify({
        "original": text,
        "translated": translator.translate(text),
        "from": from_code,
        "to": to_code
    })

if __name__ == '__main__':
    app.run(host='0.0.0.0', port=8766, debug=False)

#!/usr/bin/env python3
"""
Microserviço HTTP local para Tradução usando Argos Translate
Porta: 8766
Endpoints:
  - GET /health - Health check
  - POST /translate - Traduzir texto (pt↔en)
  - GET /languages - Listar idiomas disponíveis
"""

import os
import sys
from flask import Flask, request, jsonify
import argostranslate.package
import argostranslate.translate

app = Flask(__name__)

# Inicializar Argos Translate
print("🔄 Inicializando Argos Translate...")
print("   Atualizando índice de pacotes...")

# Atualizar índice de pacotes disponíveis
argostranslate.package.update_package_index()
available_packages = argostranslate.package.get_available_packages()

# Instalar pacotes pt↔en se não estiverem instalados
print("📦 Verificando pacotes de tradução pt↔en...")

required_packages = [
    ('pt', 'en'),  # português → inglês
    ('en', 'pt'),  # inglês → português
]

installed_languages = argostranslate.translate.get_installed_languages()
installed_pairs = set()

for from_lang in installed_languages:
    for translation in from_lang.translations_to:
        # translation é um CachedTranslation, que tem to_lang (Language object)
        installed_pairs.add((from_lang.code, translation.to_lang.code))

for from_code, to_code in required_packages:
    if (from_code, to_code) not in installed_pairs:
        print(f"   Instalando pacote {from_code}→{to_code}...")
        package_to_install = next(
            filter(
                lambda x: x.from_code == from_code and x.to_code == to_code,
                available_packages
            ),
            None
        )
        
        if package_to_install:
            argostranslate.package.install_from_path(package_to_install.download())
            print(f"   ✅ Pacote {from_code}→{to_code} instalado!")
        else:
            print(f"   ⚠️  Pacote {from_code}→{to_code} não encontrado")
    else:
        print(f"   ✅ Pacote {from_code}→{to_code} já instalado")

# Recarregar idiomas instalados
installed_languages = argostranslate.translate.get_installed_languages()

print("✅ Argos Translate inicializado!")
print(f"   Idiomas instalados: {len(installed_languages)}")

# Cache de tradutores para melhor performance
translator_cache = {}

def get_translator(from_code, to_code):
    """Obtém tradutor com cache"""
    key = f"{from_code}->{to_code}"
    
    if key in translator_cache:
        return translator_cache[key]
    
    from_lang = next((l for l in installed_languages if l.code == from_code), None)
    if not from_lang:
        return None
    
    # translations_to retorna objetos CachedTranslation, não Language
    # Precisamos encontrar o Language object correspondente
    to_lang = next((l for l in installed_languages if l.code == to_code), None)
    if not to_lang:
        return None
    
    # Verificar se a tradução existe
    translator = from_lang.get_translation(to_lang)
    if not translator:
        return None
    
    translator_cache[key] = translator
    
    return translator

# Mapeamento de idiomas (aceitar variações)
LANGUAGE_MAP = {
    "pt": "pt",
    "pt-BR": "pt",
    "pt_BR": "pt",
    "por": "pt",
    "portuguese": "pt",
    "en": "en",
    "en-US": "en",
    "en_US": "en",
    "eng": "en",
    "english": "en",
}

def normalize_language(lang):
    """Normaliza código de idioma"""
    return LANGUAGE_MAP.get(lang, lang)

@app.route('/health', methods=['GET'])
def health_check():
    """Health check endpoint"""
    return jsonify({
        "status": "ok",
        "service": "argos-translate translation",
        "installed_languages": [l.code for l in installed_languages],
        "translation_pairs": len(translator_cache)
    })

@app.route('/languages', methods=['GET'])
def list_languages():
    """Lista idiomas e pares de tradução disponíveis"""
    languages = []
    
    for lang in installed_languages:
        translations = [t.to_lang.code for t in lang.translations_to]
        languages.append({
            "code": lang.code,
            "name": lang.name,
            "translations_to": translations
        })
    
    return jsonify({
        "languages": languages,
        "total": len(languages)
    })

@app.route('/translate', methods=['POST'])
def translate():
    """
    Endpoint de tradução
    
    Query params:
      - from: idioma de origem (pt, en)
      - to: idioma de destino (pt, en)
    
    Body (JSON):
      - text: texto a ser traduzido
      - cache: usar cache interno (opcional, padrão true)
    
    Response (JSON):
      - original: texto original
      - translated: texto traduzido
      - from: idioma de origem
      - to: idioma de destino
      - cached: se foi usada tradução em cache
    """
    try:
        # Obter parâmetros
        from_lang = request.args.get('from', 'pt')
        to_lang = request.args.get('to', 'en')
        
        # Normalizar idiomas
        from_lang = normalize_language(from_lang)
        to_lang = normalize_language(to_lang)
        
        # Obter dados do request
        data = request.get_json()
        if not data or 'text' not in data:
            return jsonify({"error": "Missing 'text' field in JSON body"}), 400
        
        text = data['text']
        use_cache = data.get('cache', True)
        
        # Validar texto
        if not text or not text.strip():
            return jsonify({
                "original": text,
                "translated": text,
                "from": from_lang,
                "to": to_lang,
                "cached": False,
                "message": "Empty text, no translation needed"
            })
        
        # Se idioma de origem e destino são iguais, retornar sem traduzir
        if from_lang == to_lang:
            return jsonify({
                "original": text,
                "translated": text,
                "from": from_lang,
                "to": to_lang,
                "cached": False,
                "message": "Same language, no translation needed"
            })
        
        # Obter tradutor
        translator = get_translator(from_lang, to_lang)
        
        if not translator:
            return jsonify({
                "error": f"Translation from '{from_lang}' to '{to_lang}' not available"
            }), 400
        
        # Traduzir
        translated_text = translator.translate(text)
        
        return jsonify({
            "original": text,
            "translated": translated_text,
            "from": from_lang,
            "to": to_lang,
            "cached": False  # Argos Translate tem seu próprio cache interno
        })
        
    except Exception as e:
        print(f"❌ Erro na tradução: {str(e)}", file=sys.stderr)
        import traceback
        traceback.print_exc()
        return jsonify({"error": str(e)}), 500

if __name__ == '__main__':
    print("\n" + "="*60)
    print("🌐 Servidor de Tradução com Argos Translate")
    print("="*60)
    print(f"📡 Rodando em: http://localhost:8766")
    print(f"🔧 Idiomas: pt ↔ en")
    print(f"\n🧪 Teste de health check:")
    print("   curl http://localhost:8766/health")
    print(f"\n📝 Endpoint de tradução:")
    print('   curl -X POST "http://localhost:8766/translate?from=pt&to=en" \\')
    print('        -H "Content-Type: application/json" \\')
    print('        -d \'{"text":"Olá mundo"}\'')
    print("="*60 + "\n")
    
    app.run(host='0.0.0.0', port=8766, debug=False)

