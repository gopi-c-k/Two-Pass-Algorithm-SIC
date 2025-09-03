
// author: GOPI C K

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
char *fSearch(char *);
int search(char[]);
void objectCodeGen(FILE *, FILE *);
void startAdder(FILE *, FILE *, int *);
void objectCodeFileCreation(FILE *, FILE *, int);
char *getOpCode(char *word)
{
    if (!strcmp(word, "ADD"))
        return "18";
    if (!strcmp(word, "SUB"))
        return "1C";
    if (!strcmp(word, "LDA"))
        return "00";
    if (!strcmp(word, "STA"))
        return "0C";
    if (!strcmp(word, "LDCH"))
        return "50";
    if (!strcmp(word, "STCH"))
        return "54";
    if (!strcmp(word, "TIX"))
        return "2C";
    if (!strcmp(word, "TDX"))
        return "E0";
    if (!strcmp(word, "JLT"))
        return "38";
    if (!strcmp(word, "TD"))
        return "E0";
    if (!strcmp(word, "JEQ"))
        return "30";
    if (!strcmp(word, "RD"))
        return "D8";
    if (!strcmp(word, "WD"))
        return "DC";
    if (!strcmp(word, "JSUB"))
        return "48";
    if (!strcmp(word, "RSUB"))
        return "4C";
    if (!strcmp(word, "MUL"))
        return "20";
    if (!strcmp(word, "DIV"))
        return "24";
    if (!strcmp(word, "COMP"))
        return "28";
    if (!strcmp(word, "STL"))
        return "14";
    if (!strcmp(word, "J"))
        return "3C";
    if (!strcmp(word, "LDL"))
        return "08";
    if (!strcmp(word, "STX"))
        return "10";
    if (!strcmp(word, "LDX"))
        return "04";
    return "";
}
int main()
{
    FILE *f1, *f2, *f3;
    f1 = fopen("intermediate.txt", "r");
    f2 = fopen("objectCode.txt", "w");
    f3 = fopen("objFile.txt", "w");
    int start = 0x0;
    startAdder(f1, f3, &start);
    fclose(f1);
    f1 = fopen("intermediate.txt", "r");
    fclose(f3);
    f3 = fopen("objFile.txt", "a");
    objectCodeGen(f1, f2);
    fclose(f1);
    fclose(f2);
    f2 = fopen("objectCode.txt", "r");
    fclose(f3);
    f3 = fopen("objFile.txt", "a");
    objectCodeFileCreation(f2, f3, start);
}
char *fSearch(char *key)
{
    static char addr[200];
    FILE *fp = fopen("symTable.txt", "r");
    if (!fp)
        return "";
    char line[256];
    while (fgets(line, sizeof(line), fp))
    {
        line[strcspn(line, "\n")] = '\0';
        char sym[100], value[100];
        if (sscanf(line, "%s %s", sym, value) == 2)
        {
            if (!strcmp(sym, key))
            {
                fclose(fp);
                strcpy(addr, value);
                return addr;
            }
        }
    }
    fclose(fp);
    return "";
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
void startAdder(FILE *f1, FILE *f2, int *start)
{
    char line[256];
    while (fgets(line, sizeof(line), f1))
    {
        line[strcspn(line, "\n")] = '\0';
        char words[3][100] = {"", "", ""};
        int wc = sscanf(line, "%s %s %s", words[0], words[1], words[2]);
        if (wc > 1)
        {
            if (!strcmp("START", words[2]))
            {
                fprintf(f2, "H %s %s ", words[1], words[0]);
                *start = strtol(words[0], NULL, 16); // <-- fixed
            }

            if (!strcmp("END", words[1]))
            {
                fprintf(f2, "%X\n", strtol(words[0], NULL, 16) - *start); // <-- fixed
            }
        }
    }
}
void objectCodeGen(FILE *f1, FILE *f2)
{
    char line[256];
    while (fgets(line, sizeof(line), f1))
    {
        line[strcspn(line, "\n")] = '\0';
        char words[4][100] = {"", "", "", ""};
        int wc = sscanf(line, "%s %s %s %s", words[0], words[1], words[2], words[3]);

        if (wc > 1 && strcmp("START", words[2]) != 0 && strcmp("END", words[1]) != 0)
        {
            int res = search(words[2]);
            if (res == -1) // instruction
            {
                if (wc == 2)
                {
                    char opcode[7];
                    snprintf(opcode, sizeof(opcode), "%.2s0000", getOpCode(words[1]));
                    fprintf(f2, "%s %s %s\n", words[0], words[1], opcode);
                }
                if (wc == 3)
                {
                    char *opcode = getOpCode(words[1]);
                    char *address = fSearch(words[2]);
                    if (address[0] == '\0')
                    {
                        char temp[10];
                        for (int i = 0; i < strlen(words[2]); i++)
                        {
                            if (words[2][i] == ',')
                            {
                                strncpy(temp, words[2], i);
                                temp[i] = '\0';
                                break;
                            }
                        }
                        address = fSearch(temp);
                        if (address[0] != '\0')
                        {
                            int addrVal = strtol(address, NULL, 16);
                            addrVal += 0x8000; // Set the indexing bit
                            sprintf(address, "%X", addrVal);
                        }
                    }
                    fprintf(f2, "%s %s %s %s%s\n", words[0], words[1], words[2], opcode, address);
                }
                else if (wc == 4)
                { // Label present
                    char *opcode = getOpCode(words[2]);
                    char *address = fSearch(words[3]);
                    fprintf(f2, "%s %s %s %s %s%s\n", words[0], words[1], words[2], words[3], opcode, address);
                }
            }
            else if (res == 1)
            { // WORD
                int val = strtol(words[3], NULL, 10);
                fprintf(f2, "%s %s %s %s %06x\n", words[0], words[1], words[2], words[3], val);
            }
            else if (res == 3)
            { // BYTE
                printf("Processing BYTE directive: %s\n", line);
                char a = '\0';
                char s[100] = "";

                char *firstQuote = strchr(words[3], '\'');
                if (firstQuote != NULL && firstQuote > words[3])
                {
                    a = words[3][0];

                    // Find the second quote
                    char *secondQuote = strrchr(words[3], '\'');
                    if (secondQuote != NULL && secondQuote > firstQuote)
                    {
                        size_t len = secondQuote - firstQuote - 1;
                        strncpy(s, firstQuote + 1, len);
                        s[len] = '\0';
                    }
                }

                if (a == 'C')
                {
                    fprintf(f2, "%s %s %s %s ", words[0], words[1], words[2], words[3]);
                    for (size_t i = 0; i < strlen(s); i++)
                    {
                        fprintf(f2, "%02X", (unsigned char)s[i]);
                    }
                    fprintf(f2, "\n");
                }
                else if (a == 'X')
                {
                    fprintf(f2, "%s %s %s %s %s\n", words[0], words[1], words[2], words[3], s);
                }
            }
        }
    }
}

void objectCodeFileCreation(FILE *f1, FILE *f2, int start)
{
    char line[256];
    int textRecordStarted = 0;
    int recordStartAddress = 0;
    int recordLength = 0;
    char textRecord[1000] = "";

    while (fgets(line, sizeof(line), f1))
    {
        line[strcspn(line, "\n")] = '\0';
        char words[5][100] = {"", "", "", "", ""};
        int wc = sscanf(line, "%s %s %s %s %s",
                        words[0], words[1], words[2], words[3], words[4]);

        if (wc > 1 && strcmp("START", words[2]) != 0 && strcmp("END", words[1]) != 0)
        {
            char *objCode = (words[4][0] != '\0') ? words[4] : words[3][0] != '\0' ? words[3] : words[2];

            if (objCode[0] != '\0')
            {
                int currentAddress = strtol(words[0], NULL, 16);

                // Check if we need to start a new text record or close the current one
                if (!textRecordStarted)
                {
                    // Start new text record
                    textRecordStarted = 1;
                    recordStartAddress = currentAddress;
                    recordLength = 0;
                    strcpy(textRecord, "");
                }
                else if (currentAddress - recordStartAddress >= 28)
                {
                    // Close current text record and start a new one
                    fprintf(f2, "T %06X %02X %s\n", recordStartAddress, recordLength, textRecord);

                    // Start new text record with current data
                    recordStartAddress = currentAddress;
                    recordLength = 0;
                    strcpy(textRecord, "");
                }

                // Add current object code to text record
                if (strlen(textRecord) > 0)
                {
                    strncat(textRecord, " ", sizeof(textRecord) - strlen(textRecord) - 1);
                }
                strncat(textRecord, objCode, sizeof(textRecord) - strlen(textRecord) - 1);

                // Update record length (assuming each object code represents bytes)
                recordLength = currentAddress - recordStartAddress + strlen(objCode) / 2;
            }
            else
            {
                // No object code, close current text record if active
                if (textRecordStarted)
                {
                    fprintf(f2, "T %06X %02X %s\n", recordStartAddress, recordLength, textRecord);
                    textRecordStarted = 0;
                }
            }
        }
    }

    // Close any remaining text record
    if (textRecordStarted)
    {
        fprintf(f2, "T %06X %02X %s\n", recordStartAddress, recordLength, textRecord);
    }

    // Write end record
    fprintf(f2, "E %06X\n", start);
}
