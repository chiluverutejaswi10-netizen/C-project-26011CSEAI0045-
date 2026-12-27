#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_RECORDS 50
#define USERNAME_SIZE 30
#define PASSWORD_SIZE 40

typedef struct {
    char username[USERNAME_SIZE];
    char password[PASSWORD_SIZE];
    int score;
    char strength[15];
} PasswordCheck;

/* Reads one line safely, removes the newline, and rejects overlong input. */
int readLine(const char *prompt, char *buffer, size_t size) {
    int ch;
    size_t len;

    printf("%s", prompt);

    if (fgets(buffer, (int)size, stdin) == NULL) {
        return 0;
    }

    len = strlen(buffer);

    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
        return 1;
    }

    /* If the line did not fit, check whether more input remains. */
    ch = getchar();
    if (ch == '\n' || ch == EOF) {
        return 1;  /* Exactly fits, or input ended. */
    }

    while (ch != '\n' && ch != EOF) {
        ch = getchar(); /* Discard the rest of the overlong line. */
    }

    printf("Input is too long. Please try again.\n");
    return -1;
}

void evaluatePassword(PasswordCheck *entry) {
    int hasUpper = 0;
    int hasLower = 0;
    int hasDigit = 0;
    int hasSpecial = 0;
    size_t i;
    size_t length = strlen(entry->password);

    entry->score = 0;

    if (length >= 8) {
        entry->score++;
    }

    for (i = 0; i < length; i++) {
        unsigned char ch = (unsigned char)entry->password[i];

        if (isupper(ch)) {
            hasUpper = 1;
        } else if (islower(ch)) {
            hasLower = 1;
        } else if (isdigit(ch)) {
            hasDigit = 1;
        } else if (ispunct(ch)) {
            hasSpecial = 1;
        }
    }

    entry->score += hasUpper + hasLower + hasDigit + hasSpecial;

    if (entry->score <= 2) {
        strcpy(entry->strength, "Weak");
    } else if (entry->score <= 4) {
        strcpy(entry->strength, "Medium");
    } else {
        strcpy(entry->strength, "Strong");
    }

    printf("\n--- Password Evaluation ---\n");
    printf("Length at least 8:       %s\n", length >= 8 ? "Passed" : "Missed");
    printf("Uppercase letter:        %s\n", hasUpper ? "Passed" : "Missed");
    printf("Lowercase letter:        %s\n", hasLower ? "Passed" : "Missed");
    printf("Digit:                   %s\n", hasDigit ? "Passed" : "Missed");
    printf("Special character:       %s\n", hasSpecial ? "Passed" : "Missed");

    printf("\nRules missed:\n");
    if (length < 8) {
        printf("- Password must contain at least 8 characters.\n");
    }
    if (!hasUpper) {
        printf("- Add an uppercase letter (A-Z).\n");
    }
    if (!hasLower) {
        printf("- Add a lowercase letter (a-z).\n");
    }
    if (!hasDigit) {
        printf("- Add a digit (0-9).\n");
    }
    if (!hasSpecial) {
        printf("- Add a special character such as !, @, or #.\n");
    }

    printf("\nScore: %d/5\n", entry->score);
    printf("Strength: %s\n", entry->strength);
}

int main(void) {
    PasswordCheck records[MAX_RECORDS];
    int count = 0;
    char choice;

    printf("====================================\n");
    printf("     SIMPLE PASSWORD STRENGTH       \n");
    printf("             EVALUATOR              \n");
    printf("====================================\n");

    do {
        int status;

        if (count >= MAX_RECORDS) {
            printf("\nMaximum number of records reached.\n");
            break;
        }

        printf("\nEnter details for evaluation %d\n", count + 1);

        do {
            status = readLine("Enter username (maximum 29 characters): ",
                              records[count].username, USERNAME_SIZE);
        } while (status == -1);

        if (status == 0) {
            break;
        }

        if (records[count].username[0] == '\0') {
            printf("Username cannot be empty. Please try again.\n");
            continue;
        }

        do {
            status = readLine("Enter password (maximum 39 characters): ",
                              records[count].password, PASSWORD_SIZE);
        } while (status == -1);

        if (status == 0) {
            break;
        }

        if (records[count].password[0] == '\0') {
            printf("Password cannot be empty. Please try again.\n");
            continue;
        }

        evaluatePassword(&records[count]);
        count++;

        if (count >= MAX_RECORDS) {
            printf("\nMaximum number of records reached.\n");
            break;
        }

        printf("\nDo you want to evaluate another password? (y/n): ");
        if (scanf(" %c", &choice) != 1) {
            break;
        }

        /* Remove remaining characters from the choice line. */
        while ((status = getchar()) != '\n' && status != EOF) {
            /* discard */
        }

    } while (choice == 'y' || choice == 'Y');

    printf("\n========== EVALUATION SUMMARY ==========\n");
    if (count == 0) {
        printf("No password evaluations were stored.\n");
    } else {
        int i;
        printf("%-20s %-10s %-10s\n", "Username", "Score", "Strength");
        printf("----------------------------------------\n");

        for (i = 0; i < count; i++) {
            printf("%-20s %-10d %-10s\n",
                   records[i].username,
                   records[i].score,
                   records[i].strength);
        }
    }

    printf("\nTotal evaluations: %d\n", count);
    printf("Thank you for using the Password Strength Evaluator!\n");

    return 0;
}
