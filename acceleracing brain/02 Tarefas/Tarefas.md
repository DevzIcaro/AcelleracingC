# Tarefas Acceleracing

Cada tarefa também tem a sua nota em "02 Tarefas/Etapas", com o status. Visão geral: [[Andamento]]

Lista linear de desenvolvimento, do passo 1 em diante. Cada tarefa referencia as decisões dos docs: **T** = Painel Acceleracing, **S** = Site Acceleracing.

## Instruções pra IA

- Atue como desenvolvedor sênior da área de cada etapa: C++ embarcado (ESP32, FreeRTOS) no painel, WebAssembly/PWA no app de teste, TypeScript, React e Postgres no site, e infraestrutura (Docker, Cloudflare) na publicação.
- Não invente nada e não deduza nada. O que não estiver nos docs ou na tarefa, pergunte antes.
- Não tome decisão de projeto sozinho. Sugestão é só sugestão até ser aprovada.
- Código legível, fácil de ler, com boas práticas e bom desempenho.
- Confira o próprio trabalho com teste antes de dar a tarefa como pronta.

## Como usar

- Uma tarefa por vez, na ordem. Pra começar, é só dizer: "vamos fazer a tarefa 1.3".
- Toda tarefa termina com teste automático passando e um commit (T31, S51).
- Itens marcados **(sugestão)** ainda não foram aprovados. A ordem das etapas também é uma proposta e pode ser ajustada.
- Em todo teste, colocar logs (Pontos de atenção do painel).

## Perguntas abertas antes de começar

- [ ] **GPS do celular x UBX:** o T3 diz que o CSV grava o GPS em UBX (binário da u-blox). O GPS do celular não dá UBX, só latitude, longitude, hora e velocidade. Como fica o CSV do app de teste (etapa 2)? **Respondido:** T34, T35 e T37 (mesmas colunas, o que o celular não tiver fica vazio).
- [ ] **Mínimo do site:** qual é o mínimo da primeira versão do site? A etapa 3 abaixo propõe só ler e mostrar os CSVs reais.
- [x] **Repositórios:** decidido (T39): um repositório só, em monólito, pro sistema em C++. O do site fica pra depois.

---

## Etapa 0 — Preparação

**0.1 Criar o repositório do painel**
Pronto quando: repositório criado no GitHub, com README curto apontando pro Painel Acceleracing.md.

**0.2 Arquivo de regras pro agente (CLAUDE.md) do painel**
**Status:** primeira versão escrita em 22/12/2026, na raiz do repositório. Falta a revisão do Ícaro.
Curto (até ~200 linhas): comandos de compilar e testar, estilo, o que nunca fazer, e a regra de que o humano decide o quê. Base: rascunho do doc "Boas práticas de desenvolvimento com IA".
Pronto quando: arquivo no repositório e revisado por você.

**0.3 Projeto C++ no PlatformIO com ambiente de PC**
Um ambiente que compila e roda no computador, sem placa, só pra lógica e testes (ambiente "native" do PlatformIO com o framework de teste Unity, aprovado no T41).
Pronto quando: um teste de exemplo roda com um comando só.

**0.4 Esteira de teste (CI) — T31**
A cada commit, os testes rodam sozinhos (GitHub Actions, aprovado no T41).
Pronto quando: um commit com teste quebrado aparece como falha no GitHub.

**0.5 Gravar dados reais de GPS pra teste**
Gravar algumas voltas num kartódromo com o celular, com um app gravador de GPS qualquer **(sugestão)**. Esses arquivos viram a base dos testes da etapa 1.
Pronto quando: pelo menos uma sessão com várias voltas salva no repositório.

---

## Etapa 1 — Núcleo do painel em C++ (sem hardware)

Toda a lógica roda e é testada no PC. Nada aqui depende da placa.

**1.1 Estrutura de dados do ponto de GPS e da sessão**
Ponto: hora, latitude, longitude, velocidade. Sessão: piloto, circuito, clima, tipo de kart, tipo de pneu, pneus por canto.
Pronto quando: estruturas criadas e cobertas por teste.

**1.2 Horário — T28**
Hora guardada em UTC por dentro; conversão pra Brasília por padrão; fuso trocável.
Pronto quando: teste converte UTC pra Brasília e pra outro fuso (ex.: Manaus).

**1.3 Fechar a volta e cadastrar o circuito — T12**
Detectar quando o kart sai do ponto A e volta ao ponto A; aí o traçado fica conhecido e o circuito é cadastrado.
Pronto quando: com o GPS gravado na 0.5, o teste detecta o fechamento da primeira volta.

**1.4 Linha de largada e tempo de volta**
Cruzamento da linha de largada/chegada, tempo de cada volta, última volta e melhor volta.
Pronto quando: o teste confere os tempos das voltas gravadas na 0.5.

**1.5 Numeração de circuito novo — T14**
Pista que não existe vira "Circuito N", em sequência a partir de 1.
Pronto quando: teste com 5 circuitos existentes gera o "Circuito 6".

**1.6 Contorno suavizado do circuito — T13**
Ao fechar a volta, montar e salvar o contorno do minimapa já suavizado. O CSV continua só com os pontos reais.
Pronto quando: teste confirma que o CSV não tem pontos inventados e que o contorno é gerado.

**1.7 Cadastros em tabela — T10, T16, T17**
Tabelas de pilotos (dono + convidados), tipos de kart e pneus (código da equipe). Cantos com ID fixo: superior esquerdo, superior direito, inferior esquerdo, inferior direito.
Pronto quando: criar, listar e escolher cada um funciona em teste.

**1.8 Entrada da sessão — T11, T19**
A ordem: piloto, circuito, clima (ensolarado, nublado, chuva, pista seca, pista molhada; uma opção), tipo de kart, tipo de pneu, e pneus por canto (opcional, pode pular).
Pronto quando: teste monta uma sessão completa e outra pulando os pneus por canto.

**1.9 Gravar o CSV — T8, T15, T18, T29**
Nome `AAAA-MM-DD_HH-MM_Piloto_Circuito_acceleracing.csv`, sem espaço nem acento, na pasta "Acceleracing CSV". O cabeçalho leva a versão do formato ("formato 1"), o clima e os pneus de cada canto, quando preenchidos.
Pronto quando: teste gera o arquivo com nome e cabeçalho certos.

**1.10 Lacre do CSV (HMAC) — T22**
**Atualizado (T43):** o lacre agora é assinatura digital com chave própria de cada aparelho, no lugar do HMAC.
Assinar o CSV com a chave do painel e conferir a assinatura. Aqui usa uma chave de teste.
Pronto quando: teste mostra que o lacre confere no original e quebra se um número mudar.

**1.11 Corrigir a largada e recalcular — T24**
Mudar a largada de um circuito recalcula os tempos das sessões antigas a partir dos pontos reais, sem mexer no CSV lacrado.
Pronto quando: teste troca a largada e os tempos recalculados batem.

**1.12 Circuito inverso — T25**
Criar o circuito inverso ligado ao original, com o nome "<nome> inverso" e largada própria.
Pronto quando: teste cria o inverso e confere o nome e a ligação.

---

## Etapa 2 — App de teste no celular (T30)

O mesmo núcleo da etapa 1, rodando no celular como PWA, com o GPS do telefone.

**2.1 Compilar o núcleo pro navegador**
WebAssembly, com Emscripten **(sugestão)**.
Pronto quando: uma página chama o núcleo e recebe um tempo de volta calculado a partir de pontos de teste.

**2.2 Tela de nova sessão**
Os campos da 1.8 numa página simples.
Pronto quando: dá pra montar a sessão no celular.

**2.3 GPS do celular ligado ao núcleo**
Os pontos do GPS do telefone entram no núcleo; a tela mostra volta atual, última e melhor.
Quando a volta fechar num circuito novo, a tela já mostra o circuito com o ajuste da largada (T44).
Pronto quando: andando com o celular, as voltas fecham.

**2.4 Encerrar e salvar o CSV**
Ao encerrar, grava o CSV lacrado no celular e permite compartilhar o arquivo.
Pronto quando: o CSV sai do celular e o lacre confere no PC.

**2.5 Instalável e offline (PWA)**
Instala na tela inicial e abre sem internet.
Pronto quando: funciona em modo avião.

**2.6 Hospedar com HTTPS**
O GPS do navegador só funciona em página segura (GitHub Pages **(sugestão)**).
Pronto quando: abre pelo link HTTPS e instala.

**2.7 Teste de validação na pista**
Correr com o celular no kart, com logs ligados.
Pronto quando: CSVs reais gravados, e os problemas encontrados viram tarefas novas.

---

## Etapa 3 — Site: ler e mostrar os CSVs reais

Rodando no seu computador. O mínimo da primeira versão ainda está nas perguntas abertas.

**3.1 Repositório do site, regras pro agente e CI — S51**
Pronto quando: o CI roda um teste de exemplo.

**3.2 Base do projeto — S14, S15**
Front em React com Vite e TypeScript; back em TypeScript; Postgres local.
Pronto quando: a página abre e o back conversa com o banco.

**3.3 Segurança desde o início — S36**
Permissão sempre checada no servidor e RLS no Postgres.
Pronto quando: teste prova que um usuário não lê dado de outro.

**3.4 Ler o CSV — S49, S41, S10**
Leitor do "formato 1", conferência do lacre e importação manual do CSV.
Pronto quando: o CSV da 2.7 entra e um CSV alterado é recusado.

**3.5 Cadastro e entrada — S3, S22**
Formulário de cadastro, entrada com e-mail e senha, e recuperação por código no e-mail (15 minutos). SMS fica pra depois. Limite de 10 tentativas, depois 10 minutos de espera (S36).
Pronto quando: cria a conta, entra e recupera o acesso por código.

**3.6 Sessões e circuitos — S26, S41, S32**
Casar o circuito pela posição do GPS, detectar sessão repetida (substituir ou descartar), apagar sessão sem nunca editar.
Pronto quando: duas sessões no mesmo kartódromo caem no mesmo circuito.

**3.7 Dashboard inicial — S8, S13, S16, S44**
Mapa do último circuito, melhor volta, consistência, velocidade máxima e média. Recharts nos cards, uPlot na telemetria. Pensado pro celular primeiro.
Pronto quando: abre bem na tela do celular com dados reais.

**3.8 Análise técnica e exportação — S9, S10**
Uma volta por linha, filtros, clique pra ver os pontos, download do CSV.
Pronto quando: os filtros funcionam com uma sessão real.

**3.9 Kart e pneus — S7, S11, S12**
Tipos de kart, cadastro de pneus, vida útil por pneu e saúde do pneu; abas Pneus e Evolução (S13).
Pronto quando: a vida útil de um pneu cai depois de uma sessão.

**3.10 Pilotos convidados e vários painéis — S20, S46**
Pronto quando: a sessão de um convidado não entra na progressão do dono, mas abate a vida do pneu.

**3.11 PWA do site e uso offline — S45**
Instalável, com fila de envio. Testar o bloqueio de HTTPS para a página local da placa (Sem decisão do site); se travar, usar o caminho de baixar o CSV e importar.
Pronto quando: o dashboard abre sem internet e a fila sobe quando o sinal volta.

---

## Etapa 4 — Publicar o site

**4.1 Escolher o servidor**
Servidor do amigo (Umbrel) ou VPS. Ainda é ponto a pensar.

**4.2 Tudo em Docker**
Site e Postgres em contêineres, banco em volume nomeado (Pontos a pensar).

**4.3 Cloudflare Tunnel — S17**
Pronto quando: o site abre por HTTPS sem abrir porta no roteador.

**4.4 Backup do banco fora da máquina**
Dump do Postgres pra outro lugar (Pontos a pensar).
Pronto quando: um backup é restaurado com sucesso num teste.

**4.5 Monitoramento — S50**
UptimeRobot no plano gratuito.

**4.6 Domínio e e-mail de contato**
Domínio fica pra você resolver; o e-mail de contato é do S31.

**4.7 LGPD antes de abrir pro público**
Avisos de cookies, termos de uso revisados por alguém da área (doc dos termos), soft delete com prazo (S23).

---

## Etapa 5 — Social e escuderia

**5.1 Card de perfil e privacidade — S6, S28**
**5.2 Seguir e buscar pilotos — S29, S40, S5**
**5.3 Notificações (sininho) — S21, S47**
**5.4 Escuderia: convite, vínculo e saída — S4, S25, S37, S38**
**5.5 Card por escuderia e escuderia apagada — S39**
**5.6 Recorde e top 10 do circuito — S34**
**5.7 Desafios — S27**
**5.8 XP e níveis — S48**
**5.9 Apagar conta e pedidos sobre os dados — S23, S31**
**5.10 Menores de idade — S30**
**5.11 Master e registro de acessos — S24, S36**
**5.12 SMS de recuperação — S22**
**5.13 Tour do site — S43**

Cada uma fecha com teste passando e com a pergunta de LGPD feita ao usuário onde a regra pede.

---

## Etapa 6 — Hardware (quando comprar)

**6.1 Bancada e ambiente ESP32 no PlatformIO**
Pronto quando: a placa liga e manda log pela serial.

**6.2 GPS NEO-M8N — T3, T4**
UBX, 10 leituras por segundo, 115.200 baud.
Pronto quando: os pontos chegam no log, com a hora em UTC.

**6.3 Núcleo da etapa 1 rodando na placa**
Pronto quando: a volta fecha na placa com o GPS real.

**6.4 Cartão de memória — T6, T8, T15**
Fila pro cartão, um arquivo por sessão.
Pronto quando: o CSV gravado na placa abre no site com o lacre conferindo.

**6.5 Tarefas e travas — T6**
Tarefas do FreeRTOS, fila pro cartão, mutex pra tela.

**6.6 Supervisor e watchdog — T7**
Pronto quando: os testes dos Pontos de atenção passam (supervisor travado; a placa volta na mesma sessão).

**6.7 Display — T5, T11, T13**
Tela de seleção da sessão, tempos e traçado suavizado.

**6.8 Roda pela CAN — T1, T2**
Nó ESP32-C3 com o sensor MLX90614 numa roda (o MVP), CAN a 500 kbit/s, 10 envios por segundo.
Pronto quando: a temperatura chega na central e entra no CSV.

**6.9 Página Wi-Fi da placa — T10, T16, T17, T24, T26, S1, S18, S19**
Cadastros, configurações (rede salva no NVS), edição de circuito, login do site e download do CSV.

**6.10 Envio pro servidor — T20, T21**
Só com a sessão encerrada, na ordem do T21, via Cloudflare.
Pronto quando: o teste de memória no TLS dos Pontos de atenção passa e o CSV chega inteiro.

**6.11 Chave individual de cada painel — T22**
Pronto quando: o site confere o lacre com a chave daquele painel.

**6.12 Atualização remota (OTA) — T23**
Pronto quando: atualiza pelo Wi-Fi e volta sozinha pra versão anterior numa falha simulada.

**6.13 Teste na pista com a placa**
Comparar com os resultados do app de teste da etapa 2.

---

## Depois (fora da ordem atual)

- Tour do display, junto com o design (T27)
- Formato JSON pra uma API (T9) e NMEA se algum programa exigir (T3)
- Envio ao vivo com 4G (S2)
- Setores do circuito (T24)
- Papéis dentro da escuderia (S33)
- Outras formas de passar os dados pro site (Sem decisão do painel)

---
Voltar: [[00 Estado atual]] · [[00 Regras do projeto]] · [[06 Sem decisão]]
