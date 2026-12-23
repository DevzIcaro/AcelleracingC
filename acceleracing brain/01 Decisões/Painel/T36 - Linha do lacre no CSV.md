---
tags: [decisao, painel, status/aprovado]
---
# T36 - Linha do lacre no CSV

**Decisão:** A última linha do CSV, separada das outras, leva: 1) um ID aleatório da sessão, gerado na hora; 2) o lacre da sessão ([[T22 - Assinatura do CSV|T22]]), calculado com todos os valores do arquivo gerado naquele momento mais esse ID, usando a chave secreta. Mudou qualquer valor ou o ID, o lacre quebra. O site confere essa linha e marca a sessão como lacrada ou não lacrada

**Motivo:** Um código só aleatório não protege os dados, porque não tem ligação com os números; o lacre calculado com os valores detecta qualquer mudança. O ID identifica cada sessão e ajuda a achar sessão repetida ([[S41 - Sessão repetida|S41]]).

---
Parte de [[Painel - Decisões técnicas]] · [[00 Estado atual]]
