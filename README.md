# APS Pêndulo

Rastreia um pêndulo amortecido em vídeo e extrai seus parâmetros físicos automaticamente.

## Como rodar

### Com Nix (recomendado)

Requer [Nix](https://nixos.org/download/) com flakes habilitados.

**Compilar e rodar direto:**
```bash
nix build
./result/bin/pendulum
```

**Ou entrar no ambiente de desenvolvimento:**
```bash
nix develop
cmake -B build && cmake --build build
./build/pendulum
```

### Sem Nix (manual)

Instale o OpenCV com suporte a GTK2 e depois:

```bash
cmake -B build && cmake --build build
./build/pendulum
```

#### Instalando o OpenCV (Ubuntu/Debian)
```bash
sudo apt install libopencv-dev
```

O vídeo deve se chamar `pendulo.mp4` e estar na mesma pasta que o executável. Pressione **ESC** para encerrar antes do fim.

## O que ajustar antes de rodar

Três variáveis no topo do `main.cpp` precisam ser configuradas para o seu vídeo:

**1. Posição do pivô** — coordenada em pixels do ponto onde o fio está preso:
```cpp
Point pivot(550, 30);
```

**2. Cor do bob** — faixa HSV da cor da esfera (padrão: laranja):
```cpp
Scalar low_hsv(0,  62, 100);
Scalar max_hsv(34, 255, 255);
```
Para encontrar os valores certos para outra cor, use uma ferramenta de seleção HSV como [este site](https://colorpicker.me/).

**3. Parâmetros físicos** — massa e comprimento do fio:
```cpp
double mass   = 0.1; // kg
double radius = 0.5; // m
```