---
tags: [decisao, painel, status/aprovado]
---
# T34 - Colunas iguais pra todo aparelho

**Decisão:** O CSV tem as mesmas colunas em qualquer aparelho. A placa decodifica a mensagem UBX e grava os valores em colunas de texto (o UBX é binário e não entra cru no CSV). O que o aparelho não tiver como preencher fica vazio. O nome do aparelho que gerou o CSV fica sempre registrado no cabeçalho, seja placa, celular ou qualquer outro (complementa [[T26 - Configurações na página da placa|T26]], [[T33 - Aparelho no CSV|T33]]). A lista completa de colunas do formato 1 ainda está em aprovação

**Motivo:** Um formato só pro site ler, venha de onde vier ([[T32 - Sistema híbrido, pra qualquer hardware|T32]]), e sempre saber qual aparelho gerou cada sessão.

---
Parte de [[Painel - Decisões técnicas]] · [[00 Estado atual]]
