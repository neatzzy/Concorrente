#include "combo.h"

static inline int min(int a, int b) { return a < b ? a : b; }

void *thread_regeneracao_mana(void *arg) {
    (void) arg;
    while (1) {
        sleep(INTERVALO_REGEN_MANA_S);

        pthread_mutex_lock(&mutex_jogo);
        for (int i = 0; i < NUM_MALPHITES; i++)
            malphites[i].mana_atual = min(malphites[i].mana_atual + REGEN_MANA_QTD, MANA_MAXIMA);
        for (int i = 0; i < NUM_YASUOS; i++)
            yasuos[i].mana_atual = min(yasuos[i].mana_atual + REGEN_MANA_QTD, MANA_MAXIMA);
        pthread_cond_broadcast(&cond_mana);
        pthread_mutex_unlock(&mutex_jogo);
    }
    return NULL;
}

void *thread_temporizador_knockup(void *arg) {
    (void) arg;
    while (1) {
        sleep(VARREDURA_TEMPORIZADOR_S);

        pthread_mutex_lock(&mutex_jogo);
        time_t agora = time(NULL);
        for (int i = 0; i < NUM_INIMIGOS; i++) {
            if (time_inimigo[i].no_ar &&
                (agora - time_inimigo[i].timestamp_knockup) >= TEMPO_EXPIRACAO_KNOCKUP_S) {
                time_inimigo[i].no_ar = 0;
                printf("[SISTEMA] Suspensao aerea do Inimigo %d expirou.\n", i);
            }
        }
        pthread_mutex_unlock(&mutex_jogo);
    }
    return NULL;
}

void *thread_respawn(void *arg) {
    (void) arg;
    while (1) {
        sleep(VARREDURA_RESPAWN_S);

        pthread_mutex_lock(&mutex_jogo);
        time_t agora = time(NULL);
        for (int i = 0; i < NUM_INIMIGOS; i++) {
            if (!time_inimigo[i].vivo &&
                (agora - time_inimigo[i].timestamp_morte) >= TEMPO_RESPAWN_S) {
                time_inimigo[i].vivo = 1;
                time_inimigo[i].vida_atual = VIDA_MAXIMA_INIMIGO;
                time_inimigo[i].no_ar = 0;
                printf("[SISTEMA] Inimigo %d reapareceu com vida plena (%d HP)!\n", i, VIDA_MAXIMA_INIMIGO);
            }
        }
        pthread_mutex_unlock(&mutex_jogo);
    }
    return NULL;
}
