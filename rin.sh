#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" >/dev/null 2>&1 && pwd)"
BREW_PREFIX="$(brew --prefix)"

mkdir -p "$SCRIPT_DIR/build"

# glad2 (C) -> object
clang -std=c11 -c "$SCRIPT_DIR/vendor/glad/src/gl.c" \
  -I"$SCRIPT_DIR/vendor/glad/include" \
  -o "$SCRIPT_DIR/build/glad.o"

# triangle.cpp -> object
clang++ -std=c++17 -c "$SCRIPT_DIR/src/triangle.cpp" \
  -I"$SCRIPT_DIR/vendor/glad/include" -I"$BREW_PREFIX/include" \
  -o "$SCRIPT_DIR/build/triangle.o"

# rectangle.cpp -> object
clang++ -std=c++17 -c "$SCRIPT_DIR/src/rectangle.cpp" \
  -I"$SCRIPT_DIR/vendor/glad/include" -I"$BREW_PREFIX/include" \
  -o "$SCRIPT_DIR/build/rectangle.o"

# main.cpp -> object
clang++ -std=c++17 -c "$SCRIPT_DIR/src/main.cpp" \
  -I"$SCRIPT_DIR/vendor/glad/include" -I"$BREW_PREFIX/include" \
  -o "$SCRIPT_DIR/build/main.o"

# link
clang++ -std=c++17 \
  "$SCRIPT_DIR/build/main.o" "$SCRIPT_DIR/build/triangle.o" "$SCRIPT_DIR/build/rectangle.o" "$SCRIPT_DIR/build/glad.o" \
  -L"$BREW_PREFIX/lib" -lglfw \
  -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo \
  -o "$SCRIPT_DIR/ogl_shapes"

echo "Build OK -> $SCRIPT_DIR/ogl_shapes"
