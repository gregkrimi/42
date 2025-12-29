#include <stdio.h>
#include <string.h>

int main(void)
{
    char buffer[8];

    printf("Entre ton nom : ");
  	fgets(buffer, sizeof(buffer), stdin);


    printf("Bonjour %s\n", buffer);
    return 0;
}
