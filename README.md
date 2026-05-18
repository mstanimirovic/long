# LONG

LONG is a Pong game built with [raylib](https://www.raylib.com/) in C. Two players compete on the same keyboard, bouncing a ball back and forth with their paddles. The ball speeds up and changes angle depending on where it hits the paddle, keeping each rally unpredictable. First player to reach the score `10` wins.

## Controls

| Player | Move Up | Move Down |
|--------|---------|-----------|
| Player 1 (left) | `W` | `S` |
| Player 2 (right) | `↑` | `↓` |

## Building

```bash
mkdir build && cd build
cmake ..
cmake --build .
```

## Web Build

```bash
mkdir build-web && cd build-web
emcmake cmake ..
emmake make
python3 -m http.server 8080
# Open http://localhost:8080/long.html
```

## Demo

https://github.com/user-attachments/assets/6197c04a-be6d-44e9-b72e-6fc84ecdb448
