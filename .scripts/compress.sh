#!/usr/bin/env bash
set -euo pipefail

# Raíz del proyecto (un nivel por encima de .scripts)
cd "$(dirname "$0")/.."
NOMBRE=$(basename "$PWD")
SALIDA="../${NOMBRE}.tar.gz"

tar -czf "$SALIDA" \
    --exclude="$NOMBRE/main" \
    --exclude="$NOMBRE/Makefile" \
    --exclude="$NOMBRE/README.md" \
    --exclude="$NOMBRE/.git" \
    --exclude="$NOMBRE/.githooks" \
    --exclude="$NOMBRE/.scripts" \
    -C .. "$NOMBRE"

echo "Creado: $(realpath "$SALIDA")"
tar -tzf "$SALIDA"   # lista el contenido para comprobarlo