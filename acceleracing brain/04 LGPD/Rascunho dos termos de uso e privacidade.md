# Acceleracing - Rascunho dos termos de uso e privacidade

Dec 16, 2026 · @icaro

Base pra montar os termos de uso e a política de privacidade, juntando o que já foi decidido no projeto que toca na LGPD. É um rascunho de trabalho, não um texto final: antes de publicar, precisa passar por alguém da área jurídica. Cada item aponta pra decisão de origem (S = site, T = painel).

## 1. Que dados o Acceleracing coleta

**Princípio:** o site coleta só o necessário, sem pedir dado que não usa.

**Cadastro (S3):** nome, sobrenome, idade, sexo, e-mail, senha, celular, cidade e tipo de conta (piloto ou escuderia). Foto de perfil opcional, pra piloto e escuderia.

**Menores de idade (S30):** o menor pode ter conta com autorização do responsável. Da criança: nome e data de nascimento. Do responsável: nome completo, e-mail, celular e parentesco, com CPF opcional. O responsável confirma a autorização com um código enviado pro e-mail ou celular dele. Documentos pra competições de verdade ficam com a organização ou federação, não com o site.

**Dados das sessões (painel e site):** posição de GPS e traçado, tempos de volta, velocidade, temperatura dos pneus, clima informado pelo piloto, tipo de kart, tipo de pneu, qual pneu estava em cada canto e o circuito (T8, T11, T17 a T19).

**Aparelho usado na sessão (T32, T33):** o sistema identifica se os dados vêm de uma placa ou de um celular, pedindo permissão antes, e grava no CSV de qual aparelho e de qual fonte de GPS vieram. Ponto a confirmar com alguém da área: se essa informação do aparelho conta como dado pessoal.

**Chave do aparelho (T43):** no primeiro uso, cada aparelho gera um par de chaves e a chave pública fica guardada no site, ligada à conta, pra conferir a assinatura das sessões. A chave privada nunca sai do aparelho. Ponto a confirmar com alguém da área: se essa chave pública ligada à conta conta como dado pessoal.

**Cookies:** o site lê cookies dos usuários, então precisa de aviso de cookies.

## 2. Pra que os dados são usados

- Mostrar os dashboards e a análise das sessões pro próprio piloto (S8, S9).
- Calcular a consistência, a evolução e a saúde/vida útil dos pneus (S6, S11, S12).
- Montar o card de perfil que as escuderias veem (S5, S6).
- Mostrar posições e tempos nos Desafios (S27).
- Recuperar o acesso à conta por código no e-mail ou SMS (S22).

## 3. Quem vê os dados

- **O próprio piloto:** tudo da conta dele. Sessões de outros pilotos que usaram o kart dele ficam só no histórico e não entram na progressão dele (S20).
- **Qualquer escuderia:** só o card de perfil (nome, sobrenome, idade, modelo de kart, circuitos corridos, evolução, melhor volta e consistência por circuito), e pode buscar pilotos por circuito, idade e região (S5, S6).
- **Escuderia vinculada:** a telemetria completa do piloto, só depois que ele aceita o convite (S4, S5). Se o vínculo acabar, de qualquer um dos lados, ela continua vendo os dados por uma semana e depois perde o acesso; os dois lados são avisados (S25).
- **Participantes de um Desafio:** as posições e os tempos de quem está no Desafio. Quem cria pode incluir qualquer piloto direto; os outros entram por convite (S27).
- **Acesso master (desenvolvedor):** pode ver tudo, inclusive contas apagadas por 30 dias (S23, S24).

## 4. Onde os dados ficam e como são protegidos

- Servidor próprio, hospedado num servidor de terceiro (amigo), em contêineres Docker, com banco Postgres.
- Todo acesso passa pelo túnel da Cloudflare, com HTTPS (S17, T20).
- Senha guardada de forma segura.
- Backup automático do banco fora da máquina.
- Toda permissão é checada no servidor, e o banco só devolve os dados que cada usuário pode ver (S36).
- Registro de quem acessou o quê, principalmente o master e as escuderias (S36).
- Limite de 10 tentativas de login ou de código, com 10 minutos de espera depois (S36).

## 5. Apagar a conta

- A conta é apagada por soft delete: some na hora pros pilotos e escuderias (S23).
- O acesso master ainda vê os dados por 30 dias.
- Depois dos 30 dias, os dados são anonimizados: os números das sessões ficam nas estatísticas sem nada que identifique o piloto.
- Se uma escuderia apagar a conta, só os dados dela entram no soft delete. Os cards do piloto referentes ao período em que correu por ela ficam na conta dele. Depois dos 30 dias, todos os dados da escuderia são deletados, e o card mostra o nome da escuderia antiga com um aviso de que ela foi encerrada (S39).

## 6. Avisos e pedidos de permissão

Regra geral: o site mostra, de vez em quando, avisos pros usuários sobre o uso dos dados. Sempre que algo tocar na LGPD, o usuário recebe o lembrete e é perguntado se permite ou não.

Momentos já identificados:

- **Cadastro:** aceite dos termos de uso e aviso de cookies.
- **Convite de escuderia:** o piloto aceita ou recusa (S4, S21).
- **Inclusão num Desafio:** o piloto incluído pelo criador recebe o lembrete e é perguntado se permite mostrar os tempos dele; se recusar, sai do Desafio (S27).
- **Fim do vínculo com a escuderia:** os dois lados são avisados da semana de acesso que resta (S25).
- **Login da placa expirado:** aviso de que a sessão acabou (S19).
- **Opção de privacidade:** o piloto tem um botão pra habilitar a privacidade (S28). Com ela ligada, ele sai da busca das escuderias e os tempos dele somem; só quem segue o piloto tem acesso. O seguidor vê só o card de perfil; no perfil privado, o piloto aprova cada seguidor, e no aberto qualquer um segue sem aprovação (S29). Quem já tem vínculo com o piloto (escuderia, Desafios, seguidores) continua vendo como antes. O recorde de cada circuito aparece pra todo mundo; se o dono do recorde tiver perfil privado, aparece como "Piloto desconhecido". A lista pode ser expandida até os 10 melhores tempos, com a mesma regra (S34).
- **Identificação do aparelho:** antes de identificar se é placa ou celular, o sistema pede permissão (T32).

## 7. Direitos do titular (LGPD, art. 18)

Os termos precisam explicar como o usuário pede: confirmação de que os dados são tratados, acesso, correção, anonimização, bloqueio ou eliminação, portabilidade, informação sobre com quem os dados são compartilhados e revogação do consentimento. A exportação das sessões em CSV (S10) já ajuda na portabilidade.

## 8. Pontos em aberto pra fechar os termos

- [ ] **Desafio com inclusão direta:** o piloto incluído direto tem os tempos mostrados sem ter aceitado. Ele recebe o lembrete e é perguntado se permite (seção 6). Decidido: se recusar, ele sai do Desafio.
- [ ] **Registro de acesso do master:** decidido (S36): o site registra quem acessou o quê, principalmente o master e as escuderias.
- [ ] **Ponto a pesquisar – menores de idade:** confirmar com alguém da área se o formulário enxuto (seção 1) e o consentimento por código atendem às regras da LGPD pra dados de crianças e adolescentes.
- [ ] **Serviços de terceiros:** Cloudflare e o serviço de envio de SMS e e-mail recebem dados. Os termos precisam citar com quem os dados são compartilhados, e a Cloudflare pode envolver transferência pra fora do Brasil.
- [ ] **Contato pra pedidos de privacidade:** decidido (S31): formulário no site que envia o pedido por e-mail, e o próprio e-mail de contato. Falta criar o e-mail e definir quem responde.
- [ ] **Consentimento:** definir como o usuário aceita os termos no cadastro e como revoga.

---
Voltar: [[00 Estado atual]] · [[00 Regras do projeto]] · [[06 Sem decisão]]
