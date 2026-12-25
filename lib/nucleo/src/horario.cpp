#include "horario.h"

namespace acceleracing {
namespace {

constexpr std::int64_t MS_POR_SEGUNDO = 1000;
constexpr std::int64_t MS_POR_MINUTO = 60 * MS_POR_SEGUNDO;
constexpr std::int64_t MS_POR_HORA = 60 * MS_POR_MINUTO;
constexpr std::int64_t MS_POR_DIA = 24 * MS_POR_HORA;

struct Data {
    int ano;
    int mes;
    int dia;
};

// Transforma "dias desde 01/01/1970" em ano, mês e dia.
//
// Algoritmo "civil_from_days", de Howard Hinnant (domínio público):
// https://howardhinnant.github.io/date_algorithms.html
//
// Ele conta o ano a partir de março. Assim o 29 de fevereiro cai no fim do
// ano e o ano bissexto não precisa de tratamento especial. Usamos esta conta
// em vez das funções de hora do C porque elas dependem do fuso configurado em
// cada aparelho, e aqui o resultado tem que ser igual em todos.
Data dataDeDiasDesde1970(std::int64_t dias) {
    constexpr std::int64_t DIAS_DE_0000_03_01_ATE_1970 = 719468;
    constexpr std::int64_t DIAS_EM_400_ANOS = 146097;

    dias += DIAS_DE_0000_03_01_ATE_1970;
    const std::int64_t era =
        (dias >= 0 ? dias : dias - (DIAS_EM_400_ANOS - 1)) / DIAS_EM_400_ANOS;
    const std::int64_t diaDaEra = dias - era * DIAS_EM_400_ANOS;
    const std::int64_t anoDaEra =
        (diaDaEra - diaDaEra / 1460 + diaDaEra / 36524 - diaDaEra / 146096) / 365;
    const std::int64_t diaDoAno =
        diaDaEra - (365 * anoDaEra + anoDaEra / 4 - anoDaEra / 100);
    const std::int64_t mesDesdeMarco = (5 * diaDoAno + 2) / 153;

    const int dia = static_cast<int>(diaDoAno - (153 * mesDesdeMarco + 2) / 5 + 1);
    const int mes =
        static_cast<int>(mesDesdeMarco < 10 ? mesDesdeMarco + 3 : mesDesdeMarco - 9);
    const int ano = static_cast<int>(anoDaEra + era * 400 + (mes <= 2 ? 1 : 0));
    return {ano, mes, dia};
}

}  // namespace

DataHora converterUtcParaLocal(std::int64_t horaUtcMs, Fuso fuso) {
    const std::int64_t horaLocalMs =
        horaUtcMs + fuso.minutosDeDiferenca * MS_POR_MINUTO;

    std::int64_t dias = horaLocalMs / MS_POR_DIA;
    std::int64_t msNoDia = horaLocalMs % MS_POR_DIA;
    // Em C++ a divisão de número negativo arredonda pra cima. Antes de 1970
    // isso daria o dia errado, então voltamos um dia.
    if (msNoDia < 0) {
        msNoDia += MS_POR_DIA;
        --dias;
    }

    const Data data = dataDeDiasDesde1970(dias);
    return {
        data.ano,
        data.mes,
        data.dia,
        static_cast<int>(msNoDia / MS_POR_HORA),
        static_cast<int>(msNoDia % MS_POR_HORA / MS_POR_MINUTO),
        static_cast<int>(msNoDia % MS_POR_MINUTO / MS_POR_SEGUNDO),
        static_cast<int>(msNoDia % MS_POR_SEGUNDO),
    };
}

}  // namespace acceleracing
