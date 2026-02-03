#include <stdio.h>
#include <string.h>

void stripNewline(char *field);
void analyzeLine(char* line, int *info, int *warning, int *error, int *unknown);

int main(int argc, char *argv[]){

    if (argc != 3){
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    int infoCount = 0;
    int warningCount = 0;
    int errorCount = 0;
    int unknownCount = 0;
    char line[256] = { '\0' };
    int flag = 0;

    FILE *inputFile = NULL;
    FILE *outputFile = NULL;
    const char *inputFileName = argv[1];
    const char *outputFileName = argv[2];

    inputFile = fopen(inputFileName, "r");

    if(inputFile == NULL){

        printf("The file %s does not exist.\n", inputFileName);
        return 1;

    }

    while(fgets(line, sizeof(line), inputFile) != NULL){
        
        stripNewline(line);
        analyzeLine(line, &infoCount, &warningCount, &errorCount, &unknownCount);

    }

    printf("Log Summary\n");
    printf("-----------\n");
    printf("INFO:    %d\n", infoCount);
    printf("WARNING: %d\n", warningCount);
    printf("ERROR:   %d\n", errorCount);
    printf("UNKNOWN: %d\n", unknownCount);

    outputFile = fopen(outputFileName, "w");

    if(outputFile == NULL){

        printf("Could not open %s for writing.\n", outputFileName);
        fclose(inputFile);
        return 1;

    }

    flag = fprintf(outputFile, "Log Summary\n-----------\nINFO:    %d\nWARNING: %d\nERROR:   %d\nUNKNOWN: %d\n", 
        infoCount, warningCount, errorCount, unknownCount);
    
    if (flag < 0) {
        printf("Could not write to %s.\n", outputFileName);
    } else {
        printf("Successfully written to %s.\n", outputFileName);
    }


    fclose(inputFile);
    fclose(outputFile);
    return 0;

}

void stripNewline(char *field){

    int n = strlen(field);

    if (n > 0 && field[n - 1] == '\n'){
        field[n - 1] = '\0';
    }

}

void analyzeLine(char *line, int *info, int *warning, int *error, int *unknown){

    if(strncmp(line, "[INFO]", 6) == 0){
        (*info)++;
    }else if(strncmp(line, "[WARNING]", 9) == 0){
        (*warning)++;
    }else if(strncmp(line, "[ERROR]", 7) == 0){
        (*error)++;
    }else{
        (*unknown)++;
    }

}