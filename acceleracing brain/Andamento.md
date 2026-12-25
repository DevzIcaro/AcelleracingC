---
tags: [painel-de-controle]
---
# Andamento

Visão do que está feito, em andamento e por fazer. Atualizada a cada tarefa.

## Feito

- [[Tarefa 0.1 - Criar o repositório do painel]] (24/12/2026)
- Direção: validar primeiro só com o celular; hardware depois
- Decisões do painel (T1–T44) e do site (S1–S52) → [[Painel - Decisões técnicas]] · [[Site - Decisões técnicas]]
- Cofre do Obsidian criado e organizado (22/12/2026)
- Hospedagem do app de teste definida: Cloudflare Pages ([[T42 - Hospedagem do app de teste (PWA)|T42]])
- Estudos de hardware (hipotéticos) → [[Kit celular como display]] · [[Nó sem fio do pneu]]

## Feito, aguardando revisão

- [[Tarefa 0.3 - Projeto C++ no PlatformIO com ambiente de PC]] (a esteira da 0.4 confirma no push)
- [[Tarefa 1.1 - Estrutura de dados do ponto de GPS e da sessão]]
- [[Tarefa 1.2 - Horário]]
- [[Tarefa 1.5 - Numeração de circuito novo]]
- [[Tarefa 1.6 - Contorno suavizado do circuito]]
- [[Tarefa 2.1 - Compilar o núcleo pro navegador]]
- [[Tarefa 0.2 - Arquivo de regras pro agente (CLAUDE.md) do painel]]

## Em andamento

- [[Tarefa 0.4 - Esteira de teste (CI)]]: arquivo no lugar e com commit; falta ver passar na aba Actions
- [[Tarefa 1.3 - Fechar a volta e cadastrar o circuito]]: funciona simulado; falta a gravação real
- [[Tarefa 1.4 - Linha de largada e tempo de volta]]: funciona simulado; falta a gravação real
- [[Tarefa 2.3 - GPS do celular ligado ao núcleo]]: telas com ícones, mapa e ajuste da largada prontas; falta testar andando
- [[Tarefa 1.11 - Corrigir a largada e recalcular]]: já funciona na sessão aberta; falta nas sessões salvas
- Depende do Ícaro: ligar o Cloudflare Pages ([[Tarefa 2.6 - Hospedar com HTTPS]])
- Próxima: [[Tarefa 0.5 - Gravar dados reais de GPS pra teste]], que depende do Ícaro ir pra pista

## A fazer


**Etapa 0 — Preparação**

- [[Tarefa 0.5 - Gravar dados reais de GPS pra teste]]

**Etapa 1 — Núcleo do painel em C++ (sem hardware)**

- [[Tarefa 1.7 - Cadastros em tabela]]
- [[Tarefa 1.8 - Entrada da sessão]]
- [[Tarefa 1.9 - Gravar o CSV]]
- [[Tarefa 1.10 - Lacre do CSV (HMAC)]]
- [[Tarefa 1.12 - Circuito inverso]]

**Etapa 2 — App de teste no celular (T30)**

- [[Tarefa 2.2 - Tela de nova sessão]]
- [[Tarefa 2.4 - Encerrar e salvar o CSV]]
- [[Tarefa 2.5 - Instalável e offline (PWA)]]
- [[Tarefa 2.6 - Hospedar com HTTPS]]
- [[Tarefa 2.7 - Teste de validação na pista]]

**Etapa 3 — Site: ler e mostrar os CSVs reais**

- [[Tarefa 3.1 - Repositório do site, regras pro agente e CI]]
- [[Tarefa 3.2 - Base do projeto]]
- [[Tarefa 3.3 - Segurança desde o início]]
- [[Tarefa 3.4 - Ler o CSV]]
- [[Tarefa 3.5 - Cadastro e entrada]]
- [[Tarefa 3.6 - Sessões e circuitos]]
- [[Tarefa 3.7 - Dashboard inicial]]
- [[Tarefa 3.8 - Análise técnica e exportação]]
- [[Tarefa 3.9 - Kart e pneus]]
- [[Tarefa 3.10 - Pilotos convidados e vários painéis]]
- [[Tarefa 3.11 - PWA do site e uso offline]]

**Etapa 4 — Publicar o site**

- [[Tarefa 4.1 - Escolher o servidor]]
- [[Tarefa 4.2 - Tudo em Docker]]
- [[Tarefa 4.3 - Cloudflare Tunnel]]
- [[Tarefa 4.4 - Backup do banco fora da máquina]]
- [[Tarefa 4.5 - Monitoramento]]
- [[Tarefa 4.6 - Domínio e e-mail de contato]]
- [[Tarefa 4.7 - LGPD antes de abrir pro público]]

**Etapa 5 — Social e escuderia**

- [[Tarefa 5.1 - Card de perfil e privacidade]]
- [[Tarefa 5.2 - Seguir e buscar pilotos]]
- [[Tarefa 5.3 - Notificações (sininho)]]
- [[Tarefa 5.4 - Escuderia convite, vínculo e saída]]
- [[Tarefa 5.5 - Card por escuderia e escuderia apagada]]
- [[Tarefa 5.6 - Recorde e top 10 do circuito]]
- [[Tarefa 5.7 - Desafios]]
- [[Tarefa 5.8 - XP e níveis]]
- [[Tarefa 5.9 - Apagar conta e pedidos sobre os dados]]
- [[Tarefa 5.10 - Menores de idade]]
- [[Tarefa 5.11 - Master e registro de acessos]]
- [[Tarefa 5.12 - SMS de recuperação]]
- [[Tarefa 5.13 - Tour do site]]

**Etapa 6 — Hardware (quando comprar)**

- [[Tarefa 6.1 - Bancada e ambiente ESP32 no PlatformIO]]
- [[Tarefa 6.2 - GPS NEO-M8N]]
- [[Tarefa 6.3 - Núcleo da etapa 1 rodando na placa]]
- [[Tarefa 6.4 - Cartão de memória]]
- [[Tarefa 6.5 - Tarefas e travas]]
- [[Tarefa 6.6 - Supervisor e watchdog]]
- [[Tarefa 6.7 - Display]]
- [[Tarefa 6.8 - Roda pela CAN]]
- [[Tarefa 6.9 - Página Wi-Fi da placa]]
- [[Tarefa 6.10 - Envio pro servidor]]
- [[Tarefa 6.11 - Chave individual de cada painel]]
- [[Tarefa 6.12 - Atualização remota (OTA)]]
- [[Tarefa 6.13 - Teste na pista com a placa]]

---
Voltar: [[00 Estado atual]] · [[Tarefas]]
