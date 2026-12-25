# Sem decisão

Tudo o que foi sugerido ou está pendente e ainda não foi aprovado. Nada daqui é regra do projeto.

## Painel

- Outras formas de passar os dados pro site, inclusive analógicas (pensamento pra frente).
- XP e selo das sessões do celular (T43, S48): selos diferentes ("lacrada (placa)", "assinada (celular)") e se as sessões do celular valem XP.
- Criptografia da memória e secure boot do ESP32, pra proteger a chave da placa.
- Painel profissional (T32): o código não roda nesses aparelhos; o caminho seria o site importar os arquivos exportados por eles. Pesquisar formatos.
- Os sensores dos pneus sem fio, por ESP-NOW, em vez de por cabo CAN (estudo em [[Nó sem fio do pneu]]). Hoje o painel prevê os sensores ligados por cabo (T1, T2).

- Colunas pra pensar no futuro: satélites e direção (T37).

## Site

- Página da placa sem HTTPS pode ser bloqueada pelo navegador (S45). Alternativa: baixar o CSV e importar no PWA. Testar.
- Servidor: o do amigo (Umbrel, IP fixo, espaço a confirmar) ou uma VPS. Ver "Pontos a pensar" em [[Site - Decisões técnicas]].
- Domínio do site e e-mail de contato (S31).

## Perguntas abertas (de [[Tarefas]])

- GPS do celular x UBX no CSV do app de teste.
- Mínimo da primeira versão do site.
- Repositório do site: o T39 cobre só o sistema em C++.

## Desenvolvimento com IA

- Rascunho de regras de trabalho, itens não aprovados → [[Boas práticas com IA]]
- Ligar o Obsidian ao Claude por MCP no PC, com o plugin Local REST API (feito pela comunidade, não verificado).

## Hardware

- Tudo em "05 Hardware (hipotético)" é estudo. Nada comprado, nada aprovado.

---
Voltar: [[00 Estado atual]]
