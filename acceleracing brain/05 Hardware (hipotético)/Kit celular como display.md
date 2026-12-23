# Kit celular como display (MVP por GPS)

**Status: cenário hipotético. Nada comprado, nada aprovado como decisão.**

Celular Android velho como tela, num suporte antivibração no volante, recebendo GPS externo por Bluetooth (BLE). Não precisa de cabo até o celular.

## Arquitetura

- ESP32 DevKit + GPS NEO-M8N (10 leituras/s). Opção mais barata: NEO-6M (5 leituras/s, só GPS).
- Tudo numa caixa vedada IP68 (Rohdina 160x120x80 mm, branca), presa com cinta de velcro. GPS por baixo da tampa, antena pra cima. Sílica gel dentro, nenhum furo.
- Alimentação: power bank Xiaomi 22.5W 10.000 mAh com cabo integrado, no modo de baixa corrente (aperta o botão duas vezes; pode desligar depois de ~2 h, testar em casa por 3 h).
- Versão alternativa: 4 pilhas AA NiMH (ESP32 pode reiniciar perto do fim da carga).
- Escolhido em 21/12/2026: manter o power bank, e não trocar por células de lítio soltas (o power bank já é lítio, com proteção).

## Lista de compras (versão power bank, com NEO-M8N)

| Item | Preço |
| --- | --- |
| Suporte de celular antivibração de moto | R$ 81,48 |
| GPS NEO-M8N (SmartKits SK5673) | R$ 119,90 |
| ESP32 DevKit | R$ 35,28 |
| Jumpers | R$ 21,60 |
| Caixa Rohdina 160x120x80 mm IP68 | R$ 41,63 |
| Velcro 25 mm, 5 m | R$ 19,20 |
| Power bank Xiaomi 22.5W 10.000 mAh | R$ 189,00 |
| Cabo USB em L (dispensável se o ESP32 for USB-C) | R$ 39,90 |
| **Total** | **R$ 547,99** |

Com NEO-6M (SmartKits SK1128, R$ 37,90): R$ 465,99.

## Arquivos

- Planilha: "Acceleracing - Kit celular como display" (claude.ai)
- PDFs: Manual kit celular display, Caixa rastreador GPS, Caixa GPS com power bank
- 3D: "Acceleracing - Dispositivos no kart"

Ver também: [[Nó sem fio do pneu]] · [[Consumo de energia]]

---
Voltar: [[00 Estado atual]]
