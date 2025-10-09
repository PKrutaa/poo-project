#!/bin/bash
set -e

echo "=== Iniciando Sistema: STT + Tradução + Pipeline ==="
cd "$(dirname "$0")"

# 1) Venv + deps
if [ ! -d "venv" ]; then
  echo "[setup] Criando venv..."
  python3 -m venv venv
fi
source venv/bin/activate
echo "[setup] Instalando dependências Python..."
pip install -q --upgrade pip
pip install -q -r scripts/requirements.txt

# 2) Start servers em background (logs em /tmp)
echo "[stt] Iniciando servidor STT (porta 8765)..."
nohup python3 scripts/stt_server.py > /tmp/stt_server.log 2>&1 &
PID_STT=$!
echo "      PID: $PID_STT | log: /tmp/stt_server.log"

echo "[trad] Iniciando servidor Tradução (porta 8766)..."
nohup python3 scripts/translation_server.py > /tmp/translation_server.log 2>&1 &
PID_TRAD=$!
echo "      PID: $PID_TRAD | log: /tmp/translation_server.log"

# 3) Health checks com timeout simples
echo "[health] Aguardando servidores..."
for i in {1..20}; do
  ok1=$(curl -s http://localhost:8765/health | grep -c '"status":"ok"' || true)
  ok2=$(curl -s http://localhost:8766/health | grep -c '"status":"ok"' || true)
  if [ "$ok1" = "1" ] && [ "$ok2" = "1" ]; then
    echo "[health] Servidores online."
    break
  fi
  sleep 1
  if [ "$i" = "20" ]; then
    echo "[health] Falha ao subir servidores. Verifique logs:"
    echo "  tail -n 50 /tmp/stt_server.log"
    echo "  tail -n 50 /tmp/translation_server.log"
    exit 1
  fi
done

# 4) Build C++
echo "[build] Compilando projeto..."
mkdir -p build
cd build
cmake .. >/dev/null
cmake --build . -j
cd ..

# 5) Executar pipeline
echo "[run] Executando pipeline CLI..."
./build/bin/test_full_pipeline

# 6) Cleanup ao sair
echo "[stop] Encerrando servidores..."
kill $PID_STT $PID_TRAD 2>/dev/null || true
echo "=== Fim ==="

#!/bin/bash
# Script para iniciar o sistema completo de tradução de voz

echo "🎤 Iniciando Sistema de Tradução de Voz"
echo "═══════════════════════════════════════════════════════════════"
echo ""

# Ir para o diretório do projeto
cd "$(dirname "$0")"

# Verificar se venv existe
if [ ! -d "venv" ]; then
    echo "❌ Ambiente virtual Python não encontrado!"
    echo "Execute primeiro: ./scripts/setup_stt.sh"
    exit 1
fi

# Verificar se está compilado
if [ ! -f "build/bin/test_full_pipeline" ]; then
    echo "❌ Projeto não compilado!"
    echo "Execute: mkdir -p build && cd build && cmake .. && cmake --build . -j"
    exit 1
fi

# Verificar BlackHole
echo "🔍 Verificando BlackHole..."
if ! ./build/bin/test_list_devices 2>&1 | grep -q "BlackHole"; then
    echo "⚠️  BlackHole não encontrado!"
    echo "Instale: brew install blackhole-2ch"
    echo ""
fi

# Função para limpar processos ao sair
cleanup() {
    echo ""
    echo "🛑 Parando servidores..."
    kill $PID_STT 2>/dev/null
    kill $PID_TRANS 2>/dev/null
    echo "✅ Servidores parados"
    exit 0
}

trap cleanup SIGINT SIGTERM

echo "═══════════════════════════════════════════════════════════════"
echo ""
echo "🚀 Iniciando servidores em background..."
echo ""

# Iniciar servidor STT
echo "1️⃣  Iniciando servidor STT (porta 8765)..."
source venv/bin/activate
nohup python3 scripts/stt_server.py > /tmp/stt_server.log 2>&1 &
PID_STT=$!
echo "   PID: $PID_STT"
echo "   Log: /tmp/stt_server.log"

# Aguardar STT carregar
echo "   Aguardando carregamento do modelo..."
sleep 15

# Iniciar servidor de Tradução
echo ""
echo "2️⃣  Iniciando servidor de Tradução (porta 8766)..."
nohup python3 scripts/translation_server.py > /tmp/translation_server.log 2>&1 &
PID_TRANS=$!
echo "   PID: $PID_TRANS"
echo "   Log: /tmp/translation_server.log"

# Aguardar Tradução carregar
echo "   Aguardando carregamento dos pacotes..."
sleep 10

echo ""
echo "═══════════════════════════════════════════════════════════════"
echo "✅ Servidores iniciados!"
echo ""
echo "📝 Para ver os logs:"
echo "   tail -f /tmp/stt_server.log"
echo "   tail -f /tmp/translation_server.log"
echo ""
echo "═══════════════════════════════════════════════════════════════"
echo ""

# Verificar se servidores estão respondendo
echo "🔍 Testando servidores..."
if curl -s http://localhost:8765/health > /dev/null 2>&1; then
    echo "   ✅ STT online"
else
    echo "   ⚠️  STT ainda carregando (aguarde mais alguns segundos)"
fi

if curl -s http://localhost:8766/health > /dev/null 2>&1; then
    echo "   ✅ Tradução online"
else
    echo "   ⚠️  Tradução ainda carregando (aguarde mais alguns segundos)"
fi

echo ""
echo "═══════════════════════════════════════════════════════════════"
echo "🎙️  INICIANDO PROGRAMA PRINCIPAL"
echo "═══════════════════════════════════════════════════════════════"
echo ""
echo "⚠️  IMPORTANTE:"
echo "   1. Configure Multi-Output Device (Preferências → Som)"
echo "   2. Reproduza áudio em INGLÊS no seu computador"
echo "   3. Pressione Ctrl+C para parar"
echo ""
echo "═══════════════════════════════════════════════════════════════"
echo ""

# Aguardar um pouco mais para garantir
sleep 5

# Executar programa principal
./build/bin/test_full_pipeline

# Cleanup ao finalizar
cleanup

