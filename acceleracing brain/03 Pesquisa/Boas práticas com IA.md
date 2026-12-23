# Acceleracing - Boas práticas de desenvolvimento com IA

Dec 16, 2026 · @icaro

## Resumo

A comunidade e o Fábio Akita convergem no mesmo ponto: com IA, o que dá resultado é processo de engenharia (plano, testes, commits pequenos, revisão humana e um arquivo de contexto do projeto), não a ferramenta.

O Acceleracing já tem a base mais difícil, que é a documentação de decisões. Falta transformar isso em regras de trabalho e em testes, antes de escrever código.

Status: tudo neste doc é pesquisa e sugestão. Nada aqui foi aprovado como decisão do projeto.

## Práticas da comunidade

Quase nenhum post do Reddit veio direto na busca. O que segue sai de compilações dessas discussões (r/ClaudeAI, r/ExperiencedDevs), de artigos de devs e da documentação oficial do Claude Code. Entram só os pontos que se repetem em várias fontes.

1. Planejar antes de codar: explorar, planejar, implementar, fazer commit. Se algo sai do trilho, volta pro plano em vez de remendar no meio. ([docs oficiais](https://code.claude.com/docs/en/best-practices), [dicas do time](https://support.claude.com/en/articles/14554000-advanced-claude-code-usage-tips))
2. Arquivo de contexto fixo (CLAUDE.md ou AGENTS.md) lido no começo de toda conversa, com comandos, estilo e regras. Dica recorrente: curto, por volta de 200 linhas.
3. Tarefas pequenas e commits frequentes, nunca o sistema inteiro de uma vez. ([Addy Osmani](https://addyosmani.com/blog/ai-coding-workflow/))
4. Testes primeiro (TDD): define o teste, a IA implementa até passar.
5. Tratar a IA como dev júnior: rápida, confiante, com pouco contexto e propensa a erro.
6. Segunda opinião: uma instância escreve o plano, outra revisa.
7. O humano continua dono do código e valida tudo; a IA costuma mudar e parar sem testar.

Específico de firmware (ESP32):

- Risco principal: código que compila, mas com pinos, registradores, tempos ou suposições elétricas errados.
- Rende mais com spec clara, versões de biblioteca fixas, código de referência e ciclo curto de verificação ([Espressif](https://developer.espressif.com/blog/2026/04/developing-a-rust-iot-app-with-ai/)).

## O que o Fábio Akita fala

A tese central dele: o segredo não é a ferramenta nem ter muitos agentes, é processo de engenharia — XP, testes, CI, pair programming, refatoração constante, código pequeno, deploy automatizado e feedback rápido ([toolkit, mai/2026](https://akitaonrails.com/2026/05/24/dicas-e-toolkit-de-ia-do-akita-ai-jail-ai-memory-ai-usagebar/)).

Do [Do Zero à Pós-Produção em 1 Semana](https://akitaonrails.com/2026/02/20/do-zero-a-pos-producao-em-1-semana-como-usar-ia-em-projetos-de-verdade-bastidores-do-the-m-akita-chronicles/):

- Pair programming com o agente, não gerador de código. “IA programando sozinha é a receita pro desastre.”
- “O humano decide o quê. O agente decide o como.”
- “O sistema correto emerge da iteração, não da especificação.”
- Dar ao agente o contexto de domínio que ele não tem, e cortar over-engineering quando ele complica.
- “TDD é mais importante com IA, não menos.”
- “Cada commit em master é production-ready”, com CI e análise de segurança em todo commit. “Segurança não é fase — é hábito.”
- Refatoração contínua, em commits pequenos.
- CLAUDE.md como documentação viva, que cresce com as armadilhas e padrões já resolvidos.
- “Você é o freio. Você é o code review.”

Do [Clean Code for AI Agents](https://akitaonrails.com/en/2026/04/20/clean-code-for-ai-agents/) (código que o agente lê):

- Funções de 4 a 20 linhas; arquivos abaixo de 500 linhas, idealmente 200–300.
- Nomes fáceis de achar com busca; evitar nomes genéricos como data, handler, Manager.
- Comentário explica o porquê, não o quê; citar o bug ou commit quando uma linha existe por causa dele.
- Testes rodam com um único comando, sem preparo manual. Toda função nova ganha teste; todo bug corrigido ganha teste de regressão.
- Arquivo de regras curto, imperativo, e listando os padrões defensivos (retry, timeout), porque o agente não os coloca sozinho.

Pra quem está aprendendo ([IA e estudantes](https://ailair.akitaonrails.com/students/)): ele diz que sênior pode delegar quase tudo, mas iniciante deve escrever o máximo à mão e revisar tudo. “Se você não consegue explicar uma mudança, não está pronto pra aceitá-la.”

## Como o Acceleracing está

O ponto mais forte é a documentação de decisões; o que falta é tudo que depende de código existir (repositório, testes, CI). A coluna Situação é minha leitura, pra você ajustar.

| Prática | Onde o Acceleracing está hoje | Situação |
| --- | --- | --- |
| Humano decide o quê | Regra de não decidir sozinho; sugestões ficam em “Sem decisão” | Forte |
| Planejar antes de codar | Arquitetura, diagramas, grill-me do painel e do site | Forte |
| Documentação viva | Painel Acceleracing.md (T1–T29) e doc do site (S1–S50) | Forte |
| Arquivo de regras curto pro agente | Os docs são longos; não existe ainda um CLAUDE.md curto com comandos e regras | Falta |
| Testes primeiro | Há “Pontos de atenção nos testes” (logs, supervisor, memória TLS), mas nenhum teste automatizado planejado | Parcial |
| Commits pequenos e CI | Ainda não há repositório | Falta |
| Segurança como hábito | No papel: lacre HMAC (T22), regras S36, LGPD. Falta checagem automática no código | Parcial |
| Iterar em vez de especificar tudo | Muita especificação antes da primeira linha; o app de teste no celular seria o primeiro ciclo curto | Atenção |
| Cortar excesso de escopo | Site já tem XP, Desafios, escuderia, seguidores; o mínimo da primeira versão não está definido | Atenção |
| Conferir hardware no datasheet | Ordem conversada: lógica primeiro no PC/celular, hardware depois | Parcial |

Experiência do Ícaro: TypeScript em nível júnior, de trabalho numa empresa anterior; C++ só da faculdade, quase nada lembrado.

Sugestão (Sem decisão), seguindo o Akita: no site, revisar toda mudança e escrever à mão as partes que quiser aprender. No painel em C++, pedir que o agente explique cada mudança antes de aceitar, e só aceitar o que der pra explicar.

## Rascunho de regras de trabalho (Sem decisão)

Sugestões pra virar o arquivo de regras do agente (CLAUDE.md) de cada parte. Nenhuma está aprovada.

1. Arquivo de regras curto por repositório (painel em C++ e site em TypeScript), com comandos de compilar e testar, estilo e o que nunca fazer. Os docs de decisão continuam sendo a referência longa.
2. O humano decide o quê; o agente propõe o como e não toma decisão de projeto sozinho. Sugestão nova vai pra “Sem decisão”.
3. Toda tarefa começa com um plano curto, aprovado antes de qualquer código.
4. Tarefa pequena: uma função ou um comportamento por vez, um commit por tarefa.
5. Teste antes do código, rodando com um comando só. Toda correção de bug ganha teste de regressão.
6. Lógica do painel (volta, CSV, lacre) separada do hardware, pra rodar e ser testada no PC e no celular.
7. Qualquer código que toca pino, registrador ou tempo é conferido contra o datasheet antes de ir pra placa.
8. CI desde o primeiro commit: compila, roda os testes e faz checagem de segurança.
9. Funções curtas, arquivos pequenos, nomes fáceis de buscar, comentário explicando o porquê.
10. Primeiro ciclo curto: o app de teste no celular, antes de expandir o site.
11. Revisão humana de toda mudança: se não dá pra explicar, não entra.

Aprovados em 16/12/2026: a esteira de teste de código (itens 5 e 8), registrada como T31 no painel e S51 no site, e o app de teste no celular como primeira etapa (item 10), registrado como T30 no painel. Os demais itens seguem sem decisão.

Aprovado em 22/12/2026, divisão de agentes no desenvolvimento:

- **Orquestrador:** separa as tarefas em partes, com cada passo bem explicado pro codificador.
- **Codificador:** analisa as melhores maneiras de implementar e otimizar as funções e codifica na prática.
- **Supervisor:** fica de olho em alucinação e cobra o codificador pra que o desenvolvimento siga os padrões corretos e os limites definidos pelo Ícaro.
- **Regra de tecnologia nova:** toda tecnologia pesquisada e aplicada deve ser notificada, com o que é, por que está sendo inserida, prós e contras, por que foi pensada pro sistema e a comparação com o que o projeto já tem.

## Fontes

- [Claude Code: best practices (docs oficiais)](https://code.claude.com/docs/en/best-practices)
- [Claude Code power user tips](https://support.claude.com/en/articles/14554000-advanced-claude-code-usage-tips)
- [Claude Code Tips & Tricks, compilado do Reddit](https://christine1729.github.io/cctips.html)
- [Resumo do debate do r/ExperiencedDevs (DEV)](https://dev.to/uno-platform/any-devs-actually-getting-a-leg-up-using-ai-tools-265b)
- [Addy Osmani: My LLM coding workflow going into 2026](https://addyosmani.com/blog/ai-coding-workflow/)
- [Espressif: Developing a Rust IoT app with AI](https://developer.espressif.com/blog/2026/04/developing-a-rust-iot-app-with-ai/)
- [Akita: Do Zero à Pós-Produção em 1 Semana](https://akitaonrails.com/2026/02/20/do-zero-a-pos-producao-em-1-semana-como-usar-ia-em-projetos-de-verdade-bastidores-do-the-m-akita-chronicles/)
- [Akita: Clean Code for AI Agents](https://akitaonrails.com/en/2026/04/20/clean-code-for-ai-agents/)
- [Akita: Dicas e Toolkit de IA](https://akitaonrails.com/2026/05/24/dicas-e-toolkit-de-ia-do-akita-ai-jail-ai-memory-ai-usagebar/)
- [Akita: IA e estudantes](https://ailair.akitaonrails.com/students/)

---
Voltar: [[00 Estado atual]] · [[00 Regras do projeto]] · [[06 Sem decisão]]
