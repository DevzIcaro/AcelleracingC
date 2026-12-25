// Telas do app de teste (tarefas 2.1 e 2.3).
// Aqui só tem tela e GPS. Quem decide volta, tempo e largada é o núcleo em C++.

import { desenharMapa } from './mapa.js';

// Os mesmos números de EventoDaSessao, em sessao_ao_vivo.h.
const CIRCUITO_FECHADO = 1;
const VOLTA_COMPLETA = 2;

const AJUSTE_SEM_TOQUE_MS = 15000;
const DURACAO_DO_MOMENTO_MS = 5000;
const TEMPO_PRA_ENCERRAR_MS = 900; // igual à transição de .segurando, no CSS
const SEM_SINAL_DEPOIS_DE_MS = 6000;
const PASSOS_DO_CONTROLE = 1000; // o controle vai de -500 a 500: uma volta inteira

const el = (id) => document.getElementById(id);

let nucleo = null;
let pontos = [];
let circuito = [];
let salvo = true;
let vigiaDoGps = null;
let travaDaTela = null;
let relogio = null;
let fimDoAjuste = null;
let fimDoMomento = null;
let largadaNoMeio = 0; // parte do circuito (0 a 1) que fica no meio do controle
let ultimoPonto = null; // { horaMs, chegouEm }

function mostrarTela(id) {
  for (const nome of ['inicio', 'corrida', 'fim']) el(nome).hidden = nome !== id;
  window.scrollTo(0, 0);
}

// ---------- Tempos ----------

function formatarTempo(ms, casas = 3) {
  const divisor = 10 ** (3 - casas);
  const total = Math.max(0, casas === 3 ? Math.round(ms) : Math.floor(ms / divisor) * divisor);
  const minutos = Math.floor(total / 60000);
  const segundos = String(Math.floor((total % 60000) / 1000)).padStart(2, '0');
  const resto = String(total % 1000).padStart(3, '0').slice(0, casas);
  return `${minutos}:${segundos}.${resto}`;
}

const formatarDiferenca = (ms) => `+${(ms / 1000).toFixed(3)}`;

function temposDasVoltas() {
  return Array.from({ length: nucleo._quantidade_de_voltas() }, (_, i) =>
    nucleo._tempo_da_volta_ms(i));
}

// ---------- Mapa ----------

function lerCircuito() {
  return Array.from({ length: nucleo._pontos_do_contorno() }, (_, i) => ({
    latitude: nucleo._latitude_do_contorno(i),
    longitude: nucleo._longitude_do_contorno(i),
  }));
}

function lerLargada() {
  if (circuito.length === 0) return null;
  return {
    latitude: nucleo._largada_latitude(),
    longitude: nucleo._largada_longitude(),
    rumo: nucleo._largada_rumo(),
  };
}

function desenharCorrida() {
  const inicio = nucleo._inicio_da_volta_ms();
  const trajeto = Number.isNaN(inicio) ? pontos : pontos.filter((p) => p.horaMs >= inicio);
  desenharMapa(el('mapa-da-corrida'), { circuito, trajeto, largada: lerLargada() });
}

function desenharFim() {
  desenharMapa(el('mapa-do-fim'), {
    circuito,
    trajeto: circuito.length > 0 ? [] : pontos,
    largada: lerLargada(),
  });
}

// ---------- GPS ----------

function receberPosicao({ coords, timestamp }) {
  const ponto = {
    horaMs: Math.round(timestamp),
    latitude: coords.latitude,
    longitude: coords.longitude,
    velocidade: coords.speed, // null quando o celular não informa
    precisao: coords.accuracy,
  };
  pontos.push(ponto);
  salvo = false;
  ultimoPonto = { horaMs: ponto.horaMs, chegouEm: performance.now() };

  const evento = nucleo._adicionar_ponto(
    ponto.horaMs, ponto.latitude, ponto.longitude, ponto.velocidade ?? NaN, ponto.precisao);

  mostrarGps(ponto.precisao);
  if (evento === CIRCUITO_FECHADO) abrirPlacarDeVoltas();
  if (evento === VOLTA_COMPLETA) comemorarVolta();
  atualizarPlacar();
  desenharCorrida();
}

function mostrarGps(precisao) {
  const [nivel, qualidade] =
    precisao <= 8 ? [3, 'bom'] : precisao <= 20 ? [2, 'médio'] : [1, 'fraco'];
  el('gps').dataset.nivel = nivel;
  el('texto-do-gps').textContent = `GPS ${qualidade}, erro ${Math.round(precisao)} m`;
}

function mostrarSemSinal(texto) {
  el('gps').dataset.nivel = 0;
  el('texto-do-gps').textContent = texto;
}

function receberErro(erro) {
  if (erro.code !== erro.PERMISSION_DENIED) {
    mostrarSemSinal('Sem sinal de GPS');
    return;
  }
  pararGravacao();
  mostrarErro('A localização está bloqueada. Toque no ícone ao lado do endereço da página, ' +
    'libere a localização e tente de novo.');
  mostrarTela('inicio');
}

function mostrarErro(texto) {
  el('texto-do-erro').textContent = texto;
  el('erro').hidden = false;
}

// ---------- Tela durante a corrida ----------

function prepararPlacar() {
  delete el('placar').dataset.momento;
  el('titulo-do-placar').textContent = 'Conhecendo o circuito';
  el('dica').hidden = false;
  el('tempo').hidden = true;
  el('tempos').hidden = true;
  el('ajustar').hidden = true;
  el('corrida').classList.remove('ajustando');
  mostrarSemSinal('Procurando o GPS');
}

// T44: a largada foi colocada sozinha. O circuito já abre no ajuste, pra que os
// tempos da sessão inteira saiam certos. A gravação continua enquanto isso.
function abrirPlacarDeVoltas() {
  circuito = lerCircuito();
  el('dica').hidden = true;
  el('tempo').hidden = false;
  el('tempos').hidden = false;
  el('ajustar').hidden = false;
  navigator.vibrate?.([200, 100, 200]);
  abrirAjuste();
}

function abrirAjuste() {
  centralizarControle(el('posicao-na-corrida'));
  el('corrida').classList.add('ajustando');
  desenharCorrida();
  esperarToqueNoAjuste();
}

// Andando, ninguém deve mexer na tela: sem toque, os tempos voltam sozinhos.
function esperarToqueNoAjuste() {
  clearTimeout(fimDoAjuste);
  fimDoAjuste = setTimeout(fecharAjuste, AJUSTE_SEM_TOQUE_MS);
}

function fecharAjuste() {
  clearTimeout(fimDoAjuste);
  el('corrida').classList.remove('ajustando');
  atualizarPlacar();
  atualizarRelogio();
  desenharCorrida();
}

function ajustarNaCorrida() {
  moverLargada(el('posicao-na-corrida'));
  desenharCorrida();
  esperarToqueNoAjuste();
}

// Por alguns segundos o placar mostra o tempo da volta que acabou.
function comemorarVolta() {
  const tempos = temposDasVoltas();
  const tempo = tempos.pop();
  const melhorAntes = Math.min(...tempos);
  const melhorou = tempos.length > 0 && tempo < melhorAntes;

  el('placar').dataset.momento = melhorou ? 'melhor' : 'volta';
  el('titulo-do-placar').textContent =
    melhorou ? 'Melhor volta!' : `Volta ${tempos.length + 1} completa`;
  escreverTempo(formatarTempo(tempo));
  if (melhorou) navigator.vibrate?.(300);

  clearTimeout(fimDoMomento);
  fimDoMomento = setTimeout(() => {
    delete el('placar').dataset.momento;
    atualizarPlacar();
  }, DURACAO_DO_MOMENTO_MS);
}

function escreverTempo(texto) {
  el('tempo').textContent = texto;
  el('tempo').classList.toggle('comprido', texto.length > 6);
}

function atualizarPlacar() {
  if (circuito.length === 0) return;
  const ultima = nucleo._ultima_volta_ms();
  const melhor = nucleo._melhor_volta_ms();
  el('ultima').textContent = Number.isNaN(ultima) ? '--' : formatarTempo(ultima);
  el('melhor').textContent = Number.isNaN(melhor) ? '--' : formatarTempo(melhor);
  el('diferenca').textContent = ultima > melhor ? formatarDiferenca(ultima - melhor) : '';
  if (el('placar').dataset.momento) return;

  const volta = nucleo._volta_atual();
  el('titulo-do-placar').textContent = volta > 0 ? `Volta ${volta}` : 'Passe pela largada';
  if (volta === 0) escreverTempo(formatarTempo(0, 1));
}

// O GPS manda um ponto por segundo; entre um e outro, o relógio da tela continua.
function atualizarRelogio() {
  if (!ultimoPonto) return;
  const semNovidade = performance.now() - ultimoPonto.chegouEm;
  if (semNovidade > SEM_SINAL_DEPOIS_DE_MS) mostrarSemSinal('Sem sinal de GPS');

  const inicio = nucleo._inicio_da_volta_ms();
  if (Number.isNaN(inicio) || el('placar').dataset.momento) return;
  // Só décimos: milésimos correndo na tela não dá pra ler.
  escreverTempo(formatarTempo(ultimoPonto.horaMs + semNovidade - inicio, 1));
}

// Com a tela apagada o navegador para de receber o GPS.
async function manterTelaAcesa() {
  try {
    travaDaTela = await navigator.wakeLock.request('screen');
  } catch {
    el('dica').textContent =
      'Complete uma volta, passando de novo pelo mesmo lugar. Não deixe a tela apagar, senão a gravação para.';
  }
}

// ---------- Começar e encerrar ----------

function comecar() {
  if (!navigator.geolocation) {
    mostrarErro('Este navegador não tem GPS. Abra no Chrome do celular.');
    return;
  }
  pontos = [];
  circuito = [];
  salvo = true;
  ultimoPonto = null;
  nucleo._nova_sessao();
  el('erro').hidden = true;
  prepararPlacar();
  mostrarTela('corrida');
  desenharCorrida();

  manterTelaAcesa();
  relogio = setInterval(atualizarRelogio, 100);
  vigiaDoGps = navigator.geolocation.watchPosition(receberPosicao, receberErro, {
    enableHighAccuracy: true,
    maximumAge: 0,
    timeout: 15000,
  });
}

function pararGravacao() {
  navigator.geolocation.clearWatch(vigiaDoGps);
  vigiaDoGps = null;
  clearInterval(relogio);
  clearTimeout(fimDoAjuste);
  clearTimeout(fimDoMomento);
  travaDaTela?.release();
  travaDaTela = null;
}

function encerrar() {
  pararGravacao();
  const temCircuito = circuito.length > 0;
  el('sem-volta').hidden = temCircuito;
  el('resultado').hidden = pontos.length === 0;
  document.querySelector('.ajuste').hidden = !temCircuito;
  el('salvar').disabled = pontos.length === 0;
  mostrarTela('fim');
  if (temCircuito) centralizarControle(el('posicao'));
  mostrarResultado();
}

// ---------- Resultado e ajuste da largada (T24, T44) ----------

function mostrarResultado() {
  const tempos = temposDasVoltas();
  const melhor = Math.min(...tempos);
  const quantas = tempos.length === 1 ? '1 volta' : `${tempos.length} voltas`;
  el('titulo-do-fim').textContent = tempos.length > 0 ? quantas : 'Sessão encerrada';

  el('lista-de-voltas').replaceChildren(...tempos.map((tempo, i) => {
    const linha = document.createElement('li');
    const ehMelhor = tempo === melhor;
    linha.className = ehMelhor ? 'melhor' : '';
    linha.innerHTML = `<span>Volta ${i + 1}</span><strong>${formatarTempo(tempo)}</strong>` +
      `<span class="diferenca">${ehMelhor
        ? '<svg class="icone" aria-hidden="true"><use href="#i-trofeu"/></svg>Melhor'
        : formatarDiferenca(tempo - melhor)}</span>`;
    return linha;
  }));
  desenharFim();
}

// O controle começa no meio, pra dar pra levar a largada pra trás e pra frente.
function centralizarControle(controle) {
  largadaNoMeio = nucleo._fracao_da_largada();
  controle.value = 0;
}

// O núcleo refaz os tempos de todas as voltas com a largada no lugar novo.
function moverLargada(controle) {
  const fracao = largadaNoMeio + Number(controle.value) / PASSOS_DO_CONTROLE;
  nucleo._mover_largada((fracao + 1) % 1); // o circuito é fechado: antes do começo é o fim
}

// ---------- Salvar ----------

// Gravação crua pros testes (tarefa 0.5). Ainda NÃO é o CSV formato 1 (tarefa 1.9).
function salvarGravacao() {
  const linhas = pontos.map((p) =>
    [p.horaMs, p.latitude, p.longitude, p.velocidade ?? '', p.precisao].join(','));
  const texto = ['hora_utc_ms,latitude,longitude,velocidade_m_s,precisao_m', ...linhas, ''].join('\n');
  const endereco = URL.createObjectURL(new Blob([texto], { type: 'text/csv' }));

  const link = document.createElement('a');
  link.href = endereco;
  link.download = `gravacao-teste-${pontos[0].horaMs}.csv`;
  link.click();
  setTimeout(() => URL.revokeObjectURL(endereco), 60000);
  salvo = true;
}

function pedirNovaSessao() {
  if (salvo) mostrarTela('inicio');
  else el('confirmar').showModal();
}

// ---------- Botão de segurar ----------

// Encerrar exige segurar: com a trepidação, um toque sem querer acabaria a sessão.
function ligarBotaoDeSegurar(botao, acao) {
  let espera = null;
  const soltar = () => {
    clearTimeout(espera);
    botao.classList.remove('segurando');
  };
  botao.addEventListener('pointerdown', () => {
    botao.classList.add('segurando');
    espera = setTimeout(() => {
      soltar();
      acao();
    }, TEMPO_PRA_ENCERRAR_MS);
  });
  for (const evento of ['pointerup', 'pointerleave', 'pointercancel']) {
    botao.addEventListener(evento, soltar);
  }
  botao.addEventListener('contextmenu', (evento) => evento.preventDefault());
  // Teclado e leitor de tela não conseguem segurar: neles o clique (detail 0) basta.
  botao.addEventListener('click', (evento) => {
    if (evento.detail === 0) acao();
  });
}

// ---------- Tela clara e escura ----------

function aplicarTema(tema) {
  const claro = tema === 'claro';
  document.documentElement.dataset.tema = tema;
  document.querySelector('meta[name="theme-color"]').content = claro ? '#ffffff' : '#0e1013';
  for (const botao of document.querySelectorAll('[data-trocar-tema]')) {
    botao.querySelector('use').setAttribute('href', claro ? '#i-lua' : '#i-sol');
    botao.setAttribute('aria-label',
      claro ? 'Trocar pra tela escura' : 'Trocar pra tela clara, boa no sol');
  }
}

function trocarTema() {
  const novo = document.documentElement.dataset.tema === 'claro' ? 'escuro' : 'claro';
  aplicarTema(novo);
  try { localStorage.setItem('tema', novo); } catch { /* sem armazenamento: vale só agora */ }
  if (!el('corrida').hidden) desenharCorrida();
}

function temaSalvo() {
  try { return localStorage.getItem('tema') ?? 'escuro'; } catch { return 'escuro'; }
}

// ---------- Ligações ----------

aplicarTema(temaSalvo());
for (const botao of document.querySelectorAll('[data-trocar-tema]')) {
  botao.addEventListener('click', trocarTema);
}
el('comecar').addEventListener('click', comecar);
ligarBotaoDeSegurar(el('encerrar'), encerrar);
el('ajustar').addEventListener('click', abrirAjuste);
el('pronto').addEventListener('click', fecharAjuste);
el('posicao-na-corrida').addEventListener('input', ajustarNaCorrida);
el('posicao').addEventListener('input', () => {
  moverLargada(el('posicao'));
  mostrarResultado();
});
el('salvar').addEventListener('click', salvarGravacao);
el('nova').addEventListener('click', pedirNovaSessao);
el('confirmar').addEventListener('close', () => {
  if (el('confirmar').returnValue !== 'apagar') return;
  salvo = true;
  mostrarTela('inicio');
});

// Celular virou de lado: o mapa muda de tamanho.
window.addEventListener('resize', () => {
  if (!el('corrida').hidden) desenharCorrida();
  if (!el('fim').hidden) desenharFim();
});

// O navegador solta a trava quando a pessoa troca de app; ao voltar, pede de novo.
document.addEventListener('visibilitychange', () => {
  if (document.visibilityState === 'visible' && vigiaDoGps !== null) manterTelaAcesa();
});

// Fechar a página perde a gravação.
window.addEventListener('beforeunload', (evento) => {
  if (!salvo) evento.preventDefault();
});

const textoDeComecar = el('comecar').querySelector('span');
carregarNucleo().then((modulo) => {
  nucleo = modulo;
  el('comecar').disabled = false;
  textoDeComecar.textContent = 'Começar';
}).catch(() => {
  textoDeComecar.textContent = 'Não carregou';
  mostrarErro('O app não carregou. Confira a internet e abra a página de novo.');
});
