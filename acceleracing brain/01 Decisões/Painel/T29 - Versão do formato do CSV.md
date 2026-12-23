---
tags: [decisao, painel, status/aprovado]
---
# T29 - Versão do formato do CSV

**Decisão:** Cada CSV grava no cabeçalho a versão do formato (ex.: “formato 1”), dentro do arquivo e não no nome, protegida pelo lacre ([[T22 - Assinatura do CSV|T22]]). O site mantém um leitor pra cada versão ([[S49 - Leitura dos formatos de CSV|S49]] do site)

**Motivo:** Quando uma atualização mudar colunas, o site continua lendo arquivos antigos e novos. No nome, a informação se perderia se alguém renomeasse o arquivo.

---
Parte de [[Painel - Decisões técnicas]] · [[00 Estado atual]]
