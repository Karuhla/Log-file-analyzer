#include <stdio.h>
#include <string.h>

void stripNewline(char *field);
void analyzeLine(char* line, int *info, int *warning, int *error, int *unknown);

int main(){

    int infoCount = 0;
    int warningCount = 0;
    int errorCount = 0;
    int unknownCount = 0;
    char line[256] = { '\0' };

    FILE *file = NULL;
    const char *name = "log.txt";

    file = fopen(name, "r");

    if(file == NULL){
        printf("The file %s does not exist.\n", name);
        return 1;
    }

    while(fgets(line, sizeof(line), file) != NULL){
        
        stripNewline(line);
        puts(line);
        analyzeLine(line, &infoCount, &warningCount, &errorCount, &unknownCount);

    }

    printf("Number of info: %d.\n", infoCount);
    printf("Number of warnings: %d.\n", warningCount);
    printf("Number of errors: %d.\n", errorCount);
    printf("Number of unknown: %d.\n", unknownCount);

    fclose(file);
    return 0;

}

void stripNewline(char *field){

    int n = strlen(field);

    if (field[n - 1] == '\n'){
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