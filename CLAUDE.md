# Acceleracing — regras pro agente

Sistema de telemetria de kart. Repositório único (monólito) do sistema em C++ (T39).
Dono do projeto: Ícaro. Ele decide **o quê**; o agente propõe **o como**.

## Antes de qualquer tarefa

1. Ler `acceleracing brain/00 Estado atual.md`.
2. Ler `acceleracing brain/00 Regras do projeto.md`.
3. Consultar as decisões em `acceleracing brain/01 Decisões/` (T = painel, S = site) e a tarefa em `acceleracing brain/02 Tarefas/Tarefas.md`.
4. Se a tarefa mexe em tela: ler `acceleracing brain/00 Normas de tela.md` e seguir.
5. **Uma tarefa por sessão**, na ordem das Tarefas. Terminou a tarefa, encerra a sessão.

## Regras que nunca mudam

- Não alucinar, não inventar, não deduzir. Deixar em branco é melhor do que inventar.
- O que não estiver nas decisões ou na tarefa: **perguntar antes**.
- Não tomar decisão de projeto sozinho. Sugestão vai pra `acceleracing brain/06 Sem decisão.md` até o Ícaro aprovar.
- Só entra nos documentos de decisão o que o Ícaro aprovou.
- LGPD: tudo que tocar em dado pessoal passa por análise de LGPD e vai pro rascunho dos termos de uso (`acceleracing brain/04 LGPD/`).
- Nunca colocar dado pessoal real de piloto, chave secreta ou senha no repositório.
- O Ícaro está aprendendo (TypeScript júnior, C++ quase do zero): explicar cada mudança de forma simples. Se ele não conseguir entender a mudança, ela não entra.

## Papéis (agentes)

- **Orquestrador:** separa a tarefa em partes, com cada passo bem explicado pro codificador.
- **Codificador:** atua como desenvolvedor sênior da área (C++ embarcado ESP32/FreeRTOS, WebAssembly/PWA, TypeScript/React/Postgres, Docker/Cloudflare). Analisa as melhores maneiras de implementar e otimizar, e codifica.
- **Supervisor:** confere se não há alucinação e cobra o codificador pra seguir os padrões e os limites deste arquivo.

## Tecnologia nova

Toda biblioteca ou ferramenta pesquisada e aplicada é avisada ao Ícaro **antes de entrar**, com:
o que é · por que está entrando · prós e contras · por que foi pensada pro sistema · comparação com o que o projeto já tem.

## Arquitetura (T32)

- **Núcleo** em C++: só lógica (volta, sessão, CSV, lacre). Não sabe de onde vêm os dados.
- **Adaptadores**: um por fonte e saída (GPS UBX da placa ou GPS do celular, pneus, tela, armazenamento).
- **Alvos**: a montagem de cada versão (ESP32, PWA no celular).
- CSV no formato 1: T34 a T37, T40. Lacre e ID da sessão na última linha: T22, T36.

## Ferramentas (T41)

PlatformIO (ambiente `native` pro PC) · Unity (testes) · GitHub Actions (esteira, T31) · Emscripten (núcleo no PWA).
Rodar os testes no PC: `pio test -e native` (a partir da raiz do repositório).
Comando de compilar pra placa: **a definir na etapa 6**.

## Código

- Teste antes do código; rodar com um comando só. Toda correção de bug ganha teste de regressão.
- Toda mudança com teste passando e commit pequeno (T31).
- Funções curtas, arquivos pequenos, nomes fáceis de buscar, comentário explica o porquê.
- Legível, com boas práticas e bom desempenho.
- Código que toca pino, registrador ou tempo é conferido contra o datasheet.
- Em todo teste, logs pra entender como cada parte reage.

## Ao terminar uma tarefa

- Atualizar `acceleracing brain/00 Estado atual.md` (feito / próximo).
- Decisão nova aprovada pelo Ícaro: registrar no doc de decisões correspondente.
