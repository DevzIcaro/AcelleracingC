# Telemetria Kart - Decisões técnicas

Dec 13, 2026 · @icaro

Registro do grill me técnico, para virar o arquivo .md de desenvolvimento. Só entra aqui o que foi aprovado na conversa; o que ficou sem resposta está separado.

Bibliotecas e ferramentas que somem ao projeto podem ser sugeridas, mas entram marcadas como sugestão até serem aprovadas.

## Decisões aprovadas

| # | Tema | Decisão | Motivo dado na conversa |
| --- | --- | --- | --- |
| T1 | Velocidade da rede CAN | 500 kbit/s | Taxa de dados maior e folga pra crescer. O cabo é o mesmo da lista (par trançado blindado); a velocidade só limita o comprimento, e no kart são poucos metros. |
| T2 | Frequência de envio das rodas | 10 vezes por segundo, fixo, sempre | Preferência por telemetria contínua e menor latência; refinar depois, se preciso. |
| T3 | Formato do GPS | UBX (binário da u-blox) dentro da placa, gravado direto no CSV. NMEA fica só como possibilidade, se algum programa de análise exigir | UBX é mais leve e rápido de processar. O uso do NMEA é circunstancial, sem prioridade. |
| T4 | Velocidade da serial do GPS | 115.200 baud | O padrão de 9.600 não dá conta de 10 leituras por segundo. Os dados dos pneus não passam por essa serial, vêm pela CAN. |
| T5 | Atualização da tela | O máximo que a placa aguentar, sem meta fixa | Latência mínima, trabalhando no limite da placa. O valor real sai do teste na placa. |
| T6 | Dados entre as tarefas | Fila pro cartão; variável compartilhada com trava (mutex) pra tela | O cartão não pode perder nada; a tela só precisa do valor mais recente. |
| T7 | Travamento do programa | Duas camadas. 1) Supervisor no programa: cada tarefa avisa que está viva; se uma parar, reinicia só ela, enquanto tela, GPS e CAN seguem rodando e os dados acumulam na fila. 2) Watchdog da placa com 5 segundos, só como último recurso: o estado da sessão (arquivo aberto, volta atual e melhor volta) fica numa memória que sobrevive ao reinício, e a placa volta na mesma sessão. O reinício total só acontece quando todas as partes vitais caem juntas; se uma cai sozinha, o supervisor reinicia só ela e o resto segue rodando. Partes vitais: GPS com o cálculo da volta, gravação no cartão e temperatura dos pneus. Se o próprio supervisor travar: o task watchdog do ESP32 fica configurado pra só avisar, e um timer simples recria só o supervisor, enquanto o resto continua rodando. O reinício da placa pelo watchdog de hardware fica só pra quando o chip inteiro congelar | Manter a tela e a sessão vivas e continuar captando dados enquanto uma parte reinicia. 5 segundos evita reinício à toa. Melhor perder uns segundos e voltar a funcionar do que ficar sem nada. |
| T8 | Arquivos no cartão | Um arquivo por sessão, com data, hora, nome do piloto e circuito no nome do arquivo. Formato: AAAA-MM-DD\_HH-MM\_Piloto\_Circuito\_acceleracing.csv, sem espaço nem acento (ex.: 2026-12-15\_14-30\_Icaro\_Interlagos\_acceleracing.csv). Acceleracing é o nome do sistema e pode mudar no futuro. Depois, as sessões do dia podem ser juntadas num compilado | Escolha feita na conversa, contra um arquivo por dia. |
| T9 | Formato pra uma API (médio a longo prazo) | JSON | Leva tudo junto: posição, temperaturas, volta e piloto. O NMEA só tem dados de GPS. |
| T10 | Nome do piloto | Tabela de pilotos, cadastrada por uma página no celular via Wi-Fi, igual ao cadastro de pneus. Na tela do kart, o piloto é escolhido antes de começar a sessão, e o nome vai direto pro nome do arquivo (T8). Atualização: o dono da conta logada no site é o piloto principal da tabela, o que mais corre por aquela conta. Ele pode criar pilotos novos (ex.: alguém que vai testar o kart), e a conta guarda o histórico de quem correu no kart dele | Uma página é mais fácil do que um aplicativo inteiro só pra isso. |
| T11 | Entrada da sessão | Antes de toda sessão, estilo seleção de videogame, nesta ordem: 1) escolhe o piloto (o "personagem"); 2) escolhe o circuito num carrossel; 3) informa o clima; 4) escolhe o tipo de kart; 5) escolhe o tipo de pneu; 6) opcional, pode pular: abre a lista dos pneus cadastrados e escolhe qual pneu está em cada canto (T17) | Fluxo pedido na conversa, como a entrada de um jogo de corrida. |
| T12 | Cadastro de circuito | O circuito só é cadastrado quando o piloto corre e fecha a volta: sai do ponto A e chega no ponto A de novo, e aí o traçado fica conhecido. Fica gravado localmente e, quando tiver internet, é repassado e gravado no site | O traçado real sai da própria volta, e o cadastro funciona mesmo sem internet. |
| T13 | Pontos do GPS no arquivo | O CSV grava só os pontos reais do GPS. A suavização fica só no desenho: no traçado em tempo real na tela e no contorno do circuito. Quando o piloto fecha a volta, o contorno do circuito (usado só no minimapa) é montado e salvo já suavizado, pra não sair picado/poligonal. O arquivo da sessão continua só com os pontos reais | Os pontos da suavização iam causar mais problema na prática: seriam pontos inventados misturados aos reais. |
| T14 | Pista nova e nome do circuito | Na escolha de pistas, se a pista não existe, é uma nova pista: uma sessão completamente virgem. Por padrão, os circuitos são numerados do 1 pra frente, sem limite, até quantos a pessoa cadastrar (ex.: se já foram corridos 5 circuitos, o próximo é o Circuito 6). O nome pode ser alterado depois, pelo site ou pela página da placa (T24) | Explicado na conversa com o exemplo dos 5 circuitos já renomeados. |
| T15 | Pasta dos arquivos | Os CSV das sessões ficam numa pasta própria chamada "Acceleracing CSV", no cartão e no celular quando o piloto baixa os arquivos | Organizar: separa as sessões dos outros arquivos e não mistura com os downloads do celular. |
| T16 | Tipos de kart | Tabela de tipos de kart, onde a pessoa cadastra os modelos (ex.: kart casual, 30 cv, six speed, 125 cc, e modelos personalizados). O tipo de kart é escolhido na entrada da sessão, entre a pista e o pneu (T11). O cadastro pode ser feito pelos dois caminhos: pela página da placa (no celular, via Wi-Fi da placa) e pelo site | Existem vários modelos, às vezes personalizados. |
| T17 | ID do pneu e ID do canto | Cada canto do kart tem um ID fixo (superior esquerdo, superior direito, inferior esquerdo, inferior direito), que é onde a telemetria acontece. Cada pneu tem um ID próprio, que não é fixo no chassi: um código escolhido pela equipe (ex.: número pintado no pneu ou o da etiqueta do fabricante), igual na placa e no site (S42 do site). Na seleção antes da sessão, logo depois do tipo de pneu, o piloto abre a lista dos pneus cadastrados e informa qual pneu está em cada canto. Essa etapa é opcional e pode ser pulada, porque nem todo mundo vai ter esse controle; ela é pensada pro piloto que acompanha os pneus de verdade. Quando preenchida, o estado do pneu fica acoplado ao ID dele. O hardware não muda, porque os sensores já são por posição | Com rodízio, o pneu muda de posição; o histórico precisa seguir o pneu, não o canto. |
| T18 | Pneus de cada canto no CSV | Quando a etapa dos pneus em cada canto é preenchida (T17), o CSV grava no cabeçalho qual pneu estava em cada canto | Fator importante: sem isso o site não tem como calcular em qual pneu somar o desgaste. |
| T19 | Opções de clima | Na seleção (T11), o clima tem as opções: ensolarado, nublado, chuva, pista seca e pista molhada. Por enquanto, o piloto escolhe uma opção só. O clima escolhido é gravado no CSV, porque é um dado que precisa ser computado | Separar a média de desgaste por situação no site (S11). |
| T20 | Envio pro servidor via Cloudflare | Quando o painel manda dados pro servidor, a conexão passa pela Cloudflare, igual ao sistema web (S17 do site) | Cloudflare é prioridade em tudo que chega no servidor. |
| T21 | **DESTAQUE: envio seguro (TLS) só com a sessão encerrada** | A conexão segura (TLS) com o servidor só é aberta no box, com a sessão encerrada. Ordem obrigatória: 1) fecha o arquivo da sessão no cartão; 2) para as tarefas da pista (cálculo de volta, leitura do CAN, fila do cartão); 3) liga o Wi-Fi; 4) abre a conexão, manda o CSV e fecha, liberando a memória. Durante o envio rodam só a tela num menu simples, o Wi-Fi e o envio. Na pista, o TLS não existe | O TLS pede uns 40 a 50 KB de RAM no pico, e o ESP32 tem uns 300 KB livres. Com a sessão encerrada, nada disputa memória e o CSV não sai pela metade. |
| T22 | Assinatura do CSV | Ao criar o CSV de cada sessão, a placa grava uma assinatura do arquivo, feita com uma chave secreta guardada só na placa (HMAC), como um lacre: se alguém mudar qualquer número, o lacre quebra, e ninguém consegue refazer sem a chave. Assim o piloto pode passar o CSV por pendrive tranquilo. Cada painel tem a sua chave individual, e o site sabe qual é a de cada um: se uma vazar, só aquele painel fica comprometido e só a chave dele é trocada. O site usa essa assinatura pra saber se um CSV é o mesmo arquivo e recusar os que foram alterados (S41 do site) Atualizado pelo T43: o HMAC foi trocado por assinatura digital com chave própria de cada aparelho. | A sessão não pode ser editada; um CSV alterado fora do site não pode entrar como se fosse o original. |
| T23 | Atualização da placa (OTA) | Prioridade pro Wi-Fi: a versão nova fica no servidor, e quando a placa conecta no box, ela baixa e instala sozinha, pelo túnel da Cloudflare. Se der problema no meio da instalação, a placa volta sozinha pra versão anterior. Plano B: USB. O código em C++ também fica guardado no servidor | Prático quando tiver várias placas; o USB continua como alternativa (como já era a ideia de USB + OTA). |
| T24 | Editar circuito pela página da placa | Pela página da placa dá pra editar o nome do circuito e a largada (posição da linha de largada/chegada). Redefinir setores fica pra depois. Se a largada for corrigida dentro do mesmo circuito (ex.: estava no ponto A da reta e passou pro ponto B, o correto), todas as sessões já gravadas nesse circuito têm os tempos de volta recalculados com a largada nova. Isso não mexe no CSV lacrado: o recálculo usa os pontos reais do GPS, que continuam iguais | Ajustar o circuito no próprio kartódromo, sem depender do site; de primeira, só largada e nome. |
| T25 | Circuito inverso | Num circuito que já foi corrido, dá pra escolher a opção “circuito inverso” (sentido anti-horário em vez de horário, ou vice-versa) e definir onde fica a largada nesse sentido. Ele vira um circuito próprio, ligado ao original, com o nome do original mais “inverso” (ex.: “Circuito de Nürburgring inverso”) | No sentido inverso a largada pode mudar, e os tempos não são comparáveis com o sentido original. |
| T26 | Configurações na página da placa | A página da placa tem uma tela de configurações com: 1) a rede do celular que a placa usa pra mandar as sessões (nome e senha, salvar e testar conexão); 2) o espaço usado no cartão e quantas sessões estão salvas; 3) a versão do programa, que é também a versão do sistema; 4) o nome do painel, que o piloto escolhe e troca quando quiser, como o nome de usuário de um computador (S46 do site). A rede fica salva na memória interna do ESP32 (NVS), não no cartão | Na memória interna, a placa lembra da rede mesmo se o cartão for trocado ou formatado, e a senha não fica num arquivo que qualquer um lê no computador. |
| T27 | Tour no display do painel | O mesmo conceito do tour do site (S43) também vale pro display do painel: um tour que ensina o piloto a navegar pelas telas. Aparece no primeiro uso, e dá pra rever pelo menu de Configurações. Entra junto com o design do display, depois | O piloto precisa saber navegar no painel. |
| T28 | Horário e fuso | A placa guarda a hora em UTC por dentro (vinda do GPS) e mostra e nomeia o arquivo (T8) no horário de Brasília por padrão. O fuso pode ser trocado na tela de configurações da placa (T26), num lugar intuitivo, fácil do piloto ou de outra pessoa encontrar | O GPS dá a hora em UTC (3 h à frente de Brasília); fuso fixo erraria pra quem corre em outro fuso (ex.: Manaus ou fora do país). |
| T29 | Versão do formato do CSV | Cada CSV grava no cabeçalho a versão do formato (ex.: “formato 1”), dentro do arquivo e não no nome, protegida pelo lacre (T22). O site mantém um leitor pra cada versão (S49 do site) | Quando uma atualização mudar colunas, o site continua lendo arquivos antigos e novos. No nome, a informação se perderia se alguém renomeasse o arquivo. |
| T30 | Primeira etapa: app de teste no celular | O desenvolvimento começa pelo C++ do painel. A primeira entrega é algo bem simples, baixado uma vez como PWA no celular, que roda esse mesmo C++ usando o GPS do telefone, pra fazer o teste de validação de qualquer lugar, sem precisar da placa. | Valida a lógica (volta, CSV, lacre) em uso real antes de ter o hardware. Os tempos saem aproximados, porque o GPS do celular atualiza bem menos que o NEO-M8N. |
| T31 | Esteira de teste de código | Sempre ter testes automáticos do código, rodando a cada mudança (CI). Vale pro painel e pro site (S51 do site). | Com IA escrevendo rápido, o teste é o que pega o erro na hora, antes de seguir. |
| T32 | Sistema híbrido, pra qualquer hardware | O sistema pode ser usado por qualquer um: no celular ou num painel feito à mão com microcontrolador. Ele identifica de onde vêm os dados: se o sinal do GPS chega em UBX, tem uma placa que suporta e o sistema usa a placa; se não chega, troca pro que o dispositivo tiver (ex.: o GPS do celular). Pra saber qual é o dispositivo, o sistema pede permissão. Estrutura do código: um núcleo em C++ só com a lógica (volta, sessão, CSV), adaptadores pra cada fonte e saída de dados (GPS UBX ou do celular, pneus, tela, armazenamento) e um alvo pra cada tipo de painel | Validar e melhorar ao mesmo tempo o uso pelo celular e o painel que está sendo montado, com o mesmo sistema. |
| T33 | Aparelho no CSV | O cabeçalho do CSV grava de qual aparelho e de qual fonte de GPS vieram os dados (ex.: placa com UBX ou celular), seguindo o sistema híbrido (T32). A identificação do aparelho entra nos termos de uso (LGPD) | Saber de onde veio cada sessão, já que a precisão muda de um aparelho pro outro. |
| T34 | Colunas iguais pra todo aparelho | O CSV tem as mesmas colunas em qualquer aparelho. A placa decodifica a mensagem UBX e grava os valores em colunas de texto (o UBX é binário e não entra cru no CSV). O que o aparelho não tiver como preencher fica vazio. O nome do aparelho que gerou o CSV fica sempre registrado no cabeçalho, seja placa, celular ou qualquer outro (complementa T26, T33). A lista completa de colunas do formato 1 ainda está em aprovação | Um formato só pro site ler, venha de onde vier (T32), e sempre saber qual aparelho gerou cada sessão. |
| T35 | GPS e pneus na mesma linha do CSV | Uma linha por ponto do GPS. Cada linha leva a temperatura mais recente de cada canto naquele momento (pode estar até 0,1 s atrasada) | Uma tabela só, simples de ler no Excel e no site. A temperatura do pneu não muda rápido o bastante pra 0,1 s fazer diferença. |
| T36 | Linha do lacre no CSV | A última linha do CSV, separada das outras, leva: 1) um ID aleatório da sessão, gerado na hora; 2) o lacre da sessão (T22), calculado com todos os valores do arquivo gerado naquele momento mais esse ID, usando a chave secreta. Mudou qualquer valor ou o ID, o lacre quebra. O site confere essa linha e marca a sessão como lacrada ou não lacrada | Um código só aleatório não protege os dados, porque não tem ligação com os números; o lacre calculado com os valores detecta qualquer mudança. O ID identifica cada sessão e ajuda a achar sessão repetida (S41). |
| T37 | Colunas do CSV, formato 1 | Cabeçalho: versão do formato (T29), data e hora de início (T8, T28), piloto, circuito, clima, tipo de kart, tipo de pneu, pneu em cada canto opcional (T11, T17 a T19), nome do aparelho (T26, T34) e aparelho e fonte do GPS (T33). Linhas de dados, uma por ponto do GPS (T35): hora em UTC, latitude, longitude, velocidade, temperatura de cada um dos 4 cantos e número da volta. Última linha: ID da sessão e lacre (T36). O que o aparelho não preencher fica vazio (T34) | Junta as decisões já tomadas numa lista só pro núcleo começar. Satélites e direção ficam pra pensar no futuro. |
| T38 | Celular por PWA, por enquanto | No celular, o sistema segue como PWA (T30) por enquanto. O app Android fica como opção futura | Escolha feita na conversa. O lacre no celular continua em aberto (Sem decisão). |
| T39 | Repositório do sistema em C++ | Um repositório só, em monólito, pro desenvolvimento do sistema em C++ (pasta Acceleracing C, junto com o cofre do Obsidian) | Escolha feita na conversa. |
| T40 | Colunas a mais no CSV | Entram no formato 1 (T37): no cabeçalho, a versão do programa e o fuso usado; nas linhas de dados, a precisão da posição em metros | A precisão mostra se o ponto é confiável; a versão e o fuso ajudam a entender de onde e como o arquivo foi gerado. |
| T41 | Ferramentas de desenvolvimento | PlatformIO pra compilar e gravar no ESP32, com o ambiente native pra rodar o núcleo no PC; Unity pros testes; GitHub Actions pra esteira de teste (T31); Emscripten pra compilar o núcleo em WebAssembly e rodar no PWA (T30, T38) | Explicadas na conversa e aprovadas. A hospedagem do PWA ficou em aberto: o GitHub Pages grátis só publica repositório público, e o T39 é privado. |
| T42 | Hospedagem do app de teste (PWA) | Cloudflare Pages, no plano grátis, publicando a partir do repositório privado (T39). Dá o HTTPS que o navegador exige pra liberar o GPS | O projeto já usa a Cloudflare em tudo (T20, S17), e o GitHub Pages grátis só publica repositório público. |
| T43 | Lacre por assinatura digital, chave própria de cada aparelho | O lacre do T22 deixa de ser HMAC e passa a ser uma assinatura digital, em todos os aparelhos (celular e placa). No primeiro uso, com internet, o aparelho gera um par de chaves: a privada fica só no aparelho (no celular, guardada pela WebCrypto do navegador como não exportável) e a pública vai pro site, ligada à conta, contando como mais um painel (S46). No fim de cada sessão o aparelho assina o CSV, e a assinatura vai na última linha junto com o ID da sessão (T36, formato igual). O site confere com a chave pública daquele aparelho e também confere se a sessão é fisicamente possível (velocidade, saltos de posição, tempo de volta). Se a chave do celular se perder, o aparelho é cadastrado de novo e as sessões antigas continuam válidas | No PWA, um HMAC deixaria a mesma chave no código pra todo mundo; com chave por aparelho, um vazamento atinge só aquele aparelho, o site não guarda segredo e a assinatura funciona offline. Um jeito só de conferir pra celular e placa. |
| T44 | Largada automática em circuito novo | Num circuito novo, o sistema coloca a linha de largada sozinho, uns 10 metros depois do ponto onde a volta fechou (T12). Quando a volta fecha, o circuito já aparece com o ajuste da largada, durante a própria sessão, pra tudo terminar recalculado. Ele pode corrigir depois, e os tempos são recalculados (T24) | A sessão já marca tempo desde a primeira volta, e o aviso lembra o piloto de acertar a largada. |

**Ideia aprovada:** suavizar o traçado na tela por interpolação entre os pontos do GPS, já que o NEO-M8N chega a uns 10 leituras por segundo.

**Aprovado também:** a suavização entra na tela. A latitude e a longitude ficam sempre rodando, então dá pra desenhar o traçado em qualquer lugar onde o kart estiver.

## Sem decisão

- [ ] **Pensamento pra frente (não é pra agora):** outras formas de passar os dados pro site, inclusive analógicas, que talvez dê pra fazer mais pra frente.
- [ ] **Painel profissional (T32):** o código não roda em painéis profissionais, que são fechados. A ligação possível seria o site importar os arquivos que eles exportam; precisa pesquisar o formato de cada marca.
- [ ] **Proteção da memória da placa (T22):** ligar a criptografia da memória e o secure boot do ESP32, pra chave não ser lida de quem tiver a placa na mão. Sugestão.
- [ ] **Pensar no futuro (T37):** colunas de satélites e direção no CSV.
- [ ] **XP e selo das sessões do celular (T43, S48):** a chave no celular protege menos que a da placa. Decidir se o site mostra selos diferentes (“lacrada (placa)” e “assinada (celular)”) e se as sessões do celular valem XP.

## Pontos de atenção nos testes

**Padrão em todo teste:** colocar logs, pra entender como cada parte está funcionando e como reage na prática.

- [ ] **Supervisor travado:** testar se o timer recria só o supervisor e se o resto do sistema continua rodando sem reiniciar a placa.
- [ ] **Memória no envio com TLS (T21):** medir com logs o uso de RAM durante o envio e confirmar que o CSV chega inteiro.


## Notas separadas (pro grafo)

- [[T1 - Velocidade da rede CAN]]
- [[T2 - Frequência de envio das rodas]]
- [[T3 - Formato do GPS]]
- [[T4 - Velocidade da serial do GPS]]
- [[T5 - Atualização da tela]]
- [[T6 - Dados entre as tarefas]]
- [[T7 - Travamento do programa]]
- [[T8 - Arquivos no cartão]]
- [[T9 - Formato pra uma API (médio a longo prazo)]]
- [[T10 - Nome do piloto]]
- [[T11 - Entrada da sessão]]
- [[T12 - Cadastro de circuito]]
- [[T13 - Pontos do GPS no arquivo]]
- [[T14 - Pista nova e nome do circuito]]
- [[T15 - Pasta dos arquivos]]
- [[T16 - Tipos de kart]]
- [[T17 - ID do pneu e ID do canto]]
- [[T18 - Pneus de cada canto no CSV]]
- [[T19 - Opções de clima]]
- [[T20 - Envio pro servidor via Cloudflare]]
- [[T21 - DESTAQUE envio seguro (TLS) só com a sessão encerrada]]
- [[T22 - Assinatura do CSV]]
- [[T23 - Atualização da placa (OTA)]]
- [[T24 - Editar circuito pela página da placa]]
- [[T25 - Circuito inverso]]
- [[T26 - Configurações na página da placa]]
- [[T27 - Tour no display do painel]]
- [[T28 - Horário e fuso]]
- [[T29 - Versão do formato do CSV]]
- [[T30 - Primeira etapa app de teste no celular]]
- [[T31 - Esteira de teste de código]]
- [[T32 - Sistema híbrido, pra qualquer hardware]]
- [[T33 - Aparelho no CSV]]
- [[T34 - Colunas iguais pra todo aparelho]]
- [[T35 - GPS e pneus na mesma linha do CSV]]
- [[T36 - Linha do lacre no CSV]]
- [[T37 - Colunas do CSV, formato 1]]
- [[T38 - Celular por PWA, por enquanto]]
- [[T39 - Repositório do sistema em C++]]
- [[T40 - Colunas a mais no CSV]]
- [[T41 - Ferramentas de desenvolvimento]]
- [[T42 - Hospedagem do app de teste (PWA)]]
- [[T43 - Lacre por assinatura digital, chave própria de cada aparelho]]
- [[T44 - Largada automática em circuito novo]]

---
Voltar: [[00 Estado atual]] · [[00 Regras do projeto]] · [[06 Sem decisão]]
