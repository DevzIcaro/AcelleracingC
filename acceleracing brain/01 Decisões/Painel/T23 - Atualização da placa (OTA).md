---
tags: [decisao, painel, status/aprovado]
---
# T23 - Atualização da placa (OTA)

**Decisão:** Prioridade pro Wi-Fi: a versão nova fica no servidor, e quando a placa conecta no box, ela baixa e instala sozinha, pelo túnel da Cloudflare. Se der problema no meio da instalação, a placa volta sozinha pra versão anterior. Plano B: USB. O código em C++ também fica guardado no servidor

**Motivo:** Prático quando tiver várias placas; o USB continua como alternativa (como já era a ideia de USB + OTA).

---
Parte de [[Painel - Decisões técnicas]] · [[00 Estado atual]]
