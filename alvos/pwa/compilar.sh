#!/bin/sh
# Compila o núcleo em C++ pro navegador (Emscripten, T41).
# Rodar a partir da raiz do repositório, sempre que o núcleo mudar:
#   sh alvos/pwa/compilar.sh
# O resultado (app/nucleo.js e app/nucleo.wasm) vai junto no commit, porque o
# Cloudflare Pages só publica a pasta app/, sem compilar nada.
set -e

emcc -O2 -std=c++17 -Wall -Wextra -Werror \
  -I lib/nucleo/src \
  alvos/pwa/ponte.cpp lib/nucleo/src/*.cpp \
  -s MODULARIZE=1 -s EXPORT_NAME=carregarNucleo \
  -s ENVIRONMENT=web -s FILESYSTEM=0 -s ALLOW_MEMORY_GROWTH=1 \
  -o app/nucleo.js

echo "Pronto: app/nucleo.js e app/nucleo.wasm"
