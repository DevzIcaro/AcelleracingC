# Acceleracing

Sistema de telemetria de kart. Repositório único (monólito) do sistema em C++ (T39).

## Onde está cada coisa

- `CLAUDE.md` — regras pra IA que trabalha neste repositório.
- `acceleracing brain/` — cofre do Obsidian com toda a memória do projeto:
  - `00 Estado atual.md` — por onde começar.
  - `01 Decisões/Painel - Decisões técnicas.md` — decisões do painel (T).
  - `01 Decisões/Site - Decisões técnicas.md` — decisões do site (S).
  - `02 Tarefas/Tarefas.md` — ordem de desenvolvimento.
- `platformio.ini` — configuração do PlatformIO.
- `lib/nucleo/` — núcleo em C++: só a lógica, sem depender de aparelho (T32).
- `alvos/pwa/` — liga o núcleo ao navegador. `compilar.sh` gera os arquivos `app/nucleo.*`.
- `app/` — app de teste do celular (PWA, T38). É a pasta que o Cloudflare Pages publica (T42).
- `lib/simulador/` — GPS simulado, usado só nos testes.
- `test/` — testes automáticos, uma pasta por assunto.
- `.github/workflows/` — esteira que roda os testes no GitHub a cada push (T31).

## Rodar os testes no PC

Precisa do PlatformIO instalado (extensão PlatformIO IDE no VS Code, ou `pip install platformio`).

```
pio test -e native
```
