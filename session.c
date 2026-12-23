#include "session.h"
#include <errno.h>
#include <math.h>
#include <string.h>
#include <stdint.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define DATA "bikerent.bin"
#define VERSION "BR01"

// Deteta alteracoes acidentais no ficheiro local.
static uint32_t checksum(const Session *s) {
    const unsigned char *bytes = (const unsigned char *)s;
    uint32_t value = 2166136261u;
    for (size_t i = 0; i < sizeof *s; i++)
        value = (value ^ bytes[i]) * 16777619u;
    return value;
}

static bool valid(const Session *s) {
    if (!s || s->nb < 1 || s->nb > CAPACIDADE_MAX || s->nr < 0 || s->nr > MAX_RENTALS)
        return false;
    bool seen[MAX_TARIFFS] = {0}, active[CAPACIDADE_MAX] = {0};
    for (int i = 0; i < MAX_TARIFFS; i++) {
        const Tariff *t = &s->tariffs[i];
        if (!memchr(t->type, 0, sizeof t->type)) return false;
        int k = type_index(t->type);
        if (k < 0 || seen[k] || !isfinite(t->hourly_rate) || !isfinite(t->daily_rate)
            || t->hourly_rate < 0 || t->daily_rate < 0) return false;
        seen[k] = true;
    }
    for (int i = 0; i < s->nb; i++) {
        const Bike *b = &s->bikes[i];
        if (b->id <= 0 || !memchr(b->type, 0, sizeof b->type) || type_index(b->type) < 0 ||
            !b->status || !strchr("DAM", b->status) ||
            (b->reason && (b->status != 'M' || !strchr("ARO", b->reason)))) return false;
        for (int j = 0; j < i; j++)
            if (s->bikes[j].id == b->id) return false;
    }
    // Uma bicicleta alugada tem exatamente um registo ativo.
    for (int i = 0; i < s->nr; i++) {
        const Rental *r = &s->rentals[i];
        int j = 0;
        while (j < s->nb && s->bikes[j].id != r->bike_id) j++;
        if (j == s->nb || r->id != i+1 || !memchr(r->bike_type, 0, sizeof r->bike_type) ||
            strcmp(r->bike_type, s->bikes[j].type) || !isfinite(r->price) || r->price < 0 ||
            !r->status || !strchr("ATC", r->status) || (r->status != 'T' && r->price != 0))
            return false;
        if (r->status == 'A') {
            if (active[j] || r->end_time) return false;
            active[j] = true;
        } else if (!r->end_time || r->end_time < r->start_time ||
                   (r->status == 'T' && !r->start_time)) return false;
    }
    for (int j = 0; j < s->nb; j++)
        if (active[j] != (s->bikes[j].status == 'A')) return false;
    return true;
}

static bool replace_session(void) {
#ifdef _WIN32
    // O rename do Windows falha quando ja existe uma sessao.
    return MoveFileExA(DATA ".tmp", DATA, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
#else
    return rename(DATA ".tmp", DATA) == 0;
#endif
}

bool save_session(const Session *s) {
    if (!valid(s)) return false;
    FILE *f = fopen(DATA ".tmp", "wb");
    if (!f) return false;
    uint32_t sum = checksum(s);
    bool ok = fwrite(VERSION, 1, 4, f) == 4 && fwrite(s, sizeof *s, 1, f) == 1 &&
              fwrite(&sum, sizeof sum, 1, f) == 1;
    // Substituir a sessao anterior apenas depois de concluir a escrita.
    if (fclose(f) || !ok || !replace_session()) {
        remove(DATA ".tmp");
        return false;
    }
    return true;
}

bool load_session(Session *s) {
    if (!s) return false;
    FILE *f = fopen(DATA, "rb");
    if (f) {
        char version[4] = {0};
        uint32_t sum = 0;
        bool ok = fread(version, 1, 4, f) == 4 && !memcmp(version, VERSION, 4) &&
                  fread(s, sizeof *s, 1, f) == 1 && fread(&sum, sizeof sum, 1, f) == 1 &&
                  fgetc(f) == EOF && !ferror(f) && sum == checksum(s) && valid(s);
        fclose(f);
        return ok;
    }
    if (errno != ENOENT) return false;
    s->nb = load_bikes(BIKES_FILE, s->bikes, CAPACIDADE_MAX);
    if (s->nb <= 0 || load_tariffs(TARIFF_FILE, s->tariffs, MAX_TARIFFS) != MAX_TARIFFS)
        return false;
    s->nr = 0;
    // Os ficheiros iniciais nao indicam quando foi feito o levantamento.
    for (int i = 0; i < s->nb; i++) {
        const Bike *b = &s->bikes[i];
        if (b->status == 'A') {
            Rental r = {.id=s->nr+1, .bike_id=b->id, .status='A'};
            strcpy(r.bike_type, b->type);
            s->rentals[s->nr++] = r;
        }
    }
    return save_session(s);
}
