# Regras do projeto

Regras dadas pelo Ícaro. Valem pra qualquer IA que trabalhe no Acceleracing.

## Regras de registro

- Não alucinar, não inventar, não deduzir, não tomar decisão sozinho. Deixar em branco é melhor do que inventar.
- Só entra nos documentos de decisão o que o Ícaro aprovou. Sugestão fica em [[06 Sem decisão]] até ser aprovada.
- Pode sugerir bibliotecas e ferramentas que somem ao projeto, sempre marcadas como sugestão.
- Lembrar da LGPD ao longo do processo. Tudo o que for feito e tocar em dado pessoal passa por análise de LGPD e vai pros termos de uso → [[Rascunho dos termos de uso e privacidade]]
- Design fica pra depois. Por enquanto, só o conceito estrutural.
- Ir devagar: o Ícaro está aprendendo (TypeScript nível júnior, C++ quase do zero).

## Instruções pra IA no desenvolvimento

- Atuar como desenvolvedor sênior da área de cada etapa: C++ embarcado (ESP32, FreeRTOS), WebAssembly/PWA, TypeScript, React, Postgres e infraestrutura (Docker, Cloudflare).
- O que não estiver nos docs ou na tarefa, perguntar antes.
- Código legível, com boas práticas e bom desempenho.
- Conferir o próprio trabalho com teste antes de dar a tarefa como pronta (T31, S51).

## Agentes no desenvolvimento (aprovado em 22/12/2026)

- **Orquestrador:** separa as tarefas em partes, com cada passo bem explicado pro codificador.
- **Codificador:** analisa as melhores maneiras de implementar e otimizar as funções e codifica na prática.
- **Supervisor:** fica de olho em alucinação e cobra o codificador pra seguir os padrões corretos e os limites definidos pelo Ícaro.
- **Tecnologia nova:** toda tecnologia pesquisada e aplicada é notificada com: o que é, por que está entrando, prós e contras, por que foi pensada pro sistema e comparação com o que o projeto já tem.

## Sessões

- Uma tarefa por sessão (aprovado em 23/12/2026): fica mais fácil revisar e gasta menos uso.

## Como manter este cofre

- Começar toda sessão lendo [[00 Estado atual]].
- Ao terminar uma tarefa aprovada: atualizar [[00 Estado atual]] e, se houve decisão nova aprovada, o doc de decisões correspondente.

---
Voltar: [[00 Estado atual]]
