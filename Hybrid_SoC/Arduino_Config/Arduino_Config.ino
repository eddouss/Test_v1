#include <mcp_can.h> // Librairie pour le contrôleur CAN MCP2515
#include <SPI.h>     // Librairie pour la communication SPI (utilisée par MCP2515)

// --- Configuration Matérielle et Globale ---
const int SPI_CS_PIN = 10; // Broche Chip Select pour le module MCP2515
MCP_CAN CAN(SPI_CS_PIN);   // Instance de l'objet MCP_CAN

bool canInitialized = false; // Drapeau pour savoir si le module CAN s'est bien initialisé

// --- Définitions pour la Communication Série avec Simulink ---

// Union pour les données REÇUES DE SIMULINK (V, T, I)
union SerialInputConverter {
  byte b[sizeof(float) * 9]; // 9 floats * 4 octets/float = 36 octets
  float fval[9];             // Accès aux floats V[0-3], T[0-3], I[0]
};
SerialInputConverter serialInputBuffer; // Buffer pour stocker les données de Simulink

const int NUM_INPUT_FLOATS_FROM_SIMULINK = 9;
const int TOTAL_DATA_BYTES_FROM_SIMULINK = NUM_INPUT_FLOATS_FROM_SIMULINK * sizeof(float);

// Union pour les données ENVOYÉES À SIMULINK (SoC des 4 cellules)
union SerialOutputConverter {
  byte b[sizeof(float) * 4]; // 4 floats * 4 octets/float = 16 octets
  float fval[4];             // Accès aux floats SoC[0-3]
};
SerialOutputConverter serialOutputBuffer; // Buffer pour stocker les SoC à envoyer à Simulink

const int NUM_OUTPUT_FLOATS_TO_SIMULINK = 4;
const int TOTAL_DATA_BYTES_TO_SIMULINK  = NUM_OUTPUT_FLOATS_TO_SIMULINK * sizeof(float);

// --- Définitions pour la Communication CAN avec le "TMS570" ---

// IDs des messages CAN pour envoyer les données au TMS
const unsigned long CAN_ID_TO_TMS_V12 = 0x101; // Envoi Tension Cellule 1 & 2
const unsigned long CAN_ID_TO_TMS_V34 = 0x102; // Envoi Tension Cellule 3 & 4
const unsigned long CAN_ID_TO_TMS_T12 = 0x103; // Envoi Température Cellule 1 & 2
const unsigned long CAN_ID_TO_TMS_T34 = 0x104; // Envoi Température Cellule 3 & 4
const unsigned long CAN_ID_TO_TMS_I   = 0x105; // Envoi Courant Pack

// IDs des messages CAN pour recevoir les SoC du TMS
const unsigned long CAN_ID_FROM_TMS_SOC12 = 0x201; // Réception SoC Cellule 1 & 2
const unsigned long CAN_ID_FROM_TMS_SOC34 = 0x202; // Réception SoC Cellule 3 & 4

const unsigned long CAN_RESPONSE_TIMEOUT_MS = 200; // Timeout en ms pour la réponse CAN du TMS

// Valeur SoC factice si pas de réponse du TMS ou si CAN non initialisé
const float FAKE_SOC_VALUE = 0.5f;

// Union pour convertir un float en octets pour les messages CAN
union CanFloatConverter {
    float f;
    byte b[sizeof(float)];
};

// --- Prototypes des Fonctions ---
bool receiveDataFromSimulink(SerialInputConverter& buffer);
void sendAllDataToTMS_via_CAN(const SerialInputConverter& buffer);
bool receiveSoCsFromTMS_via_CAN(SerialOutputConverter& socBuffer);
void sendSoCsToSimulink(const SerialOutputConverter& socBuffer);
void sendTwoFloatsViaCAN(unsigned long canId, float f1, float f2);
void sendSingleFloatViaCAN(unsigned long canId, float f1);

// =========================================================================
// SETUP: Exécuté une seule fois au démarrage
// =========================================================================
void setup() {
  Serial.begin(115200); // Initialise la communication série pour Simulink
  while (!Serial) {;}   // Attente que le port série soit prêt (pour certaines cartes)

  //Serial.println("Arduino PIL Bridge - Initializing...");

  // Initialisation du module MCP2515 pour la communication CAN
  if (CAN.begin(MCP_ANY, CAN_500KBPS, MCP_8MHZ) == CAN_OK) {
    CAN.setMode(MCP_NORMAL); // Mettre le MCP2515 en mode normal pour envoyer/recevoir
    canInitialized = true;
    //Serial.println("MCP2515 CAN Initialized Successfully!");
  } else {
    canInitialized = false;
    //Serial.println("WARNING: MCP2515 CAN Initialization Failed. CAN inactive.");
    // La simulation continuera, mais utilisera les FAKE_SOC_VALUE
  }
  //Serial.println("Arduino Ready.");
}

// =========================================================================
// LOOP: Exécuté en continu
// =========================================================================
void loop() {
  bool tmsRespondedCompletely = false;

  // 1. Tenter de recevoir les 9 floats de Simulink via Série
  if (receiveDataFromSimulink(serialInputBuffer)) {
    // Les données (V,T,I) sont maintenant dans serialInputBuffer.fval[]

    // 2. Si le CAN est initialisé, tenter d'envoyer ces données au TMS570 via CAN
    if (canInitialized) {
      sendAllDataToTMS_via_CAN(serialInputBuffer);

      // 3. Tenter de recevoir la réponse du TMS570 (les 4 SoCs) via CAN
      tmsRespondedCompletely = receiveSoCsFromTMS_via_CAN(serialOutputBuffer);
    }
    // Si canInitialized est false, tmsRespondedCompletely restera false

    // 4. Vérifier si le TMS a répondu (ou si le CAN était inactif).
    //    Si non, utiliser les SoC factices.
    if (!tmsRespondedCompletely) {
      //Serial.println("TMS No/Incomplete Response or CAN inactive. Sending FAKE SoCs.");
      for(int i=0; i < NUM_OUTPUT_FLOATS_TO_SIMULINK; ++i) {
        serialOutputBuffer.fval[i] = FAKE_SOC_VALUE;
      }
    }
    // Si tmsRespondedCompletely est true, serialOutputBuffer contient les SoC du TMS.

    // 5. Renvoyer les 4 SoC (réels du TMS ou factices) à Simulink via Série
    sendSoCsToSimulink(serialOutputBuffer);
  }
}

// =========================================================================
// Fonctions de Communication Série (avec Simulink)
// =========================================================================

/**
 * Lit les données (9 floats) envoyées par Simulink.
 * Attend TOTAL_DATA_BYTES_FROM_SIMULINK octets suivis de CR LF.
 * Stocke les données dans 'buffer'.
 * Retourne true si succès, false sinon.
 */
bool receiveDataFromSimulink(SerialInputConverter& buffer) {
  if (Serial.available() >= (TOTAL_DATA_BYTES_FROM_SIMULINK + 2)) { // +2 pour CR LF
    Serial.readBytes(buffer.b, TOTAL_DATA_BYTES_FROM_SIMULINK);
    char cr = Serial.read();
    char lf = Serial.read();

    if (cr == '\r' && lf == '\n') {
      return true; // Paquet valide reçu
    } else {
      //Serial.println("Série Erreur: Mauvais terminateurs.");
      while(Serial.available() > 0) Serial.read(); // Vider buffer série
      return false;
    }
  }
  return false; // Pas assez de données
}

/**
 * Envoie les 4 SoC contenus dans 'socBuffer' à Simulink.
 * Envoie TOTAL_DATA_BYTES_TO_SIMULINK octets suivis de CR LF.
 */
void sendSoCsToSimulink(const SerialOutputConverter& socBuffer) {
  Serial.write(socBuffer.b, TOTAL_DATA_BYTES_TO_SIMULINK);
  Serial.write((byte)'\r');
  Serial.write((byte)'\n');
  Serial.flush(); // S'assurer que les données sont envoyées
}

// =========================================================================
// Fonctions de Communication CAN (avec "TMS570")
// =========================================================================

/**
 * Envoie les 9 floats (V,T,I) du 'buffer' au TMS via plusieurs messages CAN.
 */
void sendAllDataToTMS_via_CAN(const SerialInputConverter& buffer) {
  // Ordre des floats dans buffer.fval[]: V[0-3], T[0-3], I[0]
  sendTwoFloatsViaCAN(CAN_ID_TO_TMS_V12, buffer.fval[0], buffer.fval[1]);
  sendTwoFloatsViaCAN(CAN_ID_TO_TMS_V34, buffer.fval[2], buffer.fval[3]);
  sendTwoFloatsViaCAN(CAN_ID_TO_TMS_T12, buffer.fval[4], buffer.fval[5]);
  sendTwoFloatsViaCAN(CAN_ID_TO_TMS_T34, buffer.fval[6], buffer.fval[7]);
  sendSingleFloatViaCAN(CAN_ID_TO_TMS_I,   buffer.fval[8]);
}

/**
 * Envoie deux floats dans un seul message CAN (8 octets de données).
 */
void sendTwoFloatsViaCAN(unsigned long canId, float f1, float f2) {
  CanFloatConverter converter1, converter2;
  unsigned char canData[8]; // 2 floats = 8 octets

  converter1.f = f1;
  converter2.f = f2;

  // Copier les octets des floats dans le buffer de données CAN
  for(int i=0; i<sizeof(float); ++i) canData[i] = converter1.b[i];
  for(int i=0; i<sizeof(float); ++i) canData[i+sizeof(float)] = converter2.b[i];

  CAN.sendMsgBuf(canId, 0, 8, canData); // 0 pour trame standard, 8 octets
}

/**
 * Envoie un seul float dans un message CAN (4 octets de données).
 */
void sendSingleFloatViaCAN(unsigned long canId, float f1) {
  CanFloatConverter converter1;
  // unsigned char canData[sizeof(float)]; // Directement la taille nécessaire
  // Correction: CAN.sendMsgBuf attend un pointeur sur un buffer de 8 octets, même si len < 8.
  // Il est plus sûr d'utiliser un buffer de 8 octets et de spécifier la longueur correcte.
  unsigned char canData[8] = {0}; // Initialise tout à 0

  converter1.f = f1;
  for(int i=0; i<sizeof(float); ++i) canData[i] = converter1.b[i];

  CAN.sendMsgBuf(canId, 0, sizeof(float), canData); // 0 pour trame standard, sizeof(float) octets
}

/**
 * Attend de recevoir les 4 SoCs du TMS via deux messages CAN.
 * Remplit 'socBuffer' avec les SoC reçus.
 * Retourne true si les deux messages SoC sont reçus dans le timeout, false sinon.
 */
bool receiveSoCsFromTMS_via_CAN(SerialOutputConverter& socBuffer) {
  unsigned long startTime = millis();
  unsigned char len = 0;
  unsigned char rxBuf[8]; // Buffer de réception CAN
  long unsigned int rxId; // ID du message CAN reçu
  CanFloatConverter c_float1, c_float2; // Pour convertir les octets reçus en floats

  bool gotSoc12 = false; // Drapeau pour le premier message SoC (SoC1, SoC2)
  bool gotSoc34 = false; // Drapeau pour le second message SoC (SoC3, SoC4)

  while (millis() - startTime < CAN_RESPONSE_TIMEOUT_MS) {
    if (CAN_MSGAVAIL == CAN.checkReceive()) { // Vérifier si un message CAN est disponible
      CAN.readMsgBuf(&rxId, &len, rxBuf);    // Lire le message

      // Traiter le message pour SoC1 et SoC2
      if (rxId == CAN_ID_FROM_TMS_SOC12 && len == 8 && !gotSoc12) { // 2 floats = 8 octets
        for(int i=0; i<sizeof(float); ++i) c_float1.b[i] = rxBuf[i];
        for(int i=0; i<sizeof(float); ++i) c_float2.b[i] = rxBuf[i+sizeof(float)];
        socBuffer.fval[0] = c_float1.f; // SoC Cellule 1
        socBuffer.fval[1] = c_float2.f; // SoC Cellule 2
        gotSoc12 = true;
        //Serial.println("CAN: Got SoC12");
      }
      // Traiter le message pour SoC3 et SoC4
      else if (rxId == CAN_ID_FROM_TMS_SOC34 && len == 8 && !gotSoc34) { // 2 floats = 8 octets
        for(int i=0; i<sizeof(float); ++i) c_float1.b[i] = rxBuf[i];
        for(int i=0; i<sizeof(float); ++i) c_float2.b[i] = rxBuf[i+sizeof(float)];
        socBuffer.fval[2] = c_float1.f; // SoC Cellule 3
        socBuffer.fval[3] = c_float2.f; // SoC Cellule 4
        gotSoc34 = true;
        //Serial.println("CAN: Got SoC34");
      }
    } // Fin if CAN_MSGAVAIL

    // Si les deux paquets de SoC ont été reçus, la mission est accomplie
    if (gotSoc12 && gotSoc34) {
      return true;
    }
  } // Fin while (timeout)

  //Serial.println("CAN: Timeout or incomplete SoCs received from TMS.");
  return false; // Timeout ou un des paquets SoC n'a pas été reçu
}