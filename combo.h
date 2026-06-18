#ifndef COMBO_H
#define COMBO_H

#include <pthread.h>
#include <semaphore.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define NUM_INIMIGOS  5
#define NUM_MALPHITES 2
#define NUM_YASUOS    2

#define VIDA_MAXIMA_INIMIGO   1000
#define MANA_MAXIMA           100
#define REGEN_MANA_QTD        15

#define CUSTO_KNOCKUP         60
#define CUSTO_ULTIMATE_YASUO  100
#define DANO_ULTIMATE_YASUO   400

#define TEMPO_EXPIRACAO_KNOCKUP_S 3
#define TEMPO_RESPAWN_S           5

#define INTERVALO_REGEN_MANA_S    1
#define VARREDURA_TEMPORIZADOR_S  1
#define VARREDURA_RESPAWN_S       1

typedef struct {
    int    id;
    int    vida_atual;
    int    vivo;
    int    no_ar;
    time_t timestamp_knockup;
    time_t timestamp_morte;
} Inimigo;

typedef struct {
    int  id;
    char nome[16];
    int  mana_atual;
    int  mana_maxima;
} Campeao;

extern Inimigo time_inimigo[NUM_INIMIGOS];
extern Campeao malphites[NUM_MALPHITES];
extern Campeao yasuos[NUM_YASUOS];

extern pthread_mutex_t mutex_jogo;
extern pthread_cond_t  cond_mana;
extern sem_t           sem_oportunidade;

void inicializar_estado(void);

int escolher_inimigo_vivo_no_chao(void);
int encontrar_inimigo_no_ar(void);

void *thread_malphite(void *arg);
void *thread_yasuo(void *arg);
void *thread_regeneracao_mana(void *arg);
void *thread_temporizador_knockup(void *arg);
void *thread_respawn(void *arg);

#endif
