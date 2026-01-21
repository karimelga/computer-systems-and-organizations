#include <stdio.h>
#include <string.h>

int main() {
    char string1[11];
    char string2[11];
    printf("Enter First String: ");
    scanf("%s", string1);
    printf("Enter Second String: ");
    scanf("%s", string2);
    strcat(string1,string2);
    printf("%s\n", string1);
    return 0;
}
