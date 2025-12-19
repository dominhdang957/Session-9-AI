#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TOTAL_QUESTIONS 10
#define PLAY_QUESTIONS 5
#define MAX_NAME 50

/* ===================== STRUCT ===================== */

/* Struct luu cau hoi trac nghiem */
typedef struct {
    char question[200];
    char options[4][100];
    char correct; // A, B, C, D
} Question;

/* Struct luu diem nguoi choi */
typedef struct {
    char name[MAX_NAME];
    int score;
} Player;

/* ===================== NGAN HANG CAU HOI ===================== */

void initQuestions(Question q[]) {
    strcpy(q[0].question, "Ngon ngu lap trinh C duoc phat trien boi ai?");
    strcpy(q[0].options[0], "A. Dennis Ritchie");
    strcpy(q[0].options[1], "B. James Gosling");
    strcpy(q[0].options[2], "C. Bjarne Stroustrup");
    strcpy(q[0].options[3], "D. Guido van Rossum");
    q[0].correct = 'A';

    strcpy(q[1].question, "Kieu du lieu nao luu so thuc?");
    strcpy(q[1].options[0], "A. int");
    strcpy(q[1].options[1], "B. char");
    strcpy(q[1].options[2], "C. float");
    strcpy(q[1].options[3], "D. void");
    q[1].correct = 'C';

    strcpy(q[2].question, "Ham nao dung de in ra man hinh?");
    strcpy(q[2].options[0], "A. scanf");
    strcpy(q[2].options[1], "B. print");
    strcpy(q[2].options[2], "C. output");
    strcpy(q[2].options[3], "D. printf");
    q[2].correct = 'D';

    strcpy(q[3].question, "Toan tu nao dung de gan gia tri?");
    strcpy(q[3].options[0], "A. ==");
    strcpy(q[3].options[1], "B. =");
    strcpy(q[3].options[2], "C. +=");
    strcpy(q[3].options[3], "D. !=");
    q[3].correct = 'B';

    strcpy(q[4].question, "Ham main tra ve kieu du lieu gi?");
    strcpy(q[4].options[0], "A. void");
    strcpy(q[4].options[1], "B. char");
    strcpy(q[4].options[2], "C. int");
    strcpy(q[4].options[3], "D. float");
    q[4].correct = 'C';

    strcpy(q[5].question, "Thu vien dung cho ham rand()?");
    strcpy(q[5].options[0], "A. stdio.h");
    strcpy(q[5].options[1], "B. math.h");
    strcpy(q[5].options[2], "C. stdlib.h");
    strcpy(q[5].options[3], "D. string.h");
    q[5].correct = 'C';

    strcpy(q[6].question, "Cau lenh vong lap nao?");
    strcpy(q[6].options[0], "A. if");
    strcpy(q[6].options[1], "B. switch");
    strcpy(q[6].options[2], "C. for");
    strcpy(q[6].options[3], "D. break");
    q[6].correct = 'C';

    strcpy(q[7].question, "Toan tu AND logic la gi?");
    strcpy(q[7].options[0], "A. ||");
    strcpy(q[7].options[1], "B. &&");
    strcpy(q[7].options[2], "C. !");
    strcpy(q[7].options[3], "D. &");
    q[7].correct = 'B';

    strcpy(q[8].question, "File trong C duoc mo bang ham nao?");
    strcpy(q[8].options[0], "A. open");
    strcpy(q[8].options[1], "B. read");
    strcpy(q[8].options[2], "C. fopen");
    strcpy(q[8].options[3], "D. fileopen");
    q[8].correct = 'C';

    strcpy(q[9].question, "Lenh ket thuc chuong trinh?");
    strcpy(q[9].options[0], "A. stop");
    strcpy(q[9].options[1], "B. break");
    strcpy(q[9].options[2], "C. exit");
    strcpy(q[9].options[3], "D. return");
    q[9].correct = 'D';
}

/* ===================== RANDOM ===================== */

/* Sinh mang chi so ngau nhien */
void generateRandomIndexes(int arr[], int n) {
    for (int i = 0; i < n; i++)
        arr[i] = i;

    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

/* ===================== GAME ===================== */

int playGame(Question q[]) {
    int index[TOTAL_QUESTIONS];
    generateRandomIndexes(index, TOTAL_QUESTIONS);

    int score = 0;
    char answer;

    for (int i = 0; i < PLAY_QUESTIONS; i++) {
        Question cur = q[index[i]];

        printf("\nCau %d: %s\n", i + 1, cur.question);
        for (int j = 0; j < 4; j++) {
            printf("%s\n", cur.options[j]);
        }

        printf("Nhap dap an (A-D): ");
        scanf(" %c", &answer);

        if (answer == cur.correct || answer == cur.correct + 32) {
            score++;
        }
    }

    return score;
}

/* ===================== FILE ===================== */

void saveScore(char name[], int score) {
    FILE *f = fopen("ranking.txt", "a");
    if (f == NULL) {
        printf("Khong the mo file!\n");
        return;
    }

    fprintf(f, "%s %d\n", name, score);
    fclose(f);
}

void showRanking() {
    FILE *f = fopen("ranking.txt", "r");
    char line[100];
    char name[MAX_NAME];
    int score;

    printf("\n===== BANG XEP HANG =====\n");

    if (f == NULL) {
        printf("Chua co du lieu\n");
        return;
    }

    while (fgets(line, sizeof(line), f)) {
        if (sscanf(line, "%49[^0-9] %d", name, &score) == 2) {
            name[strcspn(name, "\n")] = '\0';
            printf("%s- %d diem\n", name, score);
        }
    }

    fclose(f);
}


/* ===================== MAIN ===================== */

int main() {
    Question questions[TOTAL_QUESTIONS];
    Player player;

    srand(time(NULL));
    initQuestions(questions);

    printf("Nhap ten nguoi choi: ");
    fgets(player.name, MAX_NAME, stdin);

    /* Xoa ky tu xuong dong */
    player.name[strcspn(player.name, "\n")] = '\0';

    player.score = playGame(questions);

    printf("\nTong diem cua ban: %d/%d\n", player.score, PLAY_QUESTIONS);

    saveScore(player.name, player.score);
    showRanking();

    return 0;
}

