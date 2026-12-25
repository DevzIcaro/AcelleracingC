---
tags: [regra, telas]
---
# Normas de tela

Pedidas pelo Ícaro em 25/12/2026. Valem pra **toda tela** do Acceleracing: app do celular, display do kart, página da placa e site. Ler antes de criar ou mudar qualquer tela.

O modelo aprovado é o app de teste, na pasta `app/`.

## As normas

### 1. Fluidez

- A tela responde na hora ao toque e nunca parece travada.
- O que muda, muda aos poucos ou com um sinal claro. Nada pula de lugar.
- O sistema faz sozinho o que puder. Exemplo: o circuito se desenha e a largada se posiciona sem ninguém pedir ([[T44 - Largada automática em circuito novo|T44]]).

### 2. Ícones

- Toda ação e toda informação importante tem um ícone.
- O ícone vem junto com a palavra. Sozinho, só quando qualquer pessoa entende (ex.: sol e lua).
- O mesmo ícone significa sempre a mesma coisa, em todas as telas.

| Ícone | Significa |
|---|---|
| Bandeira quadriculada | Largada |
| Troféu | Melhor volta |
| Cronômetro | Tempo |
| Barras | Sinal do GPS |
| Cadeado | Privacidade |
| Sol e lua | Tela clara e tela escura |
| Triângulo | Começar |
| Quadrado | Encerrar |
| Seta pra baixo | Salvar |

O site também mostra os ícones de "lacrada (placa)" e "assinada (celular)" ([[S52 - Selos de confiança da sessão|S52]]).

### 3. Intuitividade

- Dá pra usar sem manual: a tela mostra o próximo passo.
- Um botão principal por tela, grande e na cor de destaque.
- O botão diz o que acontece: "Salvar gravação", e não "OK".
- O que apaga ou encerra pede um cuidado a mais: segurar o botão ou confirmar.

### 4. Fácil entendimento

- Palavras simples e frases curtas. Nada de termo técnico pro piloto.
- O mais importante é o maior da tela. Correndo, é o tempo da volta.
- Um erro explica o que aconteceu e o que fazer.
- Dá pra ler no sol e de relance, com o celular em pé ou deitado.

### 5. Gamificação presente ao longo do uso

- Toda tela responde: **o que o piloto conquistou aqui, ou o que falta pra conquistar?**
- A conquista aparece na hora em que acontece. Exemplo já pronto: na melhor volta, o placar inteiro fica verde-limão e o celular vibra.
- Sempre mostrar a evolução. Exemplo já pronto: a diferença pra melhor volta.
- Só usar o que já foi aprovado:
  - XP e níveis, de Novato a Lenda → [[S48 - Níveis e experiência (XP)|S48]]
  - Desafios entre pilotos → [[S27 - Desafio|S27]]
  - Recorde do circuito e top 10 → [[S34 - Recorde do circuito|S34]]
  - Tour de boas-vindas → [[S43 - Tour gamificado de boas-vindas|S43]]
- Prêmio novo (medalha, sequência de dias etc.) não entra sem o Ícaro aprovar.

## Cores (aprovadas em 25/12/2026)

| Uso | Tela escura (padrão) | Tela clara (sol) |
|---|---|---|
| Fundo | `#0e1013` | `#ffffff` |
| Caixas e botões secundários | `#181c21` | `#eceff1` |
| Texto | `#f2f4f5` | `#0e1013` |
| Texto secundário | `#a9b2ba` | `#4a535b` |
| Pista e divisórias | `#3a424b` | `#b9c1c7` |
| Destaque (botão principal, conquista) | `#c6f432` | `#c6f432` |
| Linhas e letras de destaque | `#c6f432` | `#3f6b00` |
| Alerta | `#ffa34d` | `#9a4a00` |

- O verde-limão é só pra botão principal, posição do piloto e conquista. Se tudo for limão, nada se destaca.
- No código, as cores ficam num lugar só: o começo de `app/estilo.css`.

Letra em uso: Space Grotesk, guardada em `app/fonte/`.

## Conferir antes de dar uma tela como pronta

- [ ] Uma pessoa que nunca viu entende o que fazer?
- [ ] Tem um botão principal só, com ícone e palavra?
- [ ] Os ícones são os mesmos das outras telas?
- [ ] Mostra uma conquista ou uma evolução?
- [ ] Usa só as cores desta nota?
- [ ] Funciona em pé, deitada, na tela clara e na escura?
- [ ] O erro diz o que fazer?
- [ ] Se usa dado pessoal, avisa o piloto (LGPD)?

## Ainda sem decisão

- Se as sessões do celular valem XP. Até lá, o app não mostra XP → [[06 Sem decisão]]

---
Voltar: [[00 Estado atual]] · [[00 Regras do projeto]]
