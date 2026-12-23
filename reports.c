#include "session.h"
#include "input.h"
#include <string.h>

// Compara datas locais como AAAAMMDD, sem assumir dias de 24 horas.
static int day_key(time_t t) {
    struct tm *d = localtime(&t);
    return d ? (d->tm_year+1900)*10000 + (d->tm_mon+1)*100 + d->tm_mday : 0;
}

static time_t read_date(bool clock) {
    char text[64] = "", extra = 0;
    int d = 0, m = 0, y = 0, h = 0, min = 0;
    if (!read_string(text, sizeof text)) return -1;
    int fields = clock ? sscanf(text,"%2d/%2d/%4d %2d:%2d%c",&d,&m,&y,&h,&min,&extra)
                       : sscanf(text,"%2d/%2d/%4d%c",&d,&m,&y,&extra);
    if (fields != (clock ? 5 : 3) || y < 1970 || m < 1 || m > 12 || d < 1 ||
        d > 31 || h < 0 || h > 23 || min < 0 || min > 59) return -1;
    struct tm date = {.tm_year=y-1900,.tm_mon=m-1,.tm_mday=d,.tm_hour=h,.tm_min=min,.tm_isdst=-1};
    time_t value = mktime(&date);
    // mktime normaliza datas impossiveis, por exemplo 31 de abril.
    if (date.tm_mday != d || date.tm_mon != m-1 || date.tm_year != y-1900 ||
        date.tm_hour != h || date.tm_min != min) return -1;
    return value;
}

time_t ask_start(void) {
    printf("Aluguer importado. Inicio real (DD/MM/AAAA HH:MM): ");
    time_t start = read_date(true);
    return start > 0 && start <= time(NULL) ? start : 0;
}

const char *reason_name(const Bike *b) {
    if (b->status != 'M') return "-";
    switch (b->reason) {
        case 'A': return "Avaria";
        case 'R': return "Revisao periodica";
        case 'O': return "Outro";
        default: return "Sem motivo registado";
    }
}

void maintenance(Session *s) {
    int id = 0;
    printf("Numero da bicicleta: ");
    if (!read_int(&id)) { puts("Numero invalido."); return; }
    for (int i = 0; i < s->nb; i++) {
        Bike *b = &s->bikes[i];
        if (b->id != id) continue;
        if (b->status == 'A') { puts("Bicicleta alugada."); return; }
        char c = 0;
        if (b->status == 'M') {
            printf("%s. Repor como disponivel? [S/N] ", reason_name(b));
            if (!read_char(&c) || c != 'S') return;
            b->status = 'D';
            b->reason = 0;
        } else {
            printf("[A] Avaria | [R] Revisao periodica | [O] Outro | [Q] Voltar: ");
            if (!read_char(&c) || !strchr("ARO",c)) return;
            b->status = 'M';
            b->reason = c;
        }
        printf("Bicicleta #%d | %c | %s\n",id,b->status,reason_name(b));
        return;
    }
    puts("Bicicleta inexistente.");
}

FILE *ask_export(void) {
    char name[MAX_FILENAME_LEN] = "", path[MAX_PATH_LEN] = "";
    printf("Nome do ficheiro TXT: ");
    FILE *f = read_string(name,sizeof name) ? open_export(name,path,sizeof path) : NULL;
    if (f) printf("Destino: %s\n",path);
    else puts("Nome invalido ou erro de escrita.");
    return f;
}

void finish_export(FILE *f) {
    int error = ferror(f);
    puts(fclose(f) || error ? "Falha na gravacao." : "Listagem guardada.");
}

static void report(FILE *out, const Session *s, int option, int from, int to) {
    double revenue = 0, minutes[MAX_TARIFFS] = {0}, total = 0;
    int count[MAX_TARIFFS] = {0}, n = 0, best = 0;
    if (option != 11) fprintf(out,"Periodo inclusivo: %08d a %08d (AAAAMMDD)\n", from,to);
    for (int i = 0; i < s->nr; i++) {
        const Rental *r = &s->rentals[i];
        int k = type_index(r->bike_type);
        // Faturacao pela data de devolucao, procura pela data de inicio.
        time_t t = option == 9 ? r->end_time : r->start_time;
        if (option != 11 && (!t || day_key(t) < from || day_key(t) > to)) continue;
        if (option == 8) {
            char start[32] = "", end[32] = "";
            format_rental_time(r->start_time,start,sizeof start);
            format_rental_time(r->end_time,end,sizeof end);
            fprintf(out,"Aluguer #%d | Bicicleta #%d %s | %c | %s - %s | %.2f EUR\n",
                    r->id,r->bike_id,r->bike_type,r->status,start,end,r->price);
        } else if (option == 10) {
            if (r->status == 'C') continue;
        } else {
            if (r->status != 'T') continue;
            revenue += r->price;
            double duration = difftime(r->end_time,r->start_time)/60.0;
            minutes[k] += duration;
            total += duration;
        }
        n++;
        if (++count[k] > best) best = count[k];
    }
    if (option == 9) fprintf(out,"Total faturado: %.2f EUR\n",revenue);
    else if (!n) fprintf(out,"Sem alugueres para apresentar.\n");
    else if (option == 10) {
        fprintf(out,"Tipos mais alugados (%d):",best);
        for (int i = 0; i < MAX_TARIFFS; i++)
            if (count[i] == best) fprintf(out," %s",type_name(i));
        fputc('\n',out);
    } else if (option == 11) {
        fprintf(out,"Duracao media geral: %.2f min\n",total/n);
        for (int i = 0; i < MAX_TARIFFS; i++) {
            fprintf(out,"%-10s ",type_name(i));
            if (count[i]) fprintf(out,"%.2f min\n",minutes[i]/count[i]);
            else fprintf(out,"sem dados\n");
        }
    }
}

void report_menu(const Session *s, int option) {
    int from = 0, to = 0;
    if (option != 11) {
        printf("Data (DD/MM/AAAA): ");
        time_t first = read_date(false), last = first;
        if (option != 8 && first != -1) {
            printf("Data final (DD/MM/AAAA): ");
            last = read_date(false);
        }
        if (first == -1 || last == -1 || last < first) {
            puts("Data ou intervalo invalido.");
            return;
        }
        from = day_key(first);
        to = day_key(last);
    }
    report(stdout,s,option,from,to);
    printf("[E] Exportar TXT | Enter para voltar: ");
    char c = 0;
    if (read_char(&c) && c == 'E') {
        FILE *f = ask_export();
        if (f) {
            report(f,s,option,from,to);
            finish_export(f);
        }
    }
}
