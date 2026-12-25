---
tags: [decisao, painel, status/aprovado]
---
# T22 - Assinatura do CSV

**Decisão:** Ao criar o CSV de cada sessão, a placa grava uma assinatura do arquivo, feita com uma chave secreta guardada só na placa (HMAC), como um lacre: se alguém mudar qualquer número, o lacre quebra, e ninguém consegue refazer sem a chave. Assim o piloto pode passar o CSV por pendrive tranquilo. Cada painel tem a sua chave individual, e o site sabe qual é a de cada um: se uma vazar, só aquele painel fica comprometido e só a chave dele é trocada. O site usa essa assinatura pra saber se um CSV é o mesmo arquivo e recusar os que foram alterados ([[S41 - Sessão repetida|S41]] do site) Atualizado pelo [[T43 - Lacre por assinatura digital, chave própria de cada aparelho|T43]]: o HMAC foi trocado por assinatura digital com chave própria de cada aparelho.

**Motivo:** A sessão não pode ser editada; um CSV alterado fora do site não pode entrar como se fosse o original.

---
Parte de [[Painel - Decisões técnicas]] · [[00 Estado atual]]
