
#include <stdio.h>
#include <string.h>
#include <windows.h>

char *lyrics[] = {
    "ki nasha akhiyon me jayada ha sharab se",
    "akhiyon me jayada ha sharab se.",
    "aur jalwe kamal laajawab se,",
    "maine suna ha woh aaye ha punjab se.",
    "Guzarisho pe gor kijiye,"
};

float delays[] = {0.5, 0.7, 0.6, 0.8, 0.5};

void type_line(char *line) {
    for (int i = 0; i < strlen(line); i++) {
        printf("%c", line[i]);
        fflush(stdout);
        Sleep(50);
    }
}

int main() {

    printf("\n");

    Sleep(2000);

    int total = sizeof(lyrics) / sizeof(lyrics[0]);

    for (int i = 0; i < total; i++) {

        type_line(lyrics[i]);

        Sleep((DWORD)(delays[i] * 1000));

        printf("\n");
    }

    return 0;
}
