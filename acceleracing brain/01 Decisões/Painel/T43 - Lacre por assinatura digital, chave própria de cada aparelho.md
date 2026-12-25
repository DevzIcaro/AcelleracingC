---
tags: [decisao, painel, status/aprovado]
---
# T43 - Lacre por assinatura digital, chave própria de cada aparelho

**Decisão:** O lacre do [[T22 - Assinatura do CSV|T22]] deixa de ser HMAC e passa a ser uma assinatura digital, em todos os aparelhos (celular e placa). No primeiro uso, com internet, o aparelho gera um par de chaves: a privada fica só no aparelho (no celular, guardada pela WebCrypto do navegador como não exportável) e a pública vai pro site, ligada à conta, contando como mais um painel ([[S46 - Mais de um painel por conta|S46]]). No fim de cada sessão o aparelho assina o CSV, e a assinatura vai na última linha junto com o ID da sessão ([[T36 - Linha do lacre no CSV|T36]], formato igual). O site confere com a chave pública daquele aparelho e também confere se a sessão é fisicamente possível (velocidade, saltos de posição, tempo de volta). Se a chave do celular se perder, o aparelho é cadastrado de novo e as sessões antigas continuam válidas

**Motivo:** No PWA, um HMAC deixaria a mesma chave no código pra todo mundo; com chave por aparelho, um vazamento atinge só aquele aparelho, o site não guarda segredo e a assinatura funciona offline. Um jeito só de conferir pra celular e placa.

---
Parte de [[Painel - Decisões técnicas]] · [[00 Estado atual]]
