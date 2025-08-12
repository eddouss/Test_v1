/** @file HL_sys_main.c
*   @brief Application main file
*   @date 11-Dec-2018
*   @version 04.07.01
*
*   This file contains an empty main function,
*   which can be used for the application.
*/

/*
* Copyright (C) 2009-2018 Texas Instruments Incorporated - www.ti.com
* ... (copyright notice)
*/

/* USER CODE BEGIN (0) */
#include "HL_sci.h"
#include "SOC_Hybride_cellul.h" // <<< MODIFIÉ: Inclusion du header du nouveau modèle
#include <string.h>
#include "HL_rti.h"
/* USER CODE END */

/* Include Files */

#include "HL_sys_common.h"

/* USER CODE BEGIN (1) */

// --- DÉFINITIONS POUR LA COMMUNICATION SCI (MODIFIÉES) ---
#define BYTES_PER_FLOAT sizeof(float)

// Reçu de Simulink: V, T, I (3 flottants)
#define NUM_FLOATS_RECEIVE 3
#define TOTAL_RECEIVE_BYTES (NUM_FLOATS_RECEIVE * BYTES_PER_FLOAT) // 3 * 4 = 12 octets

// Envoyé à Simulink: SOC_TMS (1 flottant)
#define NUM_FLOATS_SEND 1
#define TOTAL_SEND_BYTES (NUM_FLOATS_SEND * BYTES_PER_FLOAT)       // 1 * 4 = 4 octets

// Buffers
uint8_t receive_byte_buffer[TOTAL_RECEIVE_BYTES];
uint8_t send_data_buffer[TOTAL_SEND_BYTES];
const uint8_t terminator_bytes[2] = {'\r', '\n'};
// float execution_Time = 0; // Commenté, non utilisé dans ce test

// --- Fonctions de conversion d'Endianness (inchangées) ---
float bytes_BE_to_float_LE(uint8_t* be_bytes) {
    union { float f; uint8_t le_bytes[4]; } c;
    c.le_bytes[0]=be_bytes[3]; c.le_bytes[1]=be_bytes[2]; c.le_bytes[2]=be_bytes[1]; c.le_bytes[3]=be_bytes[0];
    return c.f;
}
void float_LE_to_bytes_BE(float f_val, uint8_t* be_bytes_out) {
    union { float f; uint8_t le_bytes[4]; } c;
    c.f = f_val;
    be_bytes_out[0]=c.le_bytes[3]; be_bytes_out[1]=c.le_bytes[2]; be_bytes_out[2]=c.le_bytes[1]; be_bytes_out[3]=c.le_bytes[0];
}

/* USER CODE END */

/** @fn void main(void)
*   @brief Application main function
*/

/* USER CODE BEGIN (2) */
/* USER CODE END */

int main(void)
{
/* USER CODE BEGIN (3) */
    // --- INITIALISATION ---
    sciInit();
    // rtiInit(); // Non nécessaire pour ce test
    // rtiStartCounter(rtiREG1, rtiCOUNTER_BLOCK0); // Non nécessaire pour ce test

    // === Initialisation des entrées constantes du modèle pour UNE SEULE cellule ===
    // rtU est la structure d'entrée globale définie dans SOC_Hybride_cellul.h
    // On simule une erreur d'initialisation : la vérité terrain est à 70%
    // mais l'estimateur embarqué démarre à 58%.
    rtU.SOC0 = 0.58f;
    rtU.InitialR0 = 0.9f; // Valeur plausible pour la résistance initiale (9 mOhm)

    // Initialise l'état interne du modèle (ex: états des filtres)
    SOC_Hybride_cellul_initialize(); // <<< MODIFIÉ: Appel de la bonne fonction d'init

    // Vider le buffer de réception SCI au démarrage
    while ((sciREG1->FLR & (uint32_t)SCI_RX_INT) != 0U) {
        (void)sciReceiveByte(sciREG1);
    }

    // --- BOUCLE PRINCIPALE ---
    for(;;)
    {
        float V_input, T_input, I_input;

        // === ÉTAPE 1: Recevoir 3 flottants (V, T, I) de Simulink ===
        sciReceive(sciREG1, TOTAL_RECEIVE_BYTES, receive_byte_buffer);
        // Attendre et consommer les terminateurs
        volatile uint8_t term1_recv = (uint8_t)sciReceiveByte(sciREG1);
        volatile uint8_t term2_recv = (uint8_t)sciReceiveByte(sciREG1);

        // === ÉTAPE 2: Convertir les octets reçus (BE) en floats (CPU LE) ===
        V_input = bytes_BE_to_float_LE(&receive_byte_buffer[0 * BYTES_PER_FLOAT]);
        T_input = bytes_BE_to_float_LE(&receive_byte_buffer[1 * BYTES_PER_FLOAT]);
        I_input = bytes_BE_to_float_LE(&receive_byte_buffer[2 * BYTES_PER_FLOAT]);

        // === ÉTAPE 3: Préparer les entrées pour le modèle ===
        // Les entrées qui varient à chaque pas de temps
        rtU.CellVoltage = V_input;
        rtU.CellTemperature = T_input;
        rtU.Current = I_input; // Ce courant inclut l'offset ajouté dans Simulink

        // === ÉTAPE 4: Exécuter une étape du modèle embarqué ===
        SOC_Hybride_cellul_step(); // <<< MODIFIÉ: Appel de la bonne fonction step

        // === ÉTAPE 5: Préparer le SOC calculé pour l'envoi ===
        // rtY est la structure de sortie globale. rtY.SOC contient le résultat.
        float_LE_to_bytes_BE(rtY.SOC, &send_data_buffer[0]);

        // === ÉTAPE 6: Envoyer le flottant unique (SOC) à Simulink ===
        sciSend(sciREG1, TOTAL_SEND_BYTES, send_data_buffer);
        sciSend(sciREG1, 2, (uint8_t*)terminator_bytes);
    }
/* USER CODE END */

    return 0;
}


/* USER CODE BEGIN (4) */
// Callback de notification SCI (peut rester vide)
void sciNotification(sciBASE_t *sci, uint32 flags) { (void)sci; (void)flags; }

// Callback de notification RTI (non utilisée dans ce test mais conservée)
void rtiNotification(rtiBASE_t *rtiREG, uint32 notification)
{
    // Cette fonction serait utilisée pour la mesure du temps d'exécution
    // mais elle est désactivée dans la fonction main pour ce test.
}
/* USER CODE END */
