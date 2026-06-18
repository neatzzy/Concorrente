#include "combo.h"

Inimigo time_inimigo[NUM_INIMIGOS];
Campeao malphites[NUM_MALPHITES];
Campeao yasuos[NUM_YASUOS];

pthread_mutex_t mutex_jogo = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t  cond_mana  = PTHREAD_COND_INITIALIZER;
sem_t           sem_oportunidade;

void inicializar_estado(void) {
    for (int i = 0; i < NUM_INIMIGOS; i++) {
        time_inimigo[i] = (Inimigo){ .id = i, .vida_atual = VIDA_MAXIMA_INIMIGO, .vivo = 1 };
    }
    for (int i = 0; i < NUM_MALPHITES; i++) {
        malphites[i].id = i;
        snprintf(malphites[i].nome, sizeof(malphites[i].nome), "Malphite-%d", i);
        malphites[i].mana_atual = malphites[i].mana_maxima = MANA_MAXIMA;
    }
    for (int i = 0; i < NUM_YASUOS; i++) {
        yasuos[i].id = i;
        snprintf(yasuos[i].nome, sizeof(yasuos[i].nome), "Yasuo-%d", i);
        yasuos[i].mana_atual = yasuos[i].mana_maxima = MANA_MAXIMA;
    }
    sem_init(&sem_oportunidade, 0, 0);
}

int escolher_inimigo_vivo_no_chao(void) {
    int candidatos[NUM_INIMIGOS], total = 0;
    for (int i = 0; i < NUM_INIMIGOS; i++) {
        if (time_inimigo[i].vivo && !time_inimigo[i].no_ar)
            candidatos[total++] = i;
    }
    return total == 0 ? -1 : candidatos[rand() % total];
}

int encontrar_inimigo_no_ar(void) {
    for (int i = 0; i < NUM_INIMIGOS; i++) {
        if (time_inimigo[i].vivo && time_inimigo[i].no_ar)
            return i;
    }
    return -1;
}
