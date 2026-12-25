# Estado atual

Primeira nota a ler em qualquer sessão. Atualizada em 25/12/2026.

## Onde o projeto está

- Projeto ainda teórico: nenhum hardware comprado. Código começou em 24/12/2026, pelo núcleo em C++.
- Decisões aprovadas do painel: T1 a T44 → [[Painel - Decisões técnicas]]
- T32 (22/12/2026): sistema híbrido. Detecta se o GPS chega em UBX (tem placa) ou usa o que o dispositivo tiver (ex.: celular), pedindo permissão pra identificar o dispositivo. Código em núcleo + adaptadores + alvos.
- T33 (22/12/2026): o CSV grava de qual aparelho e fonte de GPS vieram os dados. Identificação do aparelho entrou nos termos de uso.
- T34 (22/12/2026): mesmas colunas no CSV pra todo aparelho; UBX decodificado em colunas; o que não der pra preencher fica vazio; nome do aparelho sempre no cabeçalho. Lista completa do formato 1 em aprovação.
- T35 (22/12/2026): uma linha por ponto do GPS, com a temperatura mais recente de cada canto.
- T36 (22/12/2026): última linha do CSV com ID aleatório da sessão + lacre calculado com todos os valores do arquivo e o ID.
- T37 (22/12/2026): colunas do CSV formato 1 fechadas (cabeçalho, linhas com hora UTC, lat, lon, velocidade, 4 temperaturas e número da volta, linha do lacre).
- T38: celular por PWA, por enquanto.
- T39: um repositório só (monólito) pro sistema em C++, nesta pasta.
- T40: precisão da posição, versão do programa e fuso entram no CSV.
- T41: ferramentas aprovadas: PlatformIO (com ambiente native), Unity, GitHub Actions, Emscripten.
- T42: app de teste hospedado no Cloudflare Pages.
- S52 (24/12/2026): selos de confiança no site, "lacrada (placa)" e "assinada (celular)". XP do celular ainda em aberto.
- T44 (25/12/2026): em circuito novo a largada é posicionada sozinha, e o circuito já aparece com o ajuste dela assim que a volta fecha.
- T43 (24/12/2026): o lacre vira assinatura digital com chave própria de cada aparelho (celular e placa), no lugar do HMAC.
- CLAUDE.md escrito na raiz do repositório (22/12/2026).
- Agentes aprovados: orquestrador, codificador e supervisor → [[00 Regras do projeto]]
- Decisões aprovadas do site: S1 a S51 → [[Site - Decisões técnicas]]
- Ordem de trabalho: [[Tarefas]] (etapas 0 a 6).
- Regras de trabalho pra IA: [[00 Regras do projeto]]
- Normas de toda tela (fluidez, ícones, cores, gamificação): [[00 Normas de tela]]

## Feito

- Arquitetura do painel e do site documentada (T1–T31, S1–S51).
- Primeira etapa definida: app de teste no celular, com o núcleo em C++ rodando como PWA (T30).
- Esteira de teste automática em toda mudança (T31, S51).
- Pesquisa de boas práticas com IA → [[Boas práticas com IA]]
- Rascunho dos termos de uso e LGPD → [[Rascunho dos termos de uso e privacidade]]
- Estudos de hardware (hipotéticos, nada comprado) → [[Kit celular como display]], [[Nó sem fio do pneu]], [[Consumo de energia]], [[Janela infravermelha]]
- Cofre do Obsidian criado na pasta do projeto (22/12/2026).

## Andamento

Feito, em andamento e a fazer, tarefa por tarefa: [[Andamento]]

## Direção (23/12/2026)

Primeiro construir o sistema e validar só com o celular (PWA, T30, T38). Hardware (caixa do GPS, sensores de pneu) entra depois, como upgrade, um de cada vez.

## Validação (24/12/2026)

Primeiro na cidade, num mini circuito. Kartódromo em breve.

## Próximo

1. Ligar o Cloudflare Pages na pasta `app/` ([[Tarefa 2.6 - Hospedar com HTTPS]]) e abrir o app de teste no celular.
2. Testar na cidade e salvar a gravação ([[Tarefa 0.5 - Gravar dados reais de GPS pra teste]]). Isso fecha a 1.3, a 1.4 e a 2.3.
3. Seguir a ordem: [[Tarefa 1.7 - Cadastros em tabela]] (1.5 e 1.6 prontas, aguardando revisão).
4. Pergunta aberta que resta: mínimo do site (etapa 3).

## Pendente / sem decisão

Tudo em [[06 Sem decisão]].

## Lembrete de LGPD

Nada de dado pessoal real de piloto neste cofre nem no repositório. Aqui só entram decisões e documentação.
