
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
int MAX_LENGTH=255;
int verifyJson(char path[]){
    FILE *InputFile;
    char rows[MAX_LENGTH];
    bool closedParentesis=false;
    bool startedParentesis=false;
    InputFile=fopen(path,"r");
    //printf("entrato in funzione");
    while(fgets(rows,MAX_LENGTH,InputFile)){
	int length=strlen(rows);
      for (int x = 0; x<length; x++) {
	  //printf("carattere %d-",x);
	  
	  
	  switch(rows[x]){
	  case 123:
//		printf("parentesi aperta ad iterazione %d \n",x);
		startedParentesis=true;
		  break;
	  case 125:
//		printf("parentesi chiusa %d \n",x);
		closedParentesis=true;
		  break;
	  default:
//	      printf("altro valore");
	      break;
	  }
	  
	  
        /*if(rows[x]=='{' || rows[x]=='}'){
	       
	    }*/
	}
    }
    fclose(InputFile);
    if(closedParentesis==true && startedParentesis==true){
	return 0;
    }else{
	return 1;
    }
}

struct value{
    char ValueName[15];
    char Value[15];
    struct value *nextValue;
} Head;


void step2(char inputFile[]){
    FILE *FileStream;
    char rowContent[MAX_LENGTH];
    int rowLength=0;
    bool InitialParentesis=false;
    bool InitialVirgolet=false;
    int relativeCounter;
    bool EndParentesis=false;
    bool EndVirgolet=false;
    bool SearchingName=true;
    bool ReadingVariableName=false;
    bool ReadingVariableValue=false;
    int NumberVariableName=0;
    int NumberVariableValue=0;
    FileStream=fopen(inputFile,"r");
    while(fgets(rowContent,MAX_LENGTH,FileStream)){
	rowLength=strlen(rowContent);
	for(int x=0;x<rowLength;x++){
	    printf("\n x value:%d ----------------------------------------",x);
	    printf("\n Iv=%d Ev=%d Sn=%d ReadName=%d readValue=%d ",InitialVirgolet,EndVirgolet,SearchingName,ReadingVariableName,ReadingVariableValue);
	    switch(rowContent[x]){
	    case 123:
		//ascii table={
		InitialParentesis=true;
		break;
	    case 125:
		//ascii table=}
		EndParentesis=true;
		break;
	    case 34:
		//ascii table="
		if(InitialVirgolet==false){
		    printf("entrato in primo if \n");
		    InitialVirgolet=true;
		    relativeCounter=x;
		    if(ReadingVariableName==false){
			ReadingVariableName=true;
			printf("entrato in secondo if \n");
		    }else{
			printf("entrato in secondo else \n");
			relativeCounter=x;
			ReadingVariableValue=true;
		    }
		}else{
		    
		    printf("entrato in primo else \n");
                    if(InitialVirgolet==true){
		    printf("entrato in trovata seconda virgola \n");
		    //if it enters here it has done to read
                        EndVirgolet=true;
			if(ReadingVariableName==true){
			    printf("entrato in change field variable value \n");
			    ReadingVariableName=false;
			    
			    relativeCounter=0;
			}else{
			    printf("entrato in change field variable name \n");
			    ReadingVariableValue=false;
			    relativeCounter=0;
			}
		    }else{
			InitialVirgolet=false;
			EndVirgolet=false;
			ReadingVariableValue=false;
			printf("fallback case 34 unexpected");
		    }
		    InitialVirgolet=false;
		    EndVirgolet=false;
		    
		}
		break;
	    case 91:
		//ascii table=[
		break;
	    case 93:
		//ascii table=]
		break;
	    case 44:
		//ascii table=,
		
		break;
	    case 58:
		//ascii table=:
		if(SearchingName==true){
		    printf("flip to search value");
		    SearchingName=false;
		}else{
		    		    printf("flip to search name");
		    SearchingName=true;
		}
		break;
	    case 10:
		//ascii table=\n
		printf("found /n in posizione:%d",x);
		break;
	    default:
		if(rowContent[x]!=' '){
		    //caratteri validi
		    
		    if(ReadingVariableName==true){
			Head.ValueName[x-relativeCounter-1]=rowContent[x];
			Head.ValueName[x-relativeCounter]='\n';
//			printf("vn %d='%c' rel=%d-",x,rowContent[x],x-relativeCounter-1);
		    }
		    if(ReadingVariableValue==true){
			Head.Value[x-relativeCounter-1]=rowContent[x];
			printf("inside valido %d='%c' -",x,rowContent[x]);
//			Head.Value[x-relativeCounter]='\n';
			printf("vv %d='%c'",x,rowContent[x]);
		    }
		}
		
		break;
	    }
	}
    }
    fclose(FileStream);
}
// struct value *Name;

int main(int argn,char *argv[]){
    

    for(int x=2;x<argn;x++){
	printf("argoument number %d=%s \n",x, argv[x]);
	if(!strcmp(argv[1],"-s1")){
	    printf("eseguo step 1 su n %d \n",x);
	    if(verifyJson(argv[x])==0){
		printf("file funzionante \n");
	    }else{
		printf("file non funzionante \n");
		}
	    
	}
	if(!strcmp(argv[1],"-s2")){
//	    printf("eseguo step 2 su n file \n");
	    if(verifyJson(argv[x])==0){
		//strcpy(Head.ValueName,"0123456789012\n");
		strcpy(Head.Value,"0123456789012\n");
                step2(argv[x]);
		printf("il valore di Value Name:[%s],value:[%s] || ",Head.ValueName,Head.Value);
	    }else{
		break;
	    }
	}
	if(!strcmp(argv[1],"-s3")){
	    printf("eseguo step 3 su n file \n");
	}
	if(!strcmp(argv[1],"-s4")){
	    printf("eseguo step 4 su n file \n");
	}
	if(!strcmp(argv[1],"-s5")){
	    printf("eseguo step 5 su n file \n");
	}else{
	    //printf("flag non riconosciuta \n");
	    //return 1;
	}
    }




    return 0;
}
