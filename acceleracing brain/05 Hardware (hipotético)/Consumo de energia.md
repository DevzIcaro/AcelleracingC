# Consumo de energia (estimativa)

**Estimativa pelas fichas técnicas. O valor real sai medindo com multímetro.**

| Projeto | Consumo médio | Bateria | Duração estimada |
| --- | --- | --- | --- |
| Caixa central, GPS + Bluetooth (power bank) | 110 a 150 mA | Xiaomi 10.000 mAh (~5.500 mAh úteis a 5 V) | ~37 a 50 h |
| Caixa central com os nós das rodas | 140 a 170 mA | Xiaomi 10.000 mAh | ~32 a 39 h |
| Caixa central, versão pilhas (4 AA) | 110 a 170 mA | 2.500 mAh | ~12 a 18 h |
| Nó da roda, rádio sempre ligado | ~85 mA | 3 AA, 2.500 mAh | ~23 a 29 h |
| Nó da roda, com economia de energia | ~20 a 30 mA | 3 AA, 2.500 mAh | ~65 a 125 h |

Base: ESP32 recebendo ~95–100 mA e transmitindo BLE ~130 mA; DevKit gasta ~6,5 mA a mais; NEO-M8N 21 mA contínuo (~25 mA a 10 Hz); MLX90614 ~2 mA. O ESP32-C3 com rádio ligado (~80 mA) não foi confirmado na ficha.

O celular é o que acaba primeiro.

Ver: [[Kit celular como display]] · [[Nó sem fio do pneu]]

---
Voltar: [[00 Estado atual]]
