#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include "FreeRTOS.h"
#include "task.h"


/**
 * @brief Inicializa e gerencia a conexão Wi-Fi.
 * 
 * Esta função deve ser usada como entry point de uma task FreeRTOS.
 * Internamente, chama o driver Wi-Fi (wifi_init, wifi_connect, wifi_poll)
 * e mantém a pilha Wi-Fi funcionando.
 * 
 * @param param Parâmetro genérico da task (não usado atualmente)
 */
void wifi_task(void *param);

#endif
