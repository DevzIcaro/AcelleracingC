---
tags: [tarefa, status/andamento]
---
# Tarefa 1.3 - Fechar a volta e cadastrar o circuito

**Etapa:** Etapa 1 — Núcleo do painel em C++ (sem hardware) · **Status:** Em andamento (24/12/2026). Funciona com circuitos simulados; falta conferir com a gravação real da 0.5

Fechar a volta e cadastrar o circuito — [[T12 - Cadastro de circuito|T12]]

Detectar quando o kart sai do ponto A e volta ao ponto A; aí o traçado fica conhecido e o circuito é cadastrado.
Pronto quando: com o GPS gravado na 0.5, o teste detecta o fechamento da primeira volta.

**Feito até aqui:** `lib/nucleo/src/detector_de_volta.*`, `lib/simulador/` (GPS simulado) e `test/test_volta/`. A volta fecha quando o kart repassa por um trecho no mesmo sentido, então o cruzamento do oito não engana.

**Sugestões a confirmar com gravação real:** volta mínima de 100 m, afastamento mínimo de 40 m do ponto A, 10 m de tolerância entre passadas.

**Falta:** dar nome e guardar o circuito (tarefa 1.5).

---
Anterior: [[Tarefa 1.2 - Horário]] · Próxima: [[Tarefa 1.4 - Linha de largada e tempo de volta]]
Parte de [[Tarefas]] · [[Andamento]]
