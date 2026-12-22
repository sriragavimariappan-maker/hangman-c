/* Hangman Word Game using Strings and Arrays - 26GE005 Mini Project */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

int main(void)
{
    char words[5][10] = {"apple", "table", "chair", "mango", "river"};
    char word[10];        /* secret word */
    char shown[10];       /* word with _ for hidden letters */
    char used[27] = "";   /* letters already guessed */
    char input[20];
    char ch;
    int lives = 6, len, left, found, i, usedCount = 0;

    srand(time(NULL));
    strcpy(word, words[rand() % 5]);   /* pick a random word */
    len = strlen(word);
    left = len;                        /* letters still hidden */
    for (i = 0; i < len; i++)
        shown[i] = '_';
    shown[len] = '\0';

    printf("===== HANGMAN =====\n");
    printf("Guess the word. You have %d lives.\n", lives);

    while (lives > 0 && left > 0) {
        printf("\nWord: ");
        for (i = 0; i < len; i++)
            printf("%c ", shown[i]);
        printf("\nUsed letters: %s", used);
        printf("\nLives left: %d", lives);
        printf("\nEnter a letter: ");

        if (scanf("%19s", input) != 1)
            return 0;
        ch = tolower(input[0]);

        if (strlen(input) != 1 || !isalpha(ch)) {
            printf("Enter one letter only.\n");
            continue;
        }
        if (strchr(used, ch) != NULL) {
            printf("You already guessed '%c'.\n", ch);
            continue;
        }
        used[usedCount++] = ch;
        used[usedCount] = '\0';

        found = 0;
        for (i = 0; i < len; i++) {
            if (word[i] == ch) {
                shown[i] = ch;     /* reveal the letter */
                left--;
                found = 1;
            }
        }
        if (found)
            printf("Correct!\n");
        else {
            lives--;
            printf("Wrong!\n");
        }
    }

    if (left == 0)
        printf("\nYou won! The word is %s.\n", word);
    else
        printf("\nGame over! The word was %s.\n", word);
    return 0;
}
