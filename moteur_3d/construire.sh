#!/bin/bash
# Compile le moteur (Linux et Mac). Sur Mac : xcode-select --install, puis brew install libomp ffmpeg
set -e; cd "$(dirname "$0")"
python3 -c "import numpy,cv2,PIL,scipy" 2>/dev/null || python3 -m pip install numpy opencv-python-headless pillow scipy || python3 -m pip install --break-system-packages numpy opencv-python-headless pillow scipy
if [ "$(uname)" = Darwin ]; then O=$(brew --prefix libomp); cc -O3 -mcpu=native -ffast-math -Xpreprocessor -fopenmp -I$O/include moteur.c -o moteur -L$O/lib -lomp -lm 2>/dev/null || cc -O3 -march=native -ffast-math -Xpreprocessor -fopenmp -I$O/include moteur.c -o moteur -L$O/lib -lomp -lm
else gcc -O3 -march=native -ffast-math -fopenmp moteur.c -o moteur -lm; fi
echo "moteur pret"
