#include "combo.h"

int main(void) {
    srand((unsigned int) time(NULL));
    inicializar_estado();

    pthread_t malphite_threads[NUM_MALPHITES];
    pthread_t yasuo_threads[NUM_YASUOS];
    pthread_t thread_regen, thread_timer, thread_resp;

    int ids_malphite[NUM_MALPHITES];
    int ids_yasuo[NUM_YASUOS];

    printf("=== Ultimate combo concorrente ===\n\n");
    printf("- Nro de inimigos: %d\n", NUM_INIMIGOS);
    printf("- Nro de Yasuos: %d\n", NUM_YASUOS);
    printf("- Nro de Malphites: %d\n\n", NUM_MALPHITES);

    for (int i = 0; i < NUM_MALPHITES; i++) {
        ids_malphite[i] = i;
        pthread_create(&malphite_threads[i], NULL, thread_malphite, &ids_malphite[i]);
    }
    for (int i = 0; i < NUM_YASUOS; i++) {
        ids_yasuo[i] = i;
        pthread_create(&yasuo_threads[i], NULL, thread_yasuo, &ids_yasuo[i]);
    }
    pthread_create(&thread_regen, NULL, thread_regeneracao_mana, NULL);
    pthread_create(&thread_timer, NULL, thread_temporizador_knockup, NULL);
    pthread_create(&thread_resp,  NULL, thread_respawn, NULL);

    while (1)
        sleep(1);

    return 0;
}
