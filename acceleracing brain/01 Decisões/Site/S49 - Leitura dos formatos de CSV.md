---
tags: [decisao, site, status/aprovado]
---
# S49 - Leitura dos formatos de CSV

**Decisão:** O site lê a versão do formato no cabeçalho de cada CSV ([[T29 - Versão do formato do CSV|T29]] do painel) e mantém um leitor pra cada versão, então arquivo antigo continua abrindo sempre

**Motivo:** Nada quebra quando o formato mudar no futuro.

---
Parte de [[Site - Decisões técnicas]] · [[00 Estado atual]]
