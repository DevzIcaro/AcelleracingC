---
tags: [decisao, site, status/aprovado]
---
# S36 - Segurança das regras

**Decisão:** 1) Toda permissão é checada no servidor, nunca só na tela. 2) Row Level Security do Postgres: o banco só devolve as linhas que aquele usuário pode ver. 3) Registro de quem acessou o quê, principalmente o master e as escuderias. 4) Limite de tentativas de login e de código (e-mail ou SMS): 10 tentativas, depois 10 minutos de espera

**Motivo:** Esconder botão não protege nada; com RLS, mesmo um bug no código não vaza dado; o registro ajuda na LGPD; o limite impede ficar chutando senha ou código.

---
Parte de [[Site - Decisões técnicas]] · [[00 Estado atual]]
