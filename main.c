/**
 * ============================================================================
 * NOME PROGETTO: Screen Fill Doom-Style (Chaos Edition)
 * DESCRIZIONE:   Algoritmo di visualizzazione per il riempimento pseudo-casuale
 * dello schermo. Utilizza una Rete di Feistel modificata per
 * garantire una permutazione perfetta senza ripetizioni.
 * ALGORITMO:     Feistel Network a 8 Round + Bit Scrambling + Rejection Sampling.
 * ============================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

// Gestione della portabilità per Windows (Virtual Terminal Sequences)
#ifdef _WIN32
    #include <windows.h>
    #ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
        #define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
    #endif
#endif

// --- COSTANTI DI CONFIGURAZIONE ---
#define WIDTH 40        // Larghezza viewport
#define HEIGHT 20       // Altezza viewport
#define START_Y 3       // Offset verticale (lascia spazio per il prompt)
#define START_X 2       // Offset orizzontale

/**
 * Funzione F (Round Function) - Strato di Confusione.
 * Introduce non-linearità nel processo di cifratura.
 * @param x   Il mezzo blocco di dati (8 bit).
 * @param key La chiave di round corrente.
 * @return    Risultato trasformato.
 */
uint8_t f_function(uint8_t x, uint8_t key) {
    // L'uso della moltiplicazione per un numero primo (31) e dello shift massimizza l'avalanche effect
    return ((x * 31) + (key ^ 0x5A)) ^ (x << 3);
}

/**
 * Generatore di Indici Permutati (Feistel Network).
 * Trasforma un indice lineare (0, 1, 2...) in un indice pseudo-casuale unico.
 * @param input L'indice lineare originale (16 bit).
 * @param key   La chiave segreta per variare la sequenza.
 * @return      L'indice permutato (16 bit).
 */
uint16_t generate_permuted_index(uint16_t input, uint8_t key) {
    uint8_t parts[2];
    // Splitting dell'input a 16 bit in due blocchi da 8 bit (L e R)
    parts[0] = (input >> 8) & 0xFF;
    parts[1] = input & 0xFF;

    // Esecuzione di 8 round di Feistel.
    for (int i = 0; i < 8; i++) {
        uint8_t temp = parts[1];
        parts[1] = parts[0] ^ f_function(parts[1], key + i);
        parts[0] = temp;
    }

    // Ricombinazione dei due blocchi in un intero a 16 bit
    return ((uint16_t)parts[0] << 8) | parts[1];
}

/**
 * Configurazione Ambiente Console (Specifico per Windows).
 * Abilita l'interpretazione dei codici ANSI (colori, cursore) su cmd/powershell.
 */
void setup_console() {
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE) return;
    DWORD dwMode = 0;
    if (!GetConsoleMode(hOut, &dwMode)) return;
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
#endif
}

/**
 * Inizializzazione UI.
 * Pulisce l'area di lavoro, disegna la cornice e imposta lo sfondo nero.
 */
void init_screen() {
    printf("\033[?25l\033[0m"); // Nasconde il cursore e resetta gli attributi

    // Disegno Bordo Superiore
    printf("\033[%d;%dH+", START_Y - 1, START_X - 1);
    for(int i=0; i<WIDTH; i++) printf("-");
    printf("+");

    // Disegno Lati e Riempimento Sfondo (Black Fill)
    for(int y=0; y<HEIGHT; y++) {
        printf("\033[%d;%dH|", START_Y + y, START_X - 1); // Lato SX
        for(int x=0; x<WIDTH; x++) {
            printf("\033[%d;%dH\033[40m \033[0m", START_Y + y, START_X + x);
        }
        printf("\033[%d;%dH|", START_Y + y, START_X + WIDTH); // Lato DX
    }

    // Disegno Bordo Inferiore
    printf("\033[%d;%dH+", START_Y + HEIGHT, START_X - 1);
    for(int i=0; i<WIDTH; i++) printf("-");
    printf("+");
}

/**
 * Core Animation Loop.
 * Esegue il rendering dell'effetto di riempimento.
 */
void doom_fill_effect() {
    // Generazione chiave di sessione casuale per variare il pattern ad ogni avvio
    uint8_t secret_key = rand() % 256;
    int total_pixels = WIDTH * HEIGHT;

    for (uint32_t i = 0; i < 65536; i++) {

        // 1. Generazione Hash
        uint16_t hash = generate_permuted_index((uint16_t)i, secret_key);

        // 2. Spatial Decorrelation (Bit Scrambling)
        uint16_t scrambled_hash = (hash >> 8) | (hash << 8);

        // 3. Rejection Sampling (Campionamento di Reiezione)
        if (scrambled_hash < total_pixels) {

            // Mapping lineare inverso da 1D a 2D (X, Y)
            int x = scrambled_hash % WIDTH;
            int y = scrambled_hash / WIDTH;

            // Calcolo coordinate assolute terminale
            int screen_y = y + START_Y;
            int screen_x = x + START_X;

            // Rendering Pixel: Sposta cursore -> Sfondo Rosso -> Spazio
            printf("\033[%d;%dH\033[41m \033[0m", screen_y, screen_x);

            // Flush immediato dello stream di output per aggiornamento real-time
            fflush(stdout);

            // 4. Gestione Timing
            #ifdef _WIN32
                Sleep(15);
            #else
                usleep(15000);
            #endif
        }
    }

    printf("\033[%d;1H\033[?25h\n", START_Y + HEIGHT + 2);
}

int main(void) {
    srand(time(NULL));

    setup_console();

    // Pulizia preliminare della console
    #ifdef _WIN32
        system("cls");
    #else
        printf("\033[2J");
    #endif

    // Avvio pipeline grafica
    init_screen();
    doom_fill_effect();

    return 0;
}