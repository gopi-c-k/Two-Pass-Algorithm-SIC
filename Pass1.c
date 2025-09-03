
// Author: Gopi C K

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
void read(FILE *, FILE *, FILE *);
void write(FILE *);
int search(char[]);
int main()
{
    FILE *f1, *f2, *f3;
    f1 = fopen("tempCode.txt", "w");
    f2 = fopen("symTable.txt", "w");
    write(f1); // write input into tempCode.txt

    f1 = fopen("tempCode.txt", "r");
    f3 = fopen("intermediate.txt", "w");
    read(f1, f2, f3);
    fclose(f1);
    fclose(f2);
    printf("Symbol Table Generated Successfully and written in symTable.txt and intermediate file created\n");
}

void write(FILE *f1)
{
    printf("Enter the SIC Assembly code\n");
    char c;
    while ((c = getchar()) != EOF)
        fputc(c, f1);
    fclose(f1);
}

void read(FILE *f1, FILE *f2, FILE *f3)
{
    char line[256];
    int start = 0;
    int locCtr = 0x0;

    while (fgets(line, sizeof(line), f1))
    {
        line[strcspn(line, "\n")] = '\0';
        char words[3][100] = {"", "", ""};
        int wc = sscanf(line, "%s %s %s", words[0], words[1], words[2]);
        int curr = 0;

        if (wc > 1)
        {
            if (start == 0 && wc == 3 && !strcmp("START", words[1]))
            {
                start = strtol(words[2], NULL, 16);
                curr = start;
                locCtr = start;
            }
            else if (!strcmp("START", words[1]))
            {
                continue;
            }
            else
            {
                int res = search(words[1]);
                if (res != -1)
                {
                    curr = locCtr;
                    if (res == 1)
                        locCtr += 3; // WORD
                    else if (res == 2)
                        locCtr += strtol(words[2], NULL, 10) * 3; // RESW
                    else if (res == 3)                            // BYTE
                    {
                        int byteReq = 0, k = 0;
                        if (words[2][0] == 'C' && words[2][1] == '\'') // Character constant
                        {
                            for (int i = 2; i < strlen(words[2]); i++)
                            {
                                if (words[2][i] == '\'')
                                    break;
                                byteReq++;
                            }
                        }
                        else if (words[2][0] == 'X' && words[2][1] == '\'') // Hex constant
                        {
                            for (int i = 2; i < strlen(words[2]); i++)
                            {
                                if (words[2][i] == '\'')
                                    break;
                                byteReq++;
                            }
                            byteReq = (byteReq + 1) / 2; // Each pair of hex digits represent a byte
                        }
                        locCtr += byteReq;
                    }
                    else if (res == 4)
                        locCtr += strtol(words[2], NULL, 10); // RESB
                    fprintf(f2, "%s %X\n", words[0], curr);
                }
                else if(wc == 3) // instruction with label
                {
                    curr = locCtr;
                    locCtr += 3; // default for instruction
                    fprintf(f2, "%s %X\n", words[0], curr);
                }else{
                    curr = locCtr;
                    locCtr += 3; // default for instruction
                }
            }
            fprintf(f3, "%06X %s %s %s\n", curr, words[0], words[1], words[2]);
        }
        else if (wc == 2 && !strcmp(words[0], "END"))
        {
            fprintf(f3, "%X %s\n", locCtr, words[0]);
            fprintf(f3, "Program Length: %X\n", locCtr - start);
            break;
        }else if (wc == 1)
        {
            curr = locCtr;
            locCtr += 3; // default for instruction e.g RSUB
            fprintf(f3, "%X %s\n", curr, words[0]);
        }
    }
    printf("Program Length: %X\n", locCtr - start);
    fclose(f3);
}

int search(char *word)
{
    if (!strcmp(word, "WORD"))
        return 1;
    if (!strcmp(word, "RESW"))
        return 2;
    if (!strcmp(word, "BYTE"))
        return 3;
    if (!strcmp(word, "RESB"))
        return 4;
    return -1;
}

