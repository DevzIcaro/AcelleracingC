# Site Acceleracing - Decisões técnicas

Dec 14, 2026 · @icaro

Registro do grill me do site, que integra com o Painel Acceleracing e recebe os dados dele. Só entra aqui o que foi aprovado na conversa; o que ficou sem resposta está separado.

## Decisões aprovadas

| # | Tema | Decisão | Motivo dado na conversa |
| --- | --- | --- | --- |
| S1 | Como os dados chegam do painel no site | Duas opções. Automática (a mais prática no uso normal): a placa, conectada na internet roteada do celular, manda sozinha pro site. Manual: no box, o piloto conecta o celular no Wi-Fi da placa, baixa o CSV da sessão pela página e depois envia o arquivo no site | O roteado é o mais prático, mas a opção manual também tem que existir. |
| S2 | Envio ao vivo | Por enquanto não tem envio ao vivo durante a corrida: o envio automático acontece depois da sessão. O ao vivo fica pra mais pra frente, quando entrar o conector 4G no painel | Hoje não é viável: não tem sistema de rede, e o piloto não corre com internet. |
| S3 | Formulário de cadastro | Nome, sobrenome, idade, sexo, e-mail, senha, celular, cidade e tipo de conta (piloto ou escuderia). Quando a pessoa clica no campo de celular, aparece uma label explicando que ele é um segundo fator, usado pra recuperar o acesso à conta. Nos formulários de piloto e de escuderia tem a opção de colocar foto de perfil, como em qualquer rede social | Campos definidos na conversa. |
| S4 | Piloto e escuderia | Piloto e escuderia são lançados juntos no site; cada piloto vê os próprios dados. Modelo: o piloto não escolhe escuderia, a escuderia escolhe o piloto: ela manda o convite e o piloto aceita se quiser; a escuderia vê os dados só dos pilotos vinculados; cada piloto continua dono dos próprios dados. A escuderia vai sendo melhorada com o tempo | A primeira ideia era só piloto; depois ficou decidido lançar a escuderia junto. |
| S5 | Busca de pilotos pela escuderia | A escuderia busca entre todos os pilotos cadastrados, com filtros de circuito, idade e região (cidade). De qualquer piloto ela vê o card de perfil (S6). A telemetria completa de cada sessão (temperatura dos pneus volta a volta, traçado do GPS) aparece só pros pilotos vinculados a ela | Separar vitrine de dado bruto: o piloto mostra o desempenho sem abrir os detalhes do acerto pra qualquer equipe. |
| S6 | Card de perfil do piloto | O básico do básico de um currículo: nome, sobrenome, idade, modelo de kart, quantos circuitos já correu, evolução ao longo das sessões e, em cada circuito, o tempo da melhor volta e a média de consistência (o quanto os tempos de volta variam entre si), sempre mostrando de qual circuito veio a melhor volta e a consistência. Serve também pro próprio piloto acompanhar como está indo | Ter algo de escuderia bem no basicão, de primeiro. |
| S7 | Cadastro dos tipos de kart | Pelos dois caminhos: pela página da placa (no celular, via Wi-Fi da placa) e pelo site. O modelo de kart do card de perfil (S6) vem dessa tabela (T16 do painel) | Digitar direto no painel touch de 3,5" não é prático; o cadastro fica no celular e no site. |
| S8 | Dashboard ao abrir | O site funciona como os dashboards de box: quem estiver ali pega os dados e analisa. Ao abrir, aparece o mapa do último circuito corrido, com o dashboard dos pontos: melhores voltas e a telemetria da sessão. Dashboards de velocidade (com média de velocidade) e de temperatura dos pneus | Visão rápida da última sessão logo de cara. |
| S9 | Análise técnica | Além do dashboard, um modo de análise técnica com os dados em tabela, pra um refinamento maior. Cada linha é o registro total de uma volta (ex.: 40 voltas = 40 linhas): tempo, velocidade máxima e média, temperatura média de cada pneu. Tem filtros (ex.: voltas acima de tal tempo, só de tal pneu). Clicando numa volta, abrem os pontos daquela volta. O dado bruto completo fica no download do CSV | Pra quem quer ir fundo na análise. Uma volta por linha fica intuitivo; uma hora de pista daria cerca de 36 mil linhas brutas. |
| S10 | Importação e exportação | Cada sessão pode ser importada e exportada em CSV pelo site | Às vezes o piloto pega o arquivo direto do sistema, passa pra um pendrive ou outro lugar, e quer subir pro servidor. |
| S11 | Saúde do pneu | Indicador estimado de desgaste, não um número exato: junta o tempo que o pneu passou na faixa quente com a queda do tempo de volta ao longo da sessão. Aparece no dashboard, com a média de quanto o piloto gasta por circuito e por situação. Situação = tipo de kart e clima, este informado pelo piloto na seleção antes da sessão (T11 do painel) (ex.: "no kart de 125, com sol, o pneu gasta tanto por volta"). Isso vem além da vida útil de cada pneu (S12), de forma mais detalhada | Os sensores não medem a borracha em milímetros, mas tempo e temperatura permitem estimar a degradação. |
| S12 | Vida útil de cada pneu | O piloto cadastra o jogo de pneus que comprou (ex.: slick duro). Cada pneu tem ID próprio (T17 do painel) e vida útil que começa em 100% e vai sendo abatida pelo desgaste calculado em cada pista onde rodou e pelas voltas corridas (ex.: rodou nos circuitos A e B e por último no C; o desgaste de cada um é abatido do total). O histórico soma por pneu, não por posição | Ter uma noção média do desgaste de cada pneu e saber como fazer o rodízio. |
| S13 | Indicadores do dashboard | Desgaste médio de pneu; consistência do piloto no circuito; melhor volta de cada circuito com a evolução ao longo das sessões; velocidade máxima e média; tempo dos pneus em cada faixa de temperatura; saúde de cada pneu do jogo (pra ajudar no rodízio). Nem tudo precisa caber na tela inicial: o que não couber vai pra outras abas. Divisão: tela inicial com o mapa do último circuito, melhor volta, consistência, desgaste médio de pneu e velocidade máxima e média; aba Pneus com a saúde de cada pneu e o tempo em cada faixa de temperatura; aba Evolução com a melhor volta de cada circuito ao longo das sessões. O design fica pra fase de desenvolvimento; por enquanto só o conceito estrutural | Vários cards numa tela só ficaria pesado visualmente. |
| S14 | Linguagem e banco | TypeScript (back em TypeScript) e banco de dados Postgres, instalado no próprio servidor, sem serviço externo tipo Railway. Next.js fica de fora. O front precisa ser leve, com desempenho e renderização rápidos | Next.js é um pouco demais; não vale o peso. |
| S15 | Framework do front | React com Vite (sem Next.js), pra deixar o front leve. O Svelte foi comparado e descartado | Mais bibliotecas prontas, facilidade e experiência prévia com React. |
| S16 | Bibliotecas de gráfico | Recharts nos cards principais de cada aba (poucos pontos, bonito de fábrica, feito pro React). uPlot na telemetria da volta completa e na telemetria de temperatura dos pneus (muitas leituras) | O Recharts desenha em SVG e engasga com muitos milhares de pontos; o uPlot desenha em canvas e aguenta grande volume com zoom rápido. |
| S17 | Cloudflare como prioridade | Todo acesso ao servidor passa pela Cloudflare (túnel), tanto o sistema web quanto o sistema em C++ do painel quando manda dados pro servidor. Vale mesmo com o servidor do amigo tendo IP fixo | Sem abrir porta no roteador, o IP de casa fica escondido; vem HTTPS, proteção contra ataque e cache de graça; se o IP mudar, nada quebra. |
| S18 | Identificação no envio automático | Por login: o piloto faz login pela página da placa, via Wi-Fi, o que cria uma sessão web, e os dados são transferidos pra conta desse piloto. A placa não fica presa a um piloto nem a um kart | O hardware pode ser reutilizado de kart pra kart, e o mesmo kart pode ter pilotos diferentes; o login deixa claro pra qual conta vão os dados. |
| S19 | Duração do login na placa | O login é do sistema web e só serve pra enviar os dados; não interfere na corrida. O envio só acontece quando o piloto está descansando, parado no pit. O login expira sozinho depois de 2 a 3 horas (valor exato a definir). Quando o piloto for enviar e o login tiver expirado, aparece um aviso de que a sessão acabou, perguntando se quer continuar; se quiser, cria uma nova sessão, que roda por mais esse tempo. Na pista, a telemetria segue rodando normalmente no hardware e no display, e os dados ficam guardados pra enviar depois | Evita que os dados de outro piloto caiam na conta errada quando a placa passa de mão em mão. |
| S20 | Conta e tabela de pilotos da placa | O dono da conta logada é o piloto principal na tabela de pilotos da placa (T10 do painel). Ele pode criar pilotos novos por baixo da conta dele (ex.: alguém que vai testar o kart), e a conta guarda o histórico de quem correu no kart dele. As sessões dos outros pilotos não entram na telemetria nem na progressão do dono (card de perfil, consistência, desgaste). Exceção: a vida útil dos pneus (S12) continua caindo, porque o pneu gastou de verdade, independente de quem correu. Pra compartilhar com o outro piloto, é só exportar o CSV (S10) | Quem mais corre é o dono, mas às vezes outra pessoa usa o kart, e vale ter esse histórico. |
| S21 | Convite da escuderia | O convite chega como notificação dentro do site: um sininho com uma bolinha indicando que chegou notificação. Ao abrir, aparece um card com os detalhes do convite e a mensagem que a escuderia escreveu | Escolha feita na conversa. |
| S22 | Entrada e recuperação do acesso | A entrada normal é com e-mail e senha. Se der algum problema, o piloto usa o código por e-mail: o site manda um código que vale 15 minutos, ele coloca o código e já entra, sem precisar criar senha nova. Se perdeu o acesso ao e-mail, o código vai por SMS pro celular do cadastro. O site precisa de um jeito de enviar e-mail e SMS. Atenção: SMS costuma ter custo por mensagem | Verificação por e-mail traz mais segurança. |
| S23 | Apagar conta | Soft delete: a conta é marcada como apagada em vez de ser removida do banco na hora. Pros usuários (pilotos e escuderias), ela some. O admin (usuário master) continua conseguindo ver por 30 dias. Depois disso, os dados são anonimizados: os números das sessões continuam nas estatísticas, sem nada que identifique o piloto | Escolha feita na conversa. |
| S24 | Admin (usuário master) | O acesso master é o do desenvolvedor (Ícaro). Ele pode fazer tudo no site, inclusive ver as contas apagadas por 30 dias (S23). Entra do mesmo jeito que os outros usuários; a exigência dos dois códigos (e-mail e SMS) foi descartada | Escolha feita na conversa. |
| S25 | Saída da escuderia | O piloto pode sair da escuderia quando quiser. Depois que ele sai, a escuderia continua vendo os dados e o desenvolvimento dele por uma semana; depois disso, perde o acesso. A regra vale pros dois lados (o piloto sai ou a escuderia remove), e os dois são avisados. O vínculo desfeito fica em soft delete, caso dê algum problema, mas a escuderia não tem mais os dados | Escolha feita na conversa. |
| S26 | Circuitos no site | Quando a placa manda um circuito, o site confere pela posição do GPS se a pista já existe; se bate, a sessão entra no circuito existente; se não, nasce um circuito novo com o nome provisório (T14 do painel). Kartódromo com mais de um traçado (ex.: curto e longo) vira circuitos separados. Cada piloto também vê, individualmente, os circuitos que ele tem. O nome e a largada do circuito podem ser editados pelo site e pela página da placa (T24 do painel). O sentido inverso de um circuito vira um circuito próprio, ligado ao original, com o nome do original mais “inverso” (T25 do painel) | Quem corre na mesma pista fica no mesmo circuito, o que permite comparar tempos e faz o filtro de circuito da escuderia (S5) funcionar. |
| S27 | Desafio | Qualquer usuário pode criar um grupo que junta pilotos num circuito (ex.: um Grand Prix entre amigos), com as posições e quem fez o melhor tempo. Não precisa ser o acesso master. O nome é "Desafio", porque serve tanto pra uma competição quanto pra uma brincadeira entre amigos. Quem cria o Desafio é o administrador dele e pode incluir qualquer piloto direto. Quem não foi incluído pelo criador só entra por convite. Quem é incluído recebe o lembrete de LGPD e é perguntado se permite; se recusar, sai do Desafio | Ver e comparar tempos e como cada um ficou. |
| S28 | Opção de privacidade | O piloto tem um botão (tipo radio button ou chave) pra habilitar a privacidade. Com ela ligada, o piloto sai da busca das escuderias e os tempos dele somem; só quem segue o piloto tem acesso a esses dados. Quem já tem vínculo com ele (escuderia vinculada, Desafios em que ele está, seguidores) continua vendo como antes; os dados só somem pra quem não tem ligação com ele | Dar ao piloto controle sobre a exposição dos dados (LGPD). |
| S29 | Seguir piloto | O seguidor vê só o card de perfil. Perfil aberto: qualquer um segue e já vê, sem aprovação. Perfil privado (S28): o piloto aprova cada seguidor. Se a ligação for desfeita (ex.: deixou de seguir), a pessoa perde o acesso; só volta a ver se a ligação for refeita (ex.: o piloto segue de volta e libera de novo) | O seguidor não precisa ver coisa demais. |
| S30 | Menores de idade | O menor pode ter conta se o responsável autorizar. O site só coleta o que usa. Da criança: nome e data de nascimento. Do responsável: nome completo, e-mail, celular e parentesco; CPF opcional. O consentimento do responsável é confirmado por um código enviado pro e-mail ou celular dele. Documentos pra competições de verdade são cobrados pela organização ou federação, não pelo site | Kart tem muito piloto menor, e a LGPD tem regras próprias pra dados de menores. Coletar só o necessário; o código prova a autorização melhor que documento digitado. Trocou a versão anterior (CPF e RG de responsável e criança). |
| S31 | Pedidos sobre os dados | Pelos dois caminhos: um formulário no site, que envia o pedido por e-mail, e o próprio e-mail de contato. O e-mail ainda vai ser criado | Escolha feita na conversa. |
| S32 | Apagar uma sessão | O piloto pode apagar uma sessão específica (ex.: dia em que o sensor deu problema). A sessão apagada sai das médias de desgaste e dos tempos (consistência e melhor volta), já que as voltas seriam inválidas. Mas, se a telemetria dos pneus estava chegando, ela continua sendo usada pra descontar a vida útil dos pneus (S12), mesmo que a volta tenha sido ruim, porque o pneu gastou de verdade. O registro de uma sessão não pode ser editado: dá pra apagar, mas não alterar | Dados ruins não devem estragar as médias. |
| S33 | Membros da escuderia | Por enquanto, a conta de escuderia é de uma pessoa só (sem vários membros com login próprio). Futuro, não agora: a escuderia pode escalar pra criar papéis como mecânico, gerenciador, administrador e piloto, e cadastrar carros, entre outras coisas | Escolha feita na conversa; a escuderia vai sendo melhorada com o tempo (S4). |
| S34 | Recorde do circuito | O recorde (melhor volta) de cada circuito aparece pra todo mundo, mesmo que o piloto tenha perfil privado. Nesse caso, aparece como "Piloto desconhecido". Sempre aparece o recorde, a melhor de todas as voltas. Um card com dropdown ("mostrar mais") expande a lista até 10 registros, contando o recorde como o primeiro; pilotos privados também aparecem como "Piloto desconhecido" | Mostrar o recorde da pista sem expor quem escolheu a privacidade. |
| S35 | Cobrança | Por enquanto, sem parte paga: o site é de um projeto ainda em andamento | Escolha feita na conversa. |
| S36 | Segurança das regras | 1) Toda permissão é checada no servidor, nunca só na tela. 2) Row Level Security do Postgres: o banco só devolve as linhas que aquele usuário pode ver. 3) Registro de quem acessou o quê, principalmente o master e as escuderias. 4) Limite de tentativas de login e de código (e-mail ou SMS): 10 tentativas, depois 10 minutos de espera | Esconder botão não protege nada; com RLS, mesmo um bug no código não vaza dado; o registro ajuda na LGPD; o limite impede ficar chutando senha ou código. |
| S37 | Piloto vendo cards de outros | O piloto pode ver os cards dos outros pilotos da mesma escuderia. Dentro de uma escuderia, nenhum piloto fica desconhecido pros colegas | Não tem como um piloto ficar desconhecido estando numa escuderia. |
| S38 | Escuderia não corre | A conta de escuderia não corre: não manda sessões pela placa, não tem dashboards próprios de sessão, não importa nem exporta CSV, não cadastra karts e pneus nem cria pilotos convidados. Ela busca, convida e acompanha pilotos. Quem corre são os pilotos. A ideia da escuderia é ser um baú que guarda todas as pessoas que fazem parte dela (pilotos, motorista, enfermeira, fisioterapeuta, mecânico, fornecedor de peça), num aspecto mais administrativo; esses papéis ficam pro futuro (S33) | Escolha feita na conversa. |
| S39 | Card por escuderia e escuderia apagada | O piloto tem um card pessoal, com tudo, e um card por escuderia, com o que ele fez (consistência, tempos) enquanto correu por ela. Esses cards ficam fixos na conta do piloto, porque os tempos são dele. Se a escuderia apagar a conta, o soft delete de 30 dias (S23) atinge só os dados da escuderia; depois do prazo, todas as coisas da escuderia são deletadas. O card do período continua no perfil do piloto pra sempre, mostrando o nome da escuderia antiga com uma marquinha (tipo um toast) avisando que ela foi encerrada | Preservar o histórico do piloto sem depender da conta da escuderia. |
| S40 | Piloto buscando pilotos | O piloto pode buscar todos os pilotos e ver os cards deles (o card pessoal e os cards por escuderia, S39). Só não vê quem tem perfil privado e não é seguido por ele; nesse caso, seguir é só uma solicitação, que o outro piloto aprova ou não | Escolha feita na conversa. |
| S41 | Sessão repetida | Se a mesma sessão chegar duas vezes (ex.: envio automático e depois CSV manual), o site compara e identifica que é igual, e pergunta pro piloto se ele quer substituir ou descartar. Pra saber que é o mesmo arquivo, a placa grava uma assinatura de cada sessão quando cria o CSV (T22 do painel), e o site confere. Se o CSV foi alterado, a assinatura não bate e o site recusa, o que mantém a regra de não editar (S32) | Evitar sessão duplicada. |
| S42 | Sincronização entre a placa e o site | Depende do tipo de cadastro. Pneus (alto impacto, por causa do desgaste): cada pneu tem um código escolhido pela equipe (ex.: número pintado nele ou o da etiqueta do fabricante), igual na placa e no site. Mesmo código nos dois lados = mesmo pneu, e vale o que rodou na pista e teve telemetria, descartando o outro. Código diferente = dois pneus, e os dois ficam. Pilotos, circuitos e outros cadastros de pouco impacto: se o sistema achar um igual, pergunta se a pessoa deseja retirar o repetido. É só uma opção, nunca sai automaticamente, porque um circuito pode parecer igual e ser um pouco diferente. Quando a sincronização encontrar dados repetidos, aparece um aviso de que houve redundância de dados. No site, esse aviso fica nas notificações (S21), como uma pendência a esclarecer | O pneu que foi pra pista tem dado de verdade; nos outros casos, quem decide é a pessoa. |
| S43 | Tour gamificado de boas-vindas | Quando a pessoa entra no site (ex.: depois do login, querendo saber como funciona), um tour gamificado mostra as abas e partes do site e explica as regras de negócio pro usuário final, de forma objetiva, assertiva e breve. A pessoa pode ver de novo quando quiser, pelo menu Ajuda, na opção "Tour pelo sistema". Tem um tour pra cada tipo de conta (piloto e escuderia), mas a grande maioria reaproveita os mesmos conceitos; só muda o que é específico de cada um | Ensinar como o sistema funciona sem ficar cansativo. |
| S44 | Celular primeiro | O site vai ser usado mais no celular. O computador é melhor pra análise e continua funcionando, mas o uso nele é circunstancial. Os dashboards, a análise técnica e os gráficos precisam funcionar bem na tela do celular | No kartódromo é difícil levar notebook. |
| S45 | Site instalável (PWA) e uso offline | O site é um PWA: o mesmo site em React, que o piloto instala na tela do celular como app, sem loja. Android: o Chrome oferece "instalar app". iPhone: Safari > compartilhar > "adicionar à tela de início". O site mostra um botão ou passo a passo ensinando, inclusive no tour (S43). Offline no kartódromo: o celular conecta no Wi-Fi da placa, pega o CSV, guarda no celular e já mostra os dashboards sem internet; quando volta o sinal, manda pro servidor sozinho. App nativo só se um dia precisar de algo que o navegador não faz | Um código só, sem passar por loja, funcionando sem internet no kartódromo. |
| S46 | Mais de um painel por conta | Um piloto pode ter mais de um painel na conta (ex.: dois karts, cada um com a sua placa e a sua chave própria, T22 do painel). O piloto dá um nome pra cada painel, na tela de configurações da placa (T26 do painel), e pode trocar quando quiser, e o site mostra de qual painel veio cada sessão. Motivo: dá pra ter dois karts do mesmo modelo, cada um pra uma categoria (e, no futuro, uma escuderia com vários karts do mesmo modelo, S33) | Escolha feita na conversa. |
| S47 | Notificações (sininho) | Já existentes: convite de escuderia (S21), aviso de fim de vínculo com a escuderia (S25), inclusão num Desafio com o pedido de permissão (S27), pedido pra seguir perfil privado (S29, S40) e dado repetido na sincronização (S42). Novas: pneu chegando no fim da vida útil (S12), por padrão quando a vida útil cai pra 60% (ou seja, depois de gastar 40%), com valor que o piloto pode mudar, e alguém te passou num Desafio (S27) | Escolha feita na conversa. |
| S48 | Níveis e experiência (XP) | XP: volta válida 1 (até 100 por dia); sessão com lacre válido e pelo menos 10 voltas 10; primeira sessão num circuito novo 30; bater a própria melhor volta num circuito 25; melhorar a consistência em relação às últimas 5 sessões no circuito 20; marcar os pneus em cada canto 5; terminar um Desafio 20; pódio no Desafio 60, 40 e 25; recorde do circuito 100. Anti-trapaça: só contam sessões com lacre válido; sessão apagada tira o XP dela; teto de 300 XP por dia; piloto convidado não gera XP pro dono. Níveis (XP total): Novato 0, Kartista 500, Piloto 1.500, Competidor 4.000, Veterano 9.000, Elite 18.000, Lenda 35.000. Valores aprovados por enquanto, podem ser ajustados | Recompensa psicológica sem ser fácil demais: uma sessão normal rende uns 30 a 50 XP, Kartista sai em 10 a 15 sessões e Elite perto de 400. |
| S49 | Leitura dos formatos de CSV | O site lê a versão do formato no cabeçalho de cada CSV (T29 do painel) e mantém um leitor pra cada versão, então arquivo antigo continua abrindo sempre | Nada quebra quando o formato mudar no futuro. |
| S50 | Monitoramento do servidor | UptimeRobot no plano gratuito, rodando na nuvem deles: checa o site e manda alerta quando ele cai. Plano grátis: 50 monitores, checagem a cada 5 minutos. Os termos atuais (conferidos em 16/12/2026) dizem que o UptimeRobot pode ser usado pra qualquer fim, inclusive comercial; o uso segue a política de uso justo deles | Saber que o site caiu antes dos pilotos; fora do servidor, ele continua avisando mesmo se o servidor cair. Só vai ser usado pra isso. |
| S51 | Esteira de teste de código | Sempre ter testes automáticos do código, rodando a cada mudança (CI). Vale pro site e pro painel (T31 do painel). | Com IA escrevendo rápido, o teste é o que pega o erro na hora, antes de seguir. |
| S52 | Selos de confiança da sessão | O site mostra um ícone diferente pra cada nível de confiança da sessão: “lacrada (placa)” e “assinada (celular)” (T43 do painel). Se as sessões do celular valem XP (S48) ainda não foi decidido | A chave no celular protege menos que a da placa; o selo deixa isso claro pra quem vê a sessão. |

## Regras por tipo de conta

Resumo das decisões acima, separado por tipo de conta. Só entra o que já foi decidido; o que não foi decidido aparece como "a definir". A escuderia ainda vai ser detalhada com o tempo (S4).

| O que pode fazer | Piloto | Escuderia | Master |
| --- | --- | --- | --- |
| Cadastro e entrada com e-mail e senha; recuperação por código no e-mail ou SMS (S3, S22) | Sim | Sim | Sim |
| Enviar sessões da placa, com login pela página da placa (S18, S19) | Sim | Não (S38) | Sim |
| Ver os próprios dashboards e a análise técnica (S8, S9) | Sim | Não (S38) | Sim |
| Importar e exportar sessões em CSV (S10) | Sim | Não (S38) | Sim |
| Apagar uma sessão; nunca editar (S32) | Sim | Não (S38) | Sim |
| Cadastrar tipos de kart e pneus (S7, S12) | Sim | Não (S38) | Sim |
| Criar pilotos convidados na própria conta (S20) | Sim | Não (S38) | Sim |
| Buscar pilotos com filtros de circuito, idade e região (S5) | Sim (S40) | Sim | Sim |
| Ver o card de perfil de qualquer piloto público (S5, S6) | Sim; perfil privado só se ele seguir, com aprovação (S29, S40) | Sim | Sim |
| Convidar pilotos pra escuderia (S4, S21) | Não | Sim | Sim |
| Ver a telemetria completa de pilotos vinculados, até uma semana após o fim do vínculo (S5, S25) | Não | Sim | Sim |
| Aceitar ou recusar convite de escuderia e sair quando quiser (S4, S25) | Sim | Não | - |
| Ligar o perfil privado (S28) | Sim | Não: a escuderia não pode ser privada | - |
| Seguir piloto (vê só o card) e aprovar seguidores no perfil privado (S29) | Sim | Sim, pode seguir pilotos | Sim |
| Criar Desafio e incluir pilotos direto como administrador dele (S27) | Sim | Sim | Sim |
| Ver recorde e top 10 de cada circuito (S34) | Sim | Sim | Sim |
| Apagar a própria conta (soft delete) (S23) | Sim | Sim | - |
| Ver contas apagadas por 30 dias (S23) | Não | Não | Sim |
| Fazer tudo no site (S24) | Não | Não | Sim |
| Pedir algo sobre os próprios dados, por formulário ou e-mail (S31) | Sim | Sim | - |

Papéis que dependem da situação, não do tipo de conta:

- **Dono da conta na placa:** piloto principal; os pilotos convidados que ele cria ficam no histórico dele, fora da progressão (S20).
- **Criador de Desafio:** administrador daquele Desafio (S27).
- **Seguidor:** vê só o card do piloto seguido (S29).
- **Responsável por menor:** autoriza a conta do menor por código (S30).
- **Usuário master:** é o desenvolvedor (Ícaro) (S24).

## Sem decisão

- [ ] **Ponto de atenção técnico (S45):** navegadores costumam bloquear um site seguro (HTTPS) de buscar dados direto num endereço local sem HTTPS, como a página da placa. Se isso travar, o caminho alternativo é: o piloto baixa o CSV pela página da placa e o PWA importa o arquivo salvo no celular, também sem internet. Testar no desenvolvimento.

## Pontos a pensar

- [ ] **Servidor do amigo:** a ideia é hospedar num servidor físico Linux de um amigo. Precisa confirmar com ele se dá pra usar e se a máquina tem IP fixo (em computador de casa a operadora costuma trocar o IP, e às vezes há CGNAT, que impede abrir porta).
- [ ] **Sugestões pra esse servidor (não aprovadas):** tudo em Docker, com o site, o Postgres e um Caddy na frente cuidando do HTTPS; Cloudflare Tunnel, que funciona com ou sem IP fixo e sem abrir porta no roteador; backup automático do banco pra fora daquela máquina (também por causa da LGPD).
- [ ] **O servidor é um Umbrel (umbrelOS):** segundo a pesquisa do amigo, o Docker já vem instalado; containers fora da loja são geridos pelo Portainer (ou Dockge); o Postgres precisa de volume nomeado, porque volume bind-mount pode se perder quando o Portainer reinicia ou atualiza; a porta 80 é do painel do Umbrel (com o túnel da Cloudflare apontando pro contêiner, isso deixa de ser problema); tudo deve ficar dentro do Docker, porque o que fica fora da pasta de dados pode sumir nas atualizações; o backup do banco pra fora da máquina passa a ser obrigatório. Modelo ainda não confirmado; se for Raspberry Pi, as imagens precisam ser arm64.
- [ ] **Respostas parciais do amigo:** o servidor tem IP fixo. Os 2 TB livres foram lembrados de cabeça, falta confirmar. Pra nós, 250 GB reservados bastariam (estimativa).
- [ ] **Criar o e-mail de contato (S31):** pros pedidos sobre os dados. Fazer assim que o resto estiver pronto.
- [ ] **VPS como alternativa (ideia, não decidido):** Ícaro está cogitando usar uma VPS em vez do servidor do amigo. Como tudo roda em Docker, a arquitetura não muda, e o túnel da Cloudflare e o backup continuam iguais. Vantagens: fica ligada direto, internet estável, não depende da casa de ninguém. Contra: custo mensal (estimativa de R$ 20 a 50 pra começar, a confirmar). Dá pra começar num e migrar depois: sobe os mesmos contêineres na VPS, copia o banco com um dump do Postgres, restaura e aponta o túnel pro lugar novo (uma tarde, com o site fora do ar por alguns minutos). Redundância (amigo + VPS): um principal e uma réplica do Postgres em tempo real; se o principal cair, a réplica vira principal, e o túnel da Cloudflare pode apontar pros dois. Redundância não soma armazenamento: os dois lados guardam os mesmos dados.
- [ ] **Domínio do site:** Ícaro vai resolver depois.

## Lembretes

- [ ] **LGPD:** lembrar ao longo do processo. Idade, sexo e cidade são dados pessoais, e a busca de pilotos pela escuderia envolve mostrar dados de quem não é vinculado. Por enquanto o foco é a parte estrutural.
- [ ] **Avisos de cookies:** o site vai ler os cookies dos usuários, então precisa ter os avisos.
- [ ] **Termos de uso:** deixar claro que os dados dos pilotos são tratados pra exibir o card de perfil às escuderias, e explicar como isso funciona. Motivo: até quem corre casualmente pode ser visto por uma escuderia, inclusive amadora, e ganhar uma chance ou um incentivo.
- [ ] **Soft delete e LGPD (S23):** a LGPD dá ao titular o direito de pedir a eliminação dos dados. Com soft delete, os dados continuam no banco, então vale definir por quanto tempo ficam guardados antes de apagar de vez ou anonimizar, e deixar isso nos termos de uso. Checar com alguém da área.
- [ ] **Termos de uso:** o rascunho está no doc "Acceleracing - Rascunho dos termos de uso e privacidade". Regra: avisos de vez em quando pros usuários, e sempre que algo tocar na LGPD, perguntar se o usuário permite.
- [ ] **Dados de menores (S30):** formulário enxuto (criança: nome e data de nascimento; responsável: nome, e-mail, celular, parentesco, CPF opcional) e consentimento por código. Confirmar com alguém da área.


## Notas separadas (pro grafo)

- [[S1 - Como os dados chegam do painel no site]]
- [[S2 - Envio ao vivo]]
- [[S3 - Formulário de cadastro]]
- [[S4 - Piloto e escuderia]]
- [[S5 - Busca de pilotos pela escuderia]]
- [[S6 - Card de perfil do piloto]]
- [[S7 - Cadastro dos tipos de kart]]
- [[S8 - Dashboard ao abrir]]
- [[S9 - Análise técnica]]
- [[S10 - Importação e exportação]]
- [[S11 - Saúde do pneu]]
- [[S12 - Vida útil de cada pneu]]
- [[S13 - Indicadores do dashboard]]
- [[S14 - Linguagem e banco]]
- [[S15 - Framework do front]]
- [[S16 - Bibliotecas de gráfico]]
- [[S17 - Cloudflare como prioridade]]
- [[S18 - Identificação no envio automático]]
- [[S19 - Duração do login na placa]]
- [[S20 - Conta e tabela de pilotos da placa]]
- [[S21 - Convite da escuderia]]
- [[S22 - Entrada e recuperação do acesso]]
- [[S23 - Apagar conta]]
- [[S24 - Admin (usuário master)]]
- [[S25 - Saída da escuderia]]
- [[S26 - Circuitos no site]]
- [[S27 - Desafio]]
- [[S28 - Opção de privacidade]]
- [[S29 - Seguir piloto]]
- [[S30 - Menores de idade]]
- [[S31 - Pedidos sobre os dados]]
- [[S32 - Apagar uma sessão]]
- [[S33 - Membros da escuderia]]
- [[S34 - Recorde do circuito]]
- [[S35 - Cobrança]]
- [[S36 - Segurança das regras]]
- [[S37 - Piloto vendo cards de outros]]
- [[S38 - Escuderia não corre]]
- [[S39 - Card por escuderia e escuderia apagada]]
- [[S40 - Piloto buscando pilotos]]
- [[S41 - Sessão repetida]]
- [[S42 - Sincronização entre a placa e o site]]
- [[S43 - Tour gamificado de boas-vindas]]
- [[S44 - Celular primeiro]]
- [[S45 - Site instalável (PWA) e uso offline]]
- [[S46 - Mais de um painel por conta]]
- [[S47 - Notificações (sininho)]]
- [[S48 - Níveis e experiência (XP)]]
- [[S49 - Leitura dos formatos de CSV]]
- [[S50 - Monitoramento do servidor]]
- [[S51 - Esteira de teste de código]]
- [[S52 - Selos de confiança da sessão]]

---
Voltar: [[00 Estado atual]] · [[00 Regras do projeto]] · [[06 Sem decisão]]
