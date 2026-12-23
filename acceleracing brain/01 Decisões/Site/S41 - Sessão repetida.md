---
tags: [decisao, site, status/aprovado]
---
# S41 - Sessão repetida

**Decisão:** Se a mesma sessão chegar duas vezes (ex.: envio automático e depois CSV manual), o site compara e identifica que é igual, e pergunta pro piloto se ele quer substituir ou descartar. Pra saber que é o mesmo arquivo, a placa grava uma assinatura de cada sessão quando cria o CSV ([[T22 - Assinatura do CSV|T22]] do painel), e o site confere. Se o CSV foi alterado, a assinatura não bate e o site recusa, o que mantém a regra de não editar ([[S32 - Apagar uma sessão|S32]])

**Motivo:** Evitar sessão duplicada.

---
Parte de [[Site - Decisões técnicas]] · [[00 Estado atual]]
