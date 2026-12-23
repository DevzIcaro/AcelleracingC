---
tags: [decisao, site, status/aprovado]
---
# S17 - Cloudflare como prioridade

**Decisão:** Todo acesso ao servidor passa pela Cloudflare (túnel), tanto o sistema web quanto o sistema em C++ do painel quando manda dados pro servidor. Vale mesmo com o servidor do amigo tendo IP fixo

**Motivo:** Sem abrir porta no roteador, o IP de casa fica escondido; vem HTTPS, proteção contra ataque e cache de graça; se o IP mudar, nada quebra.

---
Parte de [[Site - Decisões técnicas]] · [[00 Estado atual]]
