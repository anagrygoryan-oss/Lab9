#include <stdio.h>
#include <string.h>
#include <ctype.h>

int is_pure_latin(const char *word);
int is_number(const char *word);

int main() {
    char str[512] = "";
    int choice;
    
    do {
        printf("\n--- МЕНЮ ---\n");
        printf("1. Введіть текст\n");
        printf("2. Підрахувати кількість чисел у тексті\n");
        printf("3. Вивести слова, що складаються тільки з латинських літер\n");
        printf("0. Вийти з програми\n");
        printf("Ваш вибір: ");
        
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n') {
                continue;
            }
        }
        
        while (getchar() != '\n');
        
        switch (choice) {
            case 1:
                printf("Введіть текст: ");
                fgets(str, sizeof(str), stdin);
                str[strcspn(str, "\n")] = '\0';
                printf("Рядок збережено.\n");
                break;
                
            case 2:
                if (strlen(str) == 0) {
                    printf("Помилка: Спочатку введіть текст у (пункті 1).\n");
                } else {
                    char temp[512];
                    int number_count = 0;
                    strcpy(temp, str);
                    
                    char *token = strtok(temp, " ,.!?\t");
                    while (token != NULL) {
                        if (is_number(token)) {
                            number_count++;
                        }
                        token = strtok(NULL, " ,.!?\t");
                    }
                    printf("Кількість чисел у тексті: %d\n", number_count);
                }
                break;
                
            case 3:
                if (strlen(str) == 0) {
                    printf("Помилка: Текст порожній!\n");
                } else {
                    char temp[512];
                    strcpy(temp, str);
                    
                    printf("Слова, що складаються тільки з латинських літер:\n");
                    char *token = strtok(temp, " ,.!?\t");
                    int found = 0;
                    
                    while (token != NULL) {
                        if (is_pure_latin(token)) {
                            printf("%s ", token);
                            found = 1;
                        }
                        token = strtok(NULL, " ,.!?\t");
                    }
                    if (!found) {
                        printf("(таких слів не знайдено)");
                    }
                    printf("\n");
                }
                break;
                
            case 0:
                printf("Завершення роботи\n");
                break;
                
            default:
                printf("Невірний вибір, спробуйте ще раз.\n");
        }
    } while (choice != 0);
    
    return 0;
}

// Функція перевіряє, чи є слово числом (складається тільки з цифр)
int is_number(const char *word) {
    if (strlen(word) == 0) return 0;
    
    for (int i = 0; word[i] != '\0'; i++) {
        if (!isdigit((unsigned char)word[i])) {
            return 0; // Якщо знайшли хоч один не цифровий символ
        }
    }
    return 1; // Слово є чистим числом
}

// Функція перевіряє, чи складається слово ТІЛЬКИ з латинських літер
int is_pure_latin(const char *word) {
    if (strlen(word) == 0) return 0;
    
    for (int i = 0; word[i] != '\0'; i++) {
        char ch = word[i];
        // Перевіряємо, чи входить символ у межі англійського алфавіту
        if (!((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z'))) {
            return 0; // Знайдено символ, який не є латиницею
        }
    }
    return 1; // Усі літери латинські
}