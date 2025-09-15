#include <stdio.h>
#include <string.h>
#include <stdbool.h>

int MAX_LENGHT=1000000;
int wordCounterFunction(char relativePath[]) {
    FILE *InputFile = fopen(relativePath, "r");
    if (InputFile == NULL) {
        printf("Errore: impossibile aprire il file.\n");
        return -1;
    }

    int globalWordCounter = 0;
    int ch;
    bool inWord = false;

    while ((ch = fgetc(InputFile)) != EOF) {
        // Check for whitespace manually
        if (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' || ch == '\v' || ch == '\f') {
            inWord = false;
        } else if (!inWord) {
            globalWordCounter++;
            inWord = true;
        }
    }

    fclose(InputFile);
    return globalWordCounter;
}


int countRows(char relativePath[]){
    FILE *inputFile;
    inputFile=fopen(relativePath,"r");
    int rows=0;
    char riga[MAX_LENGHT];
    while(fgets(riga,100,inputFile)){
	rows=rows+1;
    }
    fclose(inputFile);
    return rows;
}

int countByte(char relativePath[]){
    FILE *inputFile;
    inputFile=fopen(relativePath,"r");
    fseek(inputFile,0,SEEK_END);
    int bytePositioin=ftell(inputFile);
    fclose(inputFile);
    return bytePositioin;
}

int countCaracters(const char* relativePath) {
    FILE *inputFile = fopen(relativePath, "rb"); // MODALITÀ BINARIA!
    if (inputFile == NULL) {
        printf("Errore nell'apertura del file\n");
        return -1;
    }
    
    long int caratteri = 0;
    int c;
    
    while((c = fgetc(inputFile)) != EOF) {
        // Conta solo se non è spazio, tab, newline, ecc.
        if (c != ' ' && c != '\t' && c != '\n' && c != '\r' && c != '\v' && c != '\f') {
            caratteri++;
        }
    }
    
    fclose(inputFile);
    return caratteri;
}
int main(int argc,char *argv[]){
    char flag1[2]="-w";
//    printf("il numero di argoument %d,e vale \n",argc);
    for(int x=0;x<argc;x++){
//	printf("l'argument [%d] vale:%s \n",x,argv[x]);
    }
    if(!strcmp(argv[1],flag1)){
//	printf("word count");
	    printf("words totali=%d \n",wordCounterFunction(argv[2]));
	
	    }
    if(!strcmp(argv[1],"-l")){
//	printf("rows count");
	    printf("righe totali=%d \n",countRows(argv[2]));
	
	    }
     if(!strcmp(argv[1],"-c")){
//	printf("byte count");
	    printf("byte totali=%d \n",countByte(argv[2]));
	
	    }
     if(!strcmp(argv[1],"-m")){
//	printf("byte count");
	    printf("caratteri human readable=%d \n",countCaracters(argv[2]));
	
	    }


    return 0;
}
