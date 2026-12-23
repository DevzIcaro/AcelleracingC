---
tags: [decisao, painel, status/aprovado]
---
# T32 - Sistema híbrido, pra qualquer hardware

**Decisão:** O sistema pode ser usado por qualquer um: no celular ou num painel feito à mão com microcontrolador. Ele identifica de onde vêm os dados: se o sinal do GPS chega em UBX, tem uma placa que suporta e o sistema usa a placa; se não chega, troca pro que o dispositivo tiver (ex.: o GPS do celular). Pra saber qual é o dispositivo, o sistema pede permissão. Estrutura do código: um núcleo em C++ só com a lógica (volta, sessão, CSV), adaptadores pra cada fonte e saída de dados (GPS UBX ou do celular, pneus, tela, armazenamento) e um alvo pra cada tipo de painel

**Motivo:** Validar e melhorar ao mesmo tempo o uso pelo celular e o painel que está sendo montado, com o mesmo sistema.

---
Parte de [[Painel - Decisões técnicas]] · [[00 Estado atual]]
