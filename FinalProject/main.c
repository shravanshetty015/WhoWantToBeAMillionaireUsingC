#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <conio.h>
#include <windows.h>

// --- DIMENSIONS ---
// The logical game size remains 80x25
#define WIDTH 80
#define HEIGHT 25

// --- GAME SETTINGS ---
#define POOL_SIZE 50

// Color Codes
#define BLACK 0
#define BLUE 1
#define GREEN 2
#define CYAN 3
#define RED 4
#define MAGENTA 5
#define BROWN 6
#define LIGHTGRAY 7
#define DARKGRAY 8
#define LIGHTBLUE 9
#define LIGHTGREEN 10
#define LIGHTCYAN 11
#define LIGHTRED 12
#define LIGHTMAGENTA 13
#define YELLOW 14
#define WHITE 15

typedef struct {
    char question[256];
    char options[4][100];
    char answer; // 'A', 'B', 'C', or 'D'
} Question;

// --- GLOBAL VARS ---
Question pool[POOL_SIZE];
int shuffledIndices[POOL_SIZE];

/* ================= CONSOLE TOOLS ================= */

void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

// --- UPDATED GOTOXY FOR CENTERING ---
void gotoXY(int x, int y) {
    // 1. Get the actual console window dimensions
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    int consoleWidth = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    int consoleHeight = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;

    // 2. Calculate the offset to center the 80x25 game
    int offsetX = (consoleWidth > WIDTH) ? (consoleWidth - WIDTH) / 2 : 0;
    int offsetY = (consoleHeight > HEIGHT) ? (consoleHeight - HEIGHT) / 2 : 0;

    // 3. Apply offset to the desired coordinates
    COORD c;
    c.X = x + offsetX;
    c.Y = y + offsetY;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void hideCursor() {
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);
}

void clearScreen() {
    system("cls");
}

// Sets the console window to a slightly larger size so centering looks good
void setupConsole() {
    system("mode con: cols=100 lines=35");
}

// Draw a box using Extended ASCII
void drawBox(int x, int y, int w, int h, int color) {
    setColor(color);
    gotoXY(x, y); printf("%c", 201); // Top Left
    for(int i=0; i<w-2; i++) printf("%c", 205); // Horiz
    printf("%c", 187); // Top Right

    for(int i=1; i<h-1; i++) {
        gotoXY(x, y+i); printf("%c", 186); // Vert
        gotoXY(x+w-1, y+i); printf("%c", 186); // Vert
    }

    gotoXY(x, y+h-1); printf("%c", 200); // Bot Left
    for(int i=0; i<w-2; i++) printf("%c", 205); // Horiz
    printf("%c", 188); // Bot Right
    setColor(WHITE);
}

void printLine(int color) {
    setColor(color);
    gotoXY(3, 9); // Position line between question and options
    for(int i=0; i<74; i++) printf("%c", 196); // Thin horizontal line
    setColor(WHITE);
}

void printCentered(int y, char* text, int color) {
    int len = strlen(text);
    int x = (WIDTH - len) / 2;
    gotoXY(x, y);
    setColor(color);
    printf("%s", text);
}

/* ================= MUSIC EFFECTS ================= */

void playVictoryMusic() {
    Beep(523, 150); Beep(523, 150); Beep(523, 150);
    Beep(659, 400); Sleep(50);
    Beep(523, 150); Beep(659, 150); Beep(784, 800);
    Sleep(100); Beep(1046, 800);
}

void playGameOverMusic() {
    Beep(880, 400); Beep(830, 400);
    Beep(784, 400); Beep(740, 1000);
}

/* ================= ANIMATIONS ================= */

void showHappyAnimation() {
    clearScreen();
    for (int frame = 0; frame < 40; frame++) {
        for (int i = 0; i < 20; i++) {
            int x = rand() % WIDTH;
            int y = rand() % HEIGHT;
            int color = (rand() % 14) + 1;
            
            gotoXY(x, y);
            setColor(color);
            int shape = rand() % 4;
            if (shape == 0) printf("$");
            else if (shape == 1) printf("*");
            else if (shape == 2) printf("!");
            else printf(".");
        }
        int centerColor = (frame % 2 == 0) ? YELLOW : LIGHTGREEN;
        drawBox(20, 10, 40, 5, centerColor);
        printCentered(12, "!!! MILLIONAIRE !!!", centerColor);
        
        if (frame % 5 == 0) Beep(1000 + (frame * 50), 50);
        Sleep(50);
    }
    Sleep(500);
}

void showSadAnimation() {
    clearScreen(); 
    // Matrix Glitch
    for (int i = 0; i < 400; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        int rChar = 33 + (rand() % 200); 
        
        gotoXY(x, y);
        setColor(LIGHTRED);
        printf("%c", rChar);
        if (i % 10 == 0) Beep(1000 - i, 5); 
        Sleep(2);
    }
    Sleep(500);
    clearScreen(); 

    char block = 219; 
    for(int i = 0; i < 10; i++) {
        if(i % 2 == 0) Beep(800, 300); else Beep(500, 300);
        int color = (i % 2 == 0) ? RED : DARKGRAY; 
        
        setColor(color);
        gotoXY(30, 5);  printf("    %c%c%c%c%c%c%c    ", block,block,block,block,block,block,block);
        gotoXY(30, 6);  printf("  %c%c       %c%c  ", block,block,block,block);
        gotoXY(30, 7);  printf(" %c  O   O  %c ", block,block);
        gotoXY(30, 8);  printf(" %c    ^    %c ", block,block);
        gotoXY(30, 9);  printf("  %c%c \\___/ %c%c  ", block,block,block,block);
        gotoXY(30, 10); printf("    %c%c   %c%c    ", block,block,block,block);
        
        printCentered(14, "THE DREAM HAS ENDED...", color);
        printCentered(16, "DON'T LOOSE HOPE,TRY AGAIN SOON...", WHITE);
        Sleep(50);
    }
    Beep(200, 1000);
    Sleep(1000);
}

/* ================= DATA MANAGEMENT ================= */

void initQuestions() {
    // 1-15: Easy / Stage 1
    strcpy(pool[0].question, "What is the capital of India?"); memcpy(pool[0].options, (char[][100]){"Mumbai","Delhi","Kolkata","Chennai"}, 400); pool[0].answer='B';
    strcpy(pool[1].question, "What comes after Monday?"); memcpy(pool[1].options, (char[][100]){"Sunday","Tuesday","Friday","Saturday"}, 400); pool[1].answer='B';
    strcpy(pool[2].question, "Which animal barks?"); memcpy(pool[2].options, (char[][100]){"Cat","Dog","Fish","Cow"}, 400); pool[2].answer='B';
    strcpy(pool[3].question, "5 + 5 equals?"); memcpy(pool[3].options, (char[][100]){"10","20","30","40"}, 400); pool[3].answer='A';
    strcpy(pool[4].question, "Color of the sky?"); memcpy(pool[4].options, (char[][100]){"Green","Red","Blue","Yellow"}, 400); pool[4].answer='C';
    strcpy(pool[5].question, "Legs on a spider?"); memcpy(pool[5].options, (char[][100]){"6","8","4","10"}, 400); pool[5].answer='B';
    strcpy(pool[6].question, "Opposite of Cold?"); memcpy(pool[6].options, (char[][100]){"Hot","Ice","Snow","Rain"}, 400); pool[6].answer='A';
    strcpy(pool[7].question, "King of the Jungle?"); memcpy(pool[7].options, (char[][100]){"Lion","Tiger","Bear","Wolf"}, 400); pool[7].answer='A';
    strcpy(pool[8].question, "H2O is?"); memcpy(pool[8].options, (char[][100]){"Gold","Silver","Water","Gas"}, 400); pool[8].answer='C';
    strcpy(pool[9].question, "Shape of a ball?"); memcpy(pool[9].options, (char[][100]){"Square","Round","Triangle","Flat"}, 400); pool[9].answer='B';
    strcpy(pool[10].question, "3 squared is?"); memcpy(pool[10].options, (char[][100]){"6","9","3","12"}, 400); pool[10].answer='B';
    strcpy(pool[11].question, "Frozen water is?"); memcpy(pool[11].options, (char[][100]){"Ice","Steam","Fog","Rain"}, 400); pool[11].answer='A';
    strcpy(pool[12].question, "Closest star to Earth?"); memcpy(pool[12].options, (char[][100]){"Moon","Sun","Mars","Alpha"}, 400); pool[12].answer='B';
    strcpy(pool[13].question, "Vowels are A,E,I,O and?"); memcpy(pool[13].options, (char[][100]){"K","Z","U","P"}, 400); pool[13].answer='C';
    strcpy(pool[14].question, "How many days in a week?"); memcpy(pool[14].options, (char[][100]){"5","6","7","8"}, 400); pool[14].answer='C';

    // 16-35: Medium / Stage 2
    strcpy(pool[15].question, "Largest planet?"); memcpy(pool[15].options, (char[][100]){"Earth","Mars","Jupiter","Venus"}, 400); pool[15].answer='C';
    strcpy(pool[16].question, "Invented the bulb?"); memcpy(pool[16].options, (char[][100]){"Tesla","Edison","Newton","Bell"}, 400); pool[16].answer='B';
    strcpy(pool[17].question, "Currency of USA?"); memcpy(pool[17].options, (char[][100]){"Euro","Yen","Dollar","Pound"}, 400); pool[17].answer='C';
    strcpy(pool[18].question, "Sides in a triangle?"); memcpy(pool[18].options, (char[][100]){"3","4","5","6"}, 400); pool[18].answer='A';
    strcpy(pool[19].question, "Hardest natural substance?"); memcpy(pool[19].options, (char[][100]){"Gold","Iron","Diamond","Silver"}, 400); pool[19].answer='C';
    strcpy(pool[20].question, "Country of Pyramids?"); memcpy(pool[20].options, (char[][100]){"India","Egypt","China","USA"}, 400); pool[20].answer='B';
    strcpy(pool[21].question, "Language of computers?"); memcpy(pool[21].options, (char[][100]){"English","Binary","French","Math"}, 400); pool[21].answer='B';
    strcpy(pool[22].question, "Smallest continent?"); memcpy(pool[22].options, (char[][100]){"Asia","Europe","Australia","Africa"}, 400); pool[22].answer='C';
    strcpy(pool[23].question, "Boiling point of water?"); memcpy(pool[23].options, (char[][100]){"50C","100C","150C","200C"}, 400); pool[23].answer='B';
    strcpy(pool[24].question, "What is the CPU?"); memcpy(pool[24].options, (char[][100]){"Brain","Heart","Lungs","Eye"}, 400); pool[24].answer='A';
    strcpy(pool[25].question, "Capital of Japan?"); memcpy(pool[25].options, (char[][100]){"Beijing","Seoul","Tokyo","Bangkok"}, 400); pool[25].answer='C';
    strcpy(pool[26].question, "Fastest land animal?"); memcpy(pool[26].options, (char[][100]){"Lion","Horse","Cheetah","Leopard"}, 400); pool[26].answer='C';
    strcpy(pool[27].question, "Which is a gas?"); memcpy(pool[27].options, (char[][100]){"Iron","Gold","Oxygen","Zinc"}, 400); pool[27].answer='C';
    strcpy(pool[28].question, "Batman's city?"); memcpy(pool[28].options, (char[][100]){"Metropolis","Gotham","New York","Chicago"}, 400); pool[28].answer='B';
    strcpy(pool[29].question, "Titanic sank in which year?"); memcpy(pool[29].options, (char[][100]){"1912","1905","1920","1898"}, 400); pool[29].answer='A';
    strcpy(pool[30].question, "CEO of Facebook?"); memcpy(pool[30].options, (char[][100]){"Musk","Gates","Zuckerberg","Bezos"}, 400); pool[30].answer='C';
    strcpy(pool[31].question, "Primary color?"); memcpy(pool[31].options, (char[][100]){"Purple","Orange","Red","Pink"}, 400); pool[31].answer='C';
    strcpy(pool[32].question, "Symbol for Sodium?"); memcpy(pool[32].options, (char[][100]){"So","Na","Ni","S"}, 400); pool[32].answer='B';
    strcpy(pool[33].question, "Where is the Eiffel Tower?"); memcpy(pool[33].options, (char[][100]){"London","Berlin","Paris","Rome"}, 400); pool[33].answer='C';
    strcpy(pool[34].question, "How many teeth in adult?"); memcpy(pool[34].options, (char[][100]){"30","32","28","34"}, 400); pool[34].answer='B';

    // 35-50: Hard / Stage 3
    strcpy(pool[35].question, "First man on moon?"); memcpy(pool[35].options, (char[][100]){"Armstrong","Aldrin","Gagarin","Collins"}, 400); pool[35].answer='A';
    strcpy(pool[36].question, "Chemical symbol for Gold?"); memcpy(pool[36].options, (char[][100]){"Ag","Au","Fe","Pb"}, 400); pool[36].answer='B';
    strcpy(pool[37].question, "Wrote 'Macbeth'?"); memcpy(pool[37].options, (char[][100]){"Dickens","Austen","Shakespeare","Hemingway"}, 400); pool[37].answer='C';
    strcpy(pool[38].question, "Speed of light (km/s)?"); memcpy(pool[38].options, (char[][100]){"300,000","150,000","1,000","50,000"}, 400); pool[38].answer='A';
    strcpy(pool[39].question, "Capital of Australia?"); memcpy(pool[39].options, (char[][100]){"Sydney","Melbourne","Canberra","Perth"}, 400); pool[39].answer='C';
    strcpy(pool[40].question, "Smallest bone in body?"); memcpy(pool[40].options, (char[][100]){"Femur","Stapes","Tibia","Rib"}, 400); pool[40].answer='B';
    strcpy(pool[41].question, "Year WWII ended?"); memcpy(pool[41].options, (char[][100]){"1940","1945","1950","1939"}, 400); pool[41].answer='B';
    strcpy(pool[42].question, "Element with atomic #1?"); memcpy(pool[42].options, (char[][100]){"Helium","Oxygen","Hydrogen","Carbon"}, 400); pool[42].answer='C';
    strcpy(pool[43].question, "Painter of Starry Night?"); memcpy(pool[43].options, (char[][100]){"Picasso","Dali","Van Gogh","Monet"}, 400); pool[43].answer='C';
    strcpy(pool[44].question, "Founder of Microsoft?"); memcpy(pool[44].options, (char[][100]){"Jobs","Gates","Musk","Bezos"}, 400); pool[44].answer='B';
    strcpy(pool[45].question, "Longest river?"); memcpy(pool[45].options, (char[][100]){"Nile","Amazon","Yangtze","Mississipi"}, 400); pool[45].answer='A';
    strcpy(pool[46].question, "Who invented the Web?"); memcpy(pool[46].options, (char[][100]){"Berners-Lee","Gates","Cerf","Kahn"}, 400); pool[46].answer='A';
    strcpy(pool[47].question, "Study of fungi?"); memcpy(pool[47].options, (char[][100]){"Botany","Mycology","Virology","Zoology"}, 400); pool[47].answer='B';
    strcpy(pool[48].question, "Value of Pi (approx)?"); memcpy(pool[48].options, (char[][100]){"3.12","3.14","3.16","3.18"}, 400); pool[48].answer='B';
    strcpy(pool[49].question, "Largest ocean?"); memcpy(pool[49].options, (char[][100]){"Atlantic","Indian","Pacific","Arctic"}, 400); pool[49].answer='C';
}

void shufflePool() {
    srand(time(0));
    for (int i = 0; i < POOL_SIZE; i++) {
        shuffledIndices[i] = i;
    }
    for (int i = POOL_SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = shuffledIndices[i];
        shuffledIndices[i] = shuffledIndices[j];
        shuffledIndices[j] = temp;
    }
}

/* ================= UI SCREENS ================= */

void showIntro() {
    clearScreen();
    drawBox(2, 1, 76, 23, YELLOW); 

    gotoXY(25, 3); setColor(LIGHTCYAN); printf("WHO WANTS TO BE A MILLIONAIRE");
    gotoXY(32, 4); setColor(LIGHTGREEN); printf("ULTIMATE EDITION");

    gotoXY(20, 6); setColor(WHITE); printf("----------- GAME RULES -----------");
    gotoXY(6, 8); setColor(YELLOW); printf("1. OBJECTIVE:"); 
    setColor(WHITE); printf(" Answer 15 questions correctly to win $1,000,000.");
    gotoXY(6, 9); setColor(YELLOW); printf("2. TIMER:"); 
    setColor(LIGHTRED); printf(" 30 SECONDS"); 
    setColor(WHITE); printf(" per question. If time reaches 0, you lose!");

    gotoXY(6, 11); setColor(LIGHTMAGENTA); printf("--- STAGES & UNLOCKS ---");
    gotoXY(6, 13); setColor(CYAN); printf("STAGE 1 (Q1-Q5):"); 
    setColor(WHITE); printf(" Warm up. "); 
    setColor(GREEN); printf(" [1] Audience Poll"); setColor(LIGHTGRAY); printf(" is UNLOCKED.");
    gotoXY(6, 15); setColor(CYAN); printf("STAGE 2 (Q6-Q10):"); 
    setColor(WHITE); printf(" Gets tougher. "); 
    setColor(GREEN); printf(" [2] 50-50"); setColor(WHITE); printf(" & ");
    setColor(GREEN); printf("[4] Flip Question"); setColor(LIGHTGRAY); printf(" Unlock.");
    gotoXY(6, 17); setColor(CYAN); printf("STAGE 3 (Q11-Q15):"); 
    setColor(WHITE); printf(" The Final Stretch. ");
    setColor(GREEN); printf(" [3] Phone A Friend"); setColor(LIGHTGRAY); printf(" Unlocks.");

    gotoXY(6, 20); setColor(YELLOW); printf("CONTROLS:");
    setColor(WHITE); printf(" Press [A, B, C, D] for Answer. [1, 2, 3, 4] for Lifelines.");
    gotoXY(22, 22); setColor(YELLOW); printf("PRESS [ENTER] TO START YOUR JOURNEY...");
    
    while(getchar() != '\n'); 
}

void showStageClear(int newStage) {
    clearScreen();
    drawBox(10, 8, 60, 10, GREEN);
    Beep(523, 100); Beep(659, 100); Beep(784, 100); Beep(1046, 400); 
    
    gotoXY(20, 10); setColor(LIGHTGREEN); printf("*** CONGRATULATIONS! ***");
    gotoXY(18, 12); setColor(WHITE); 
    if(newStage == 2) printf("You Cleared Stage 1!");
    if(newStage == 3) printf("You Cleared Stage 2!");

    gotoXY(12, 14); setColor(YELLOW); 
    if(newStage == 2) printf("UNLOCKED: 50-50 AND FLIP THE QUESTION!");
    if(newStage == 3) printf("UNLOCKED: PHONE A FRIEND LIFELINE!");

    gotoXY(20, 16); setColor(LIGHTCYAN); printf("Press ENTER to continue...");
    while(getchar() != '\n');
}

// --- UPDATED SHOWCERTIFICATE TO USE GOTOXY INSTEAD OF NEWLINES ---
void showCertificate(char* name, int amount, int won) {
    clearScreen();
    
    // Draw Fancy Border manually using coordinates
    setColor(YELLOW);
    // Top Border
    gotoXY(0,0); for(int i=0; i<WIDTH; i++) printf("*");
    
    // Side Borders
    for(int i=1; i<HEIGHT-1; i++) {
        gotoXY(0, i); printf("*");
        gotoXY(WIDTH-1, i); printf("*");
    }
    
    // Bottom Border
    gotoXY(0, HEIGHT-1); for(int i=0; i<WIDTH; i++) printf("*");

    // Content
    printCentered(3, "OFFICIAL CERTIFICATE", LIGHTCYAN);
    printCentered(5, "WHO WANTS TO BE A MILLIONAIRE", LIGHTGREEN);
    printCentered(7, "Sponsored by Shravan", WHITE);
    printCentered(9, "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~", MAGENTA);
    
    printCentered(11, "This certifies that", WHITE);
    
    char nameBuf[100];
    sprintf(nameBuf, "- %s -", name);
    printCentered(13, nameBuf, LIGHTCYAN);
    
    if (won) {
        printCentered(15, "Has successfully won the Grand Prize:", WHITE);
        setColor(LIGHTGREEN);
    } else {
        printCentered(15, "Played bravely and won:", WHITE);
        setColor(LIGHTRED);
    }
    
    char moneyBuf[100];
    sprintf(moneyBuf, "$ %d", amount);
    printCentered(17, moneyBuf, YELLOW);

    printCentered(22, "Press any key to exit...", DARKGRAY);

    if (won) playVictoryMusic();
    else playGameOverMusic();

    _getch();
}

/* ================= LIFELINES ================= */

void do5050(Question q) {
    setColor(LIGHTMAGENTA);
    gotoXY(5, 18); printf(">>> 50-50 ACTIVATED: Removing two wrong answers...");
    Sleep(1500);
    // Clear options area
    for(int i=0; i<5; i++) { gotoXY(5, 10+i); printf("                                            "); }
    
    int shownWrong = 0;
    for (int i = 0; i < 4; i++) {
        char optChar = 'A' + i;
        if (optChar == q.answer) {
             gotoXY(8, 10 + i); setColor(WHITE); printf("%c) %s", optChar, q.options[i]);
        } else if (!shownWrong) {
             gotoXY(8, 10 + i); setColor(WHITE); printf("%c) %s", optChar, q.options[i]);
             shownWrong = 1;
        }
    }
}

void doAudience() {
    setColor(LIGHTMAGENTA);
    gotoXY(5, 18); printf(">>> AUDIENCE VOTING...");
    Sleep(1000);
    drawBox(50, 8, 25, 8, MAGENTA);
    gotoXY(52, 9);  setColor(WHITE); printf("AUDIENCE POLL:");
    gotoXY(52, 11); setColor(CYAN);  printf("A: |||||| 30%%");
    gotoXY(52, 12); setColor(CYAN);  printf("B: |||||  25%%");
    gotoXY(52, 13); setColor(CYAN);  printf("C: ||||   20%%");
    gotoXY(52, 14); setColor(CYAN);  printf("D: |||||  25%%");
}

void doPhone(char correct) {
    setColor(LIGHTMAGENTA);
    gotoXY(5, 18); printf(">>> CALLING FRIEND...");
    Beep(400, 200); Sleep(200); Beep(400, 200);
    Sleep(1000);
    setColor(YELLOW);
    gotoXY(5, 19); printf("Friend: \"I'm pretty sure it's %c!\"", correct);
}

void doFlip(Question *currentQ, int *poolIndex) {
    setColor(LIGHTMAGENTA);
    gotoXY(5, 18); printf(">>> FLIPPING QUESTION... Fetching new data...");
    Beep(1000, 100); Beep(1200, 100); Beep(1400, 300); // Magic Sound
    Sleep(1000);

    // Get new question from spare pile
    *currentQ = pool[shuffledIndices[*poolIndex]]; 
    (*poolIndex)++; 

    // Clear Old Text
    gotoXY(4, 7); printf("                                                                ");
    // Clear Old Options
    for(int i=0; i<4; i++) {
        gotoXY(8, 10+i); printf("                            ");
    }

    // Print New Question
    setColor(WHITE);
    gotoXY(4, 7); printf("%s", currentQ->question);

    // Print New Options
    for(int i=0; i<4; i++) {
        gotoXY(8, 10+i); setColor(LIGHTGRAY); 
        printf("%c) %s", 'A'+i, currentQ->options[i]);
    }
    
    // Clear message
    setColor(DARKGRAY);
    gotoXY(5, 18); printf("                                 ");
}

/* ================= MAIN ENGINE ================= */

int main() {
    SetConsoleTitle("Who Wants To Be A Millionaire - Ultimate Edition");
    setupConsole(); // Set screen size larger than game size
    hideCursor();
    initQuestions();

    char name[50];
    int prizeMoney[] = {100,200,300,500,1000, 2000,4000,8000,16000,32000, 64000,125000,250000,500000,1000000};
    
    clearScreen();
    drawBox(10, 10, 60, 5, GREEN);
    gotoXY(15, 12); printf("ENTER YOUR NAME: ");
    setColor(YELLOW);
    fgets(name, 50, stdin);
    name[strcspn(name, "\n")] = 0;

    showIntro();
    shufflePool();

    // Lifelines: Audience, 50-50, Phone, Flip
    int lifelines[] = {1, 1, 1, 1}; 
    int round = 0; 
    int currentWon = 0;
    int spareQuestionIndex = 15; 
    int wonGame = 0; // 0=Lost, 1=Won

    // GAME LOOP
    for (round = 0; round < 15; round++) {
        
        if (round == 5) showStageClear(2); 
        if (round == 10) showStageClear(3);

        clearScreen();
        
        int stage = 1;
        if(round >= 5) stage = 2;
        if(round >= 10) stage = 3;

        Question curr = pool[shuffledIndices[round]];
        
        // Header
        drawBox(0, 0, WIDTH, 4, BLUE);
        gotoXY(2, 1); setColor(YELLOW); printf("PLAYER: %s", name);
        gotoXY(2, 2); setColor(CYAN);   printf("STAGE: %d", stage);
        gotoXY(WIDTH/2 - 5, 1); setColor(LIGHTMAGENTA); printf("QUESTION");
        gotoXY(WIDTH/2 - 2, 2); setColor(WHITE); printf("%d/15", round+1);
        gotoXY(WIDTH - 20, 1); setColor(GREEN); printf("CURRENT PRIZE");
        gotoXY(WIDTH - 18, 2); setColor(YELLOW); printf("$%d", prizeMoney[round]);

        // Question Box
        drawBox(2, 5, 76, 12, WHITE); 
        gotoXY(4, 7); setColor(WHITE); printf("%s", curr.question);
        printLine(DARKGRAY);

        // Options
        for(int i=0; i<4; i++) {
            gotoXY(8, 10+i); setColor(LIGHTGRAY); 
            printf("%c) %s", 'A'+i, curr.options[i]);
        }

        // Lifeline Bar
        drawBox(2, 18, 76, 5, DARKGRAY);
        gotoXY(4, 20); setColor(WHITE); printf("LIFELINES [Press 1-4]:");
        
        gotoXY(4, 21);
        if(stage >= 1) {
            if(lifelines[0]) { setColor(GREEN); printf("[1] Audience"); } 
            else { setColor(RED); printf("[1] USED    "); }
        } else { setColor(DARKGRAY); printf("            "); }

        gotoXY(20, 21);
        if(stage >= 2) {
            if(lifelines[1]) { setColor(GREEN); printf("[2] 50-50"); } 
            else { setColor(RED); printf("[2] USED "); }
        } else { setColor(DARKGRAY); printf("LOCKED   "); }

        gotoXY(35, 21);
        if(stage >= 3) {
            if(lifelines[2]) { setColor(GREEN); printf("[3] Phone"); } 
            else { setColor(RED); printf("[3] USED "); }
        } else { setColor(DARKGRAY); printf("LOCKED   "); }

        gotoXY(50, 21);
        if(stage >= 2) {
            if(lifelines[3]) { setColor(GREEN); printf("[4] FLIP"); } 
            else { setColor(RED); printf("[4] USED"); }
        } else { setColor(DARKGRAY); printf("LOCKED  "); }

        // --- TIMER & INPUT LOOP ---
        int timer = 30; 
        int answered = 0;
        char choice = 0;

        drawBox(60, 6, 15, 3, RED); 

        while (timer > 0 && !answered) {
            gotoXY(62, 7); 
            if(timer < 10) setColor(LIGHTRED); else setColor(WHITE);
            printf("TIME: 00:%02d", timer);
            gotoXY(35, 20); setColor(YELLOW); printf("YOUR ANSWER: ");

            // Timer Sound Logic
            if(timer <= 10) Beep(800, 50); // Panic
            else Beep(600, 50); // Normal

            for(int k=0; k<10; k++) {
                if (_kbhit()) {
                    char ch = toupper(_getch());
                    if (ch == '1' && stage >= 1 && lifelines[0]) {
                        lifelines[0] = 0; doAudience();
                    }
                    else if (ch == '2' && stage >= 2 && lifelines[1]) {
                        lifelines[1] = 0; do5050(curr);
                    }
                    else if (ch == '3' && stage >= 3 && lifelines[2]) {
                        lifelines[2] = 0; doPhone(curr.answer);
                    }
                    else if (ch == '4' && stage >= 2 && lifelines[3]) {
                        lifelines[3] = 0; 
                        doFlip(&curr, &spareQuestionIndex);
                        timer = 30; 
                    }
                    else if (ch >= 'A' && ch <= 'D') {
                        choice = ch; answered = 1; printf("%c", ch);
                        break;
                    }
                }
                Sleep(95); 
            }
            if(answered) break;
            timer--;
        }

        gotoXY(5, 20); 
        if (!answered) {
            setColor(RED);
            printf("\n\n   TIME'S UP! GAME OVER.");
            Sleep(2000); // Wait for user to read msg
            wonGame = 0;
            goto end_game;
        }

        if (choice == curr.answer) {
            setColor(LIGHTGREEN);
            gotoXY(35, 20); printf("YOUR ANSWER: %c - CORRECT!", choice);
            Beep(1000, 100); Beep(1500, 200);
            currentWon = prizeMoney[round];
            Sleep(1500);
        } else {
            setColor(RED);
            gotoXY(35, 20); printf("YOUR ANSWER: %c - WRONG! (%c)", choice, curr.answer);
            Sleep(2000); // Wait for user to read msg
            wonGame = 0;
            goto end_game; 
        }
    }

    // If loop finishes successfully
    wonGame = 1;

end_game:
    // --- SHOW ANIMATION BEFORE CERTIFICATE ---
    if (wonGame) {
        showHappyAnimation();
    } else {
        showSadAnimation();
    }
    
    showCertificate(name, currentWon, wonGame);
    return 0;
}