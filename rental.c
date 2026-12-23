#include "rental.h"

#include <ctype.h>
#include <math.h>
#include <errno.h>
#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif
#include <stdio.h>
#include <string.h>

#include "config.h"

// Formata um timestamp para texto legivel (ou "-" se ainda nao definido)
void format_rental_time(time_t timestamp, char *buffer, size_t size) {
    // Validar parametros de entrada
    if (buffer == NULL || size == 0) {
        return;
    }

    // Sem data definida (ex.: aluguer ainda em curso)
    if (timestamp == 0) {
        strncpy(buffer, "-", size - 1);
        buffer[size - 1] = '\0';
        return;
    }

    struct tm *tm_info = localtime(&timestamp);
    // Converter para hora local quando possivel
    if (tm_info != NULL) {
        strftime(buffer, size, "%d/%m/%Y %H:%M:%S", tm_info);
    } else {
        strncpy(buffer, "-", size - 1);
        buffer[size - 1] = '\0';
    }
}

// Escreve a listagem de alugueres no stream indicado (ecra ou ficheiro)
// status_filter: 'A', 'T', 'C' para filtrar por estado, ou '\0' para listar todos
int write_rentals_list(FILE *stream, const Rental *rentals, int total_rentals,
                       char status_filter) {
    int count = 0;

    // Validar parametros recebidos
    if (stream == NULL || rentals == NULL) {
        return 0;
    }

    // Percorrer e imprimir apenas os alugueres que correspondem ao filtro
    for (int i = 0; i < total_rentals; i++) {
        if (status_filter != '\0' && rentals[i].status != status_filter) {
            continue;
        }

        // Imprimir cabecalho apenas quando encontrar o primeiro registo
        if (count == 0) {
            fprintf(stream, "%-4s | %-6s | %-10s | %-6s | %-19s | %-19s | %s\n",
                    "ID", "Bike", "Tipo", "Estado", "Inicio", "Fim", "Preco");
        }

        char start_buf[32] = "";
        char end_buf[32] = "";

        format_rental_time(rentals[i].start_time, start_buf, sizeof(start_buf));
        format_rental_time(rentals[i].end_time, end_buf, sizeof(end_buf));

        fprintf(stream, "%-4d | %-6d | %-10s | %-6c | %-19s | %-19s | %.2f\n",
                rentals[i].id,
                rentals[i].bike_id,
                rentals[i].bike_type,
                rentals[i].status,
                start_buf,
                end_buf,
                rentals[i].price);
        count++;
    }

    // Informar caso nenhum registo corresponda ao filtro
    if (count == 0) {
        fprintf(stream, "Nenhum aluguer encontrado.\n");
    }

    return count;
}

// Aceita apenas letras, numeros, '-', '_' e '.' no nome do ficheiro
static int is_valid_filename(const char *filename) {
    if (filename == NULL || filename[0] == '\0') {
        return 0;
    }

    for (int i = 0; filename[i] != '\0'; i++) {
        const unsigned char c = (unsigned char)filename[i];
        if (!isalnum(c) && c != '-' && c != '_' && c != '.') {
            return 0;
        }
    }

    return 1;
}

FILE *open_export(const char *filename, char *out_path, size_t out_path_size) {
    char final_path[MAX_PATH_LEN] = "";
    const char *extension = ".txt";
    size_t name_len = 0;
    size_t ext_len = strlen(extension);
    int has_txt = 0;
    int written = 0;
    FILE *file = NULL;

    // Validar parametros e nome de ficheiro
    if (!is_valid_filename(filename)) {
        return NULL;
    }

    name_len = strlen(filename);
    // Verificar se o nome ja termina com ".txt"
    if (name_len >= ext_len && strcmp(filename + name_len - ext_len, extension) == 0) {
        has_txt = 1;
    }

    // Montar o caminho completo dentro de OUTPUT_DIR
    if (has_txt) {
        written = snprintf(final_path, sizeof(final_path), "%s/%s", OUTPUT_DIR, filename);
    } else {
        written = snprintf(final_path, sizeof(final_path), "%s/%s%s", OUTPUT_DIR, filename, extension);
    }

    // Validar que o caminho coube no buffer
    if (written < 0 || (size_t)written >= sizeof(final_path)) {
        return NULL;
    }

#ifdef _WIN32
    int result = _mkdir(OUTPUT_DIR);
#else
    int result = mkdir(OUTPUT_DIR, 0755);
#endif
    if (result && errno != EEXIST) return NULL;
    file = fopen(final_path, "w");
    if (file && out_path && out_path_size)
        snprintf(out_path, out_path_size, "%s", final_path);
    return file;
}

int export_rentals_txt(const Rental *rentals, int total_rentals,
                       char status_filter, const char *filename,
                       char *out_path, size_t out_path_size) {
    if (!rentals || !is_valid_filename(filename)) return -1;
    FILE *file = open_export(filename, out_path, out_path_size);
    if (!file) return 0;
    write_rentals_list(file, rentals, total_rentals, status_filter);
    int failed = ferror(file);
    return fclose(file) == 0 && !failed;
}

int load_tariffs(const char *path, Tariff *tariffs, int max_tariffs) {
    if (!path || !tariffs || max_tariffs < MAX_TARIFFS) return -1;
    FILE *file = fopen(path, "r");
    if (!file) return -1;
    char line[256] = "";
    int count = 0, seen[MAX_TARIFFS] = {0};
    while (fgets(line, sizeof line, file)) {
        Tariff t = {0};
        char extra = 0;
        if (!strncmp(line, "<tipo>", 6) || strspn(line, " \t\r\n") == strlen(line)) continue;
        int k = -1;
        if (sscanf(line, "%15s %lf %lf %c", t.type, &t.hourly_rate, &t.daily_rate, &extra) != 3 ||
            (k = type_index(t.type)) < 0 || seen[k] ||
            !isfinite(t.hourly_rate) || !isfinite(t.daily_rate) ||
            t.hourly_rate < 0 || t.daily_rate < 0) {
            count = -1;
            break;
        }
        seen[k] = 1;
        tariffs[count++] = t;
    }
    if (ferror(file)) count = -1;
    fclose(file);
    return count == MAX_TARIFFS ? count : -1;
}

static double calculate_rental_price(const Tariff *tariffs, int total_tariffs,
                                     const char *type, time_t start_time, time_t end_time) {
    double hourly_rate = 0.0;
    double daily_rate = 0.0;
    int found = 0;
    double elapsed_seconds = 0.0;
    long long hours = 1;
    double price = 0.0;

    // Procurar os precos correspondentes ao tipo da bicicleta
    for (int i = 0; i < total_tariffs; i++) {
        if (strcmp(tariffs[i].type, type) == 0) {
            hourly_rate = tariffs[i].hourly_rate;
            daily_rate = tariffs[i].daily_rate;
            found = 1;
            break;
        }
    }

    if (!found) {
        return -1.0;
    }

    elapsed_seconds = difftime(end_time, start_time);
    // Arredondar horas por excesso (minimo 1 hora)
    if (elapsed_seconds > 0.0) {
        hours = ((long long)elapsed_seconds + 3599L) / 3600L;
    }

    // Aplicar regra de preco por hora ou diaria conforme LIMIAR_DIARIO
    if (hours < LIMIAR_DIARIO) {
        price = hourly_rate * (double)hours;
        // Aplicar desconto de longa duracao quando aplicavel
        if (hours >= MIN_HORAS_DESCONTO) {
            price *= (1.0 - (double)DESCONTO_LONGA_DURACAO / 100.0);
        }
    } else {
        long long days = (hours + 23L) / 24L;
        price = daily_rate * (double)days;
    }

    return round(price * 100.0) / 100.0;
}

int return_rental(Bike *bikes, int total_bikes,
                  Rental *rentals, int total_rentals,
                  const Tariff *tariffs, int total_tariffs,
                  int rental_id, Rental *out_rental) {
    int rental_index = -1;
    time_t now = 0;

    // Validar parametros recebidos
    if (bikes == NULL || rentals == NULL || tariffs == NULL || rental_id <= 0) {
        return -1;
    }

    // Procurar aluguer ativo com o ID indicado (evita dupla cobranca)
    for (int i = 0; i < total_rentals; i++) {
        if (rentals[i].id == rental_id && rentals[i].status == 'A') {
            rental_index = i;
            break;
        }
    }

    if (rental_index == -1) {
        return 0;
    }

    now = time(NULL);
    if (!rentals[rental_index].start_time || now < rentals[rental_index].start_time) return -1;
    double price = calculate_rental_price(
        tariffs, total_tariffs,
        rentals[rental_index].bike_type,
        rentals[rental_index].start_time,
        now
    );
    if (price < 0 || !isfinite(price)) return -1;
    rentals[rental_index].end_time = now;
    rentals[rental_index].price = price;
    rentals[rental_index].status = 'T';

    // Repor a bicicleta correspondente como disponivel
    for (int i = 0; i < total_bikes; i++) {
        if (bikes[i].id == rentals[rental_index].bike_id) {
            bikes[i].status = 'D';
            break;
        }
    }

    if (out_rental != NULL) {
        *out_rental = rentals[rental_index];
    }

    return 1;
}

// Procura um aluguer pelo seu numero (inclui ativos, terminados e cancelados)
const Rental *find_rental_by_id(const Rental *rentals, int total_rentals, int rental_id) {
    // Validar parametros de entrada
    if (rentals == NULL || total_rentals <= 0 || rental_id <= 0) {
        return NULL;
    }

    // Percorrer o historico de alugueres ate encontrar o ID
    for (int i = 0; i < total_rentals; i++) {
        if (rentals[i].id == rental_id) {
            return &rentals[i];
        }
    }

    return NULL;
}

// Cancela um aluguer ativo, repoe a bicicleta como disponivel e nao cobra valor
int cancel_rental(Bike *bikes, int total_bikes,
                  Rental *rentals, int total_rentals,
                  int rental_id, Rental *out_rental) {
    int rental_index = -1;

    // Validar parametros recebidos
    if (bikes == NULL || rentals == NULL || rental_id <= 0) {
        return -1;
    }

    // Procurar aluguer ativo com o ID indicado
    for (int i = 0; i < total_rentals; i++) {
        if (rentals[i].id == rental_id && rentals[i].status == 'A') {
            rental_index = i;
            break;
        }
    }

    // Aluguer inexistente ou ja terminado/cancelado
    if (rental_index == -1) {
        return 0;
    }

    rentals[rental_index].status = 'C';
    rentals[rental_index].end_time = time(NULL);
    rentals[rental_index].price = 0.0;

    // Repor a bicicleta correspondente como disponivel (A -> D)
    for (int i = 0; i < total_bikes; i++) {
        if (bikes[i].id == rentals[rental_index].bike_id) {
            bikes[i].status = 'D';
            break;
        }
    }

    if (out_rental != NULL) {
        *out_rental = rentals[rental_index];
    }

    return 1;
}

int create_rental(Bike *bikes, int total_bikes,
                  Rental *rentals, int *total_rentals, int max_rentals,
                  const char *type, Rental *out_rental) {
    int bike_index = -1;

    // Validar parametros recebidos
    if (bikes == NULL || rentals == NULL || total_rentals == NULL || type == NULL) {
        return -1;
    }

    // Garantir espaco para novo registo de aluguer
    if (*total_rentals >= max_rentals) {
        return -1;
    }

    // Procurar a primeira bicicleta disponivel do tipo escolhido
    for (int i = 0; i < total_bikes; i++) {
        if (bikes[i].status == 'D' && strcmp(bikes[i].type, type) == 0) {
            bike_index = i;
            break;
        }
    }

    // Sem disponibilidade: manter os dados inalterados
    if (bike_index == -1) {
        return 0;
    }

    
    bikes[bike_index].status = 'A';

    Rental new_rental = {0};
    new_rental.id = (*total_rentals) + 1;
    new_rental.bike_id = bikes[bike_index].id;
    strncpy(new_rental.bike_type, bikes[bike_index].type, sizeof(new_rental.bike_type) - 1);
    new_rental.start_time = time(NULL);
    new_rental.end_time = 0;
    new_rental.status = 'A';
    new_rental.price = 0.0;

    rentals[*total_rentals] = new_rental;
    (*total_rentals)++;

    if (out_rental != NULL) {
        *out_rental = new_rental;
    }

    return 1;
}
