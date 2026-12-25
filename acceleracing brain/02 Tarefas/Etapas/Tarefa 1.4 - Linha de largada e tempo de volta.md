---
tags: [tarefa, status/andamento]
---
# Tarefa 1.4 - Linha de largada e tempo de volta

**Etapa:** Etapa 1 — Núcleo do painel em C++ (sem hardware) · **Status:** Em andamento (24/12/2026). Funciona com circuitos simulados; falta conferir com a gravação real da 0.5

Linha de largada e tempo de volta

Cruzamento da linha de largada/chegada, tempo de cada volta, última volta e melhor volta.
Pronto quando: o teste confere os tempos das voltas gravadas na 0.5.

**Feito até aqui:** `lib/nucleo/src/cronometro.*` e `test/test_cronometro/`. A hora da passagem é calculada entre o ponto de antes e o de depois da linha.

**Aprovado ([[T44 - Largada automática em circuito novo|T44]]):** num circuito novo, a linha fica sozinha uns 10 m depois do ponto A, até o piloto corrigir.

**Sugestões a confirmar:** 15 m de linha pra cada lado; antes da primeira passagem a volta é a número 0.

**Erro típico no simulado (metade das voltas fica abaixo disso):** GPS tipo M8N a 15 m/s, uns 0,05 a 0,08 s; celular a 10 m/s, uns 0,2 s.

---
Anterior: [[Tarefa 1.3 - Fechar a volta e cadastrar o circuito]] · Próxima: [[Tarefa 1.5 - Numeração de circuito novo]]
Parte de [[Tarefas]] · [[Andamento]]
