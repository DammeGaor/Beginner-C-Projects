#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>
#include <curl/curl.h>
#include <stdbool.h>
#include <ctype.h>
#include <time.h>

#define MAX_LEN 64

// Struct to store the response data
struct MemoryStruct {
    char *memory;
    size_t size;
};

// Callback function to write received data into memory
static size_t WriteMemoryCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    struct MemoryStruct *mem = (struct MemoryStruct *)userp;

    char *ptr = realloc(mem->memory, mem->size + realsize + 1);
    if (!ptr) {
        printf("Not enough memory (realloc returned NULL)\n");
        return 0;
    }

    mem->memory = ptr;
    memcpy(&(mem->memory[mem->size]), contents, realsize);
    mem->size += realsize;
    mem->memory[mem->size] = 0;

    return realsize;
}

// Pulls the model's text out of Gemini's JSON reply and keeps only the letters.
// The reply looks like: {"candidates":[{"content":{"parts":[{"text": "Elephant\n"}], ...
static int extract_word(const char *json, char *out, size_t out_size) {
    const char *p = strstr(json, "\"text\"");
    if (!p) return -1;
    p = strchr(p, ':');          // skip to the colon after "text"
    if (!p) return -1;
    p = strchr(p, '"');          // opening quote of the value
    if (!p) return -1;
    p++;                         // first character of the word

    size_t n = 0;
    while (isalpha((unsigned char)*p) && n < out_size - 1) {
        out[n++] = (char)toupper((unsigned char)*p);
        p++;
    }
    out[n] = '\0';
    return (n >= 4) ? 0 : -1;    // reject empty or tiny replies
}

void tab(int num){
    for (int i = 0; i < num; i++){printf("\t");}
}

void hangman(int iteration){
    char *asciiArt[] = {
        "88                                                                                      ",
        "88                                                                                      ",
        "88                                                                                      ",
        "88,dPPYba,  ,adPPYYba, 8b,dPPYba,   ,adPPYb,d8 88,dPYba,,adPYba,  ,adPPYYba, 8b,dPPYba, ",
        "88P'    \"8a \"\"     `Y8 88P'   `\"8a a8\"    `Y88 88P'   \"88\"    \"8a \"\"     `Y8 88P'   `\"8a",
        "88       88 ,adPPPPP88 88       88 8b       88 88      88      88 ,adPPPPP88 88       88",
        "88       88 88,    ,88 88       88 \"8a,   ,d88 88      88      88 88,    ,88 88       88",
        "88       88 `\"8bbdP\"Y8 88       88  `\"YbbdP\"Y8 88      88      88 `\"8bbdP\"Y8 88       88",
        "                                    aa,    ,88                                          ",
        "                                     \"Y8bbdP\"                                            ",
    };
    for (int i = 0; i < iteration; i++){
        printf("\033[0;31m%s\033[0m\n", asciiArt[i]);
    }
}

void load_env(const char *filename){
    // proper file handling
    FILE *file = fopen(filename, "r");
    if (!file){
        perror("Could not open .env file");
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        // Skip empty lines and comments
        if (line[0] == '#' || line[0] == '\n' || line[0] == '\r') {
            continue;
        }
        // Remove trailing newline characters
        line[strcspn(line, "\r\n")] = 0;
        // Split at the first '='
        char *delimiter = strchr(line, '=');
        if (delimiter != NULL) {
            *delimiter = '\0'; // Split string into key and value
            char *key = line;
            char *value = delimiter + 1;
            // Set environment variable for the current process
            _putenv_s(key, value); 
        }
    }
    fclose(file);
}

int main(void){
    // clears the terminal
    system("cls");
    load_env(".env");

    char word[MAX_LEN] = "HANGMAN";   // fallback word if the API fails
    char *wordIndex = word;
    srand((unsigned)time(NULL));

    const char *api = getenv("GEMINI_API");
    if (!api){
        fprintf(stderr, "Warning: GEMINI_API is not set. Using the fallback word.\n");
    }
    
    struct MemoryStruct chunk;
    chunk.memory = malloc(1);
    if (!chunk.memory) return 1;
    chunk.memory[0] = '\0';
    chunk.size = 0;

    CURL *curl;
    // variable 'result' to determine status
    CURLcode result = curl_global_init(CURL_GLOBAL_ALL);
    // safety check if CURL was able to initialize properly
    if (result != CURLE_OK){
        return (int)result; 
    }

    // initializing curl handle
    curl = curl_easy_init();
    if (curl && api) {
        // 1. Set the Gemini REST endpoint
        const char *url = "https://generativelanguage.googleapis.com/v1beta/models/gemini-flash-latest:generateContent";
        curl_easy_setopt(curl, CURLOPT_URL, url);

        // 2. Set HTTP Headers (Content-Type and API Key)
        struct curl_slist *headers = NULL;
        headers = curl_slist_append(headers, "Content-Type: application/json");

        char api_key_header[256];
        snprintf(api_key_header, sizeof(api_key_header), "x-goog-api-key: %s", api);
        headers = curl_slist_append(headers, api_key_header);

        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

        // 3. Set the JSON payload
        // pick a random theme so the model doesn't keep returning the same few words
        // (each API request is independent: it has no memory of earlier words)
        const char *themes[] = {"an animal", "a food", "a country", "a sport",
                                "a household object", "a profession",
                                "a musical instrument", "a body of water"};
        char json_payload[512];
        snprintf(json_payload, sizeof(json_payload),
            "{\"contents\": [{\"parts\": [{\"text\": \"Give 1 English word for a hangman game "
            "on the theme: %s. It must be 5 to 10 letters, one word, with no spaces, hyphens "
            "or punctuation. Reply with only the word.\"}]}]}",
            themes[rand() % 8]);
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, json_payload);

        // 4. Set response callback
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteMemoryCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&chunk);

        // 5. Perform the request
        result = curl_easy_perform(curl);

        if (result != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(result));
        } else {
            long status = 0;
            char candidate[MAX_LEN];
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status);
            if (status == 200 && extract_word(chunk.memory, candidate, sizeof(candidate)) == 0) {
                strcpy(word, candidate);
            } else {
                fprintf(stderr, "No usable word from the API (HTTP %ld).\nBody: %s\n", status, chunk.memory);
                fprintf(stderr, "No usable word from the API (HTTP %ld). Using the fallback word.\n", status);
            }
        }

        // Cleanup
        curl_slist_free_all(headers);
        curl_easy_cleanup(curl);
    }
    free(chunk.memory);
    curl_global_cleanup();

    //      GAME TERMINAL INTERFACE
    printf("========================================================================================\n");
    printf("|                                                                                      |\n");
    printf("|                                   WELCOME TO HANGMAN!                                |\n");
    printf("|                                                                                      |\n");
    printf("|                                                                                      |\n");
    printf("|                                                                                      |\n");
    printf("========================================================================================\n");
    printf("\r\033[3A\033[25C");
    printf("Please wait while we generate your word ");
    fflush(stdout);
    for (int i = 0; i < 3; i++){
        Sleep(1000);
        printf(". ");
        fflush(stdout);
    }
    Sleep(1000);
    printf("\r\033[20C");
    printf("\t      Game is ready. Start guessing!          ");
    printf("\n\n\n");
    
    // sscan and fgets helpers
    char garbage;
    char buffer[MAX_LEN];

    // tracking variables
    int strike = 0;
    int lives = 10;
    char choice;

    // primary arrays and pointers
    //char word[] = "PENELOPE";               
    //char *wordIndex = word;                 
    char guessed[MAX_LEN];
    
    // utility
    int len = (int)strlen(wordIndex);
    memset(guessed, '_', len);          // every letter starts hidden
    guessed[len] = '\0';

    while (lives != 0){

        // prints the hangman as soon as there is a strike
        if (strike != 0){
            hangman(strike);
        }

        // prints the current lives
        printf("Lives: ");
        for (int i = 0; i < lives; i++){          
            printf("* ");
        }
        printf("\n");

        // shows the current status of guessing
        printf("Your word is: ");
        for (int i = 0; i < len; i++){
            if (guessed[i] == wordIndex[i]){         
                printf("%c ", guessed[i]);
            } else printf("_ ");
        }
        printf("\n");

        // prompts the user to make a choice
        printf("Type a letter: ");
        // checks if the character is valid/correct
        if (fgets(buffer, sizeof(buffer), stdin) != NULL){      
            // always wipe the previous screen, even for invalid input
            for (int i = 0; i < 3 + strike; i++){
                printf("\x1b[1F\x1b[J");
            }
            printf("\x1b[J");

            // exactly one letter is valid (sscanf returns 1); extra characters are rejected
            if (sscanf(buffer, " %c %c", &choice, &garbage) == 1 && isalpha((unsigned char)choice)){
                choice = (char)toupper((unsigned char)choice);
                
                // if the character matches, the status of the word is updated
                bool valid = 0;
                for (int i = 0; i < len; i++){
                    if (wordIndex[i] == choice){
                        guessed[i] = choice;                
                        valid = 1; // flag if the character was valid
                    }
                }

                // if invalid, MINUS one to lives
                if (valid != 1){
                    lives -= 1;                     
                    strike += 1;
                }
            }    
        } else {
            break;   // input closed (EOF): stop instead of looping forever
        }
        // game winning scenario
        if (strcmp(guessed, wordIndex) == 0){
            printf("Game won! The word was %s\n", wordIndex);
            return 0;
        }
        // game lose if lives reaches 0
        if (lives == 0){
            hangman(strike);
            printf("Game over! The word was %s\n", wordIndex);
            return 0;
        }
    }
    printf("\n");

}