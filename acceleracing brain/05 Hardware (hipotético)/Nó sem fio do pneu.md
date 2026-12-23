# Nó sem fio do pneu

**Status: estudo hipotético. O painel aprovado prevê sensores ligados por cabo CAN (T1, T2). Isto está em [[06 Sem decisão]].**

## Arquitetura

- Um nó por roda: ESP32-C3 Super Mini + sensor MLX90614 (GY-906) + 3 pilhas AA NiMH, numa caixa IP68 (Rohdbox 110x110x60 mm).
- Manda por ESP-NOW, 10 vezes por segundo, pro ESP32 da caixa do GPS ([[Kit celular como display]]), que guarda e repassa ao celular por Bluetooth.
- Pacote: ID do canto (T17), número de sequência, temperatura do objeto, temperatura ambiente, tensão da bateria em mV. A caixa central marca a hora do GPS.

## Vedação contra chuva

- "Olho": furo tampado com filme de polietileno (deixa o infravermelho passar) colado com silicone neutro → [[Janela infravermelha]]
- Tubo de PVC de 20 mm na frente, inclinado 5 a 10° pra baixo.
- Sensor de lado, a ~10 cm, mirando o ombro do pneu, fora do jato.
- Sílica gel, verniz nas placas, fios soldados.

## Custo

Uma roda: R$ 270,48 (sensor R$ 82,90 SmartKits SK1233; ESP32-C3 R$ 36,50; caixa R$ 46,28; suporte 3xAA R$ 14,90; pilhas R$ 53,91; carregador R$ 35,99).
Quatro rodas: R$ 920,04 (3 cartelas de pilhas, um carregador só).
Sem preço: filme, cano de PVC, silicone, 2 resistores 100k por nó, sílica, verniz, fio, Dual Lock.

## Testes pendentes

1. Bluetooth e ESP-NOW juntos no ESP32 central.
2. Duração das pilhas, medida com multímetro.
3. Calibração do filme (mesmo pneu com e sem filme).
4. Gota parada no filme.

Pinos, ângulo do tubo e divisor da bateria são sugestões.

Arquivo: PDF "No sem fio pneu Acceleracing".

---
Voltar: [[00 Estado atual]]
