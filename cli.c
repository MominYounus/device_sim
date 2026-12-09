#include <stdio.h>
#include <string.h>
#define SIZE 30
#define HELP "help"
#define ADD_DEVICE "add_device"
#define QUIT "quit"

int main()
{
        char arg[SIZE] = " ";

        printf("$: ");
        if (!fgets(arg, SIZE, stdin)) {
                printf("arg left empty\n");
                printf("NOT ALLOWED\n");
                return -1;
        }
        arg[strcspn(arg, "\n")] = '\0';

        while (strcmp(arg, QUIT) != 0) {
                if (strcmp(arg, HELP) == 0) {
                        printf("add_device: Adds New Device\n");
                        printf("help: For Heplp\n");
                        printf("quit: Quit From CLI\n");        
                }
                else if (strcmp(arg, ADD_DEVICE) == 0) {
                        printf("DONE...\n");
                }

                printf("$: ");
                if (!fgets(arg, SIZE, stdin)) {
                        printf("arg left empty\n");
                        printf("NOT ALLOWED\n");
                        return -1;
                }
                arg[strcspn(arg, "\n")] = '\0';
        }
        
        printf("Exited From CLI...\n");

        return 0;
}
