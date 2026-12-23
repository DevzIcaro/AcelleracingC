---
tags: [decisao, painel, status/aprovado]
---
# T21 - DESTAQUE envio seguro (TLS) só com a sessão encerrada

**Decisão:** A conexão segura (TLS) com o servidor só é aberta no box, com a sessão encerrada. Ordem obrigatória: 1) fecha o arquivo da sessão no cartão; 2) para as tarefas da pista (cálculo de volta, leitura do CAN, fila do cartão); 3) liga o Wi-Fi; 4) abre a conexão, manda o CSV e fecha, liberando a memória. Durante o envio rodam só a tela num menu simples, o Wi-Fi e o envio. Na pista, o TLS não existe

**Motivo:** O TLS pede uns 40 a 50 KB de RAM no pico, e o ESP32 tem uns 300 KB livres. Com a sessão encerrada, nada disputa memória e o CSV não sai pela metade.

---
Parte de [[Painel - Decisões técnicas]] · [[00 Estado atual]]
