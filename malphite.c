#include "combo.h"

void *thread_malphite(void *arg) {
    int id = *(int *) arg;
    Campeao *eu = &malphites[id];

    while (1) {
        sleep(1 + rand() % 2);

        pthread_mutex_lock(&mutex_jogo);

        while (eu->mana_atual < CUSTO_KNOCKUP)
            pthread_cond_wait(&cond_mana, &mutex_jogo);

        int alvo = escolher_inimigo_vivo_no_chao();
        if (alvo == -1) {
            pthread_mutex_unlock(&mutex_jogo);
            continue;
        }

        eu->mana_atual -= CUSTO_KNOCKUP;
        time_inimigo[alvo].no_ar = 1;
        time_inimigo[alvo].timestamp_knockup = time(NULL);

        printf("[%s] suspendeu o Inimigo %d no ar! (mana: %d/%d)\n",
               eu->nome, alvo, eu->mana_atual, MANA_MAXIMA);

        pthread_mutex_unlock(&mutex_jogo);

        // sem_post fora da região crítica para não bloquear Yasuo desnecessariamente
        sem_post(&sem_oportunidade);
    }
    return NULL;
}
