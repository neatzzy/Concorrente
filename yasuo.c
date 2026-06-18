#include "combo.h"

void *thread_yasuo(void *arg) {
    int id = *(int *) arg;
    Campeao *eu = &yasuos[id];

    while (1) {
        sem_wait(&sem_oportunidade);

        pthread_mutex_lock(&mutex_jogo);

        int alvo = encontrar_inimigo_no_ar();
        if (alvo == -1) {
            // knock-up expirou ou outro Yasuo agiu primeiro
            pthread_mutex_unlock(&mutex_jogo);
            continue;
        }

        while (eu->mana_atual < CUSTO_ULTIMATE_YASUO) {
            pthread_cond_wait(&cond_mana, &mutex_jogo);
            alvo = encontrar_inimigo_no_ar();
            if (alvo == -1) break;
        }

        if (alvo == -1 || eu->mana_atual < CUSTO_ULTIMATE_YASUO) {
            pthread_mutex_unlock(&mutex_jogo);
            continue;
        }

        eu->mana_atual -= CUSTO_ULTIMATE_YASUO;
        time_inimigo[alvo].no_ar = 0;
        time_inimigo[alvo].vida_atual -= DANO_ULTIMATE_YASUO;

        int vida = time_inimigo[alvo].vida_atual > 0 ? time_inimigo[alvo].vida_atual : 0;
        printf("[%s] ULTIMATE COMBO no Inimigo %d! Dano: %d (vida: %d)\n",
               eu->nome, alvo, DANO_ULTIMATE_YASUO, vida);

        if (time_inimigo[alvo].vida_atual <= 0) {
            time_inimigo[alvo].vida_atual = 0;
            time_inimigo[alvo].vivo = 0;
            time_inimigo[alvo].timestamp_morte = time(NULL);
            printf("[SISTEMA] Inimigo %d derrotado! Respawn em %ds.\n", alvo, TEMPO_RESPAWN_S);
        }

        pthread_mutex_unlock(&mutex_jogo);
    }
    return NULL;
}
