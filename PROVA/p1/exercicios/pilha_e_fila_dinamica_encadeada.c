/* TADS da fila 
 1 - Criar uma Fila vazia;
 2 - Enfileirar uma Pessoa
 3 - Desenfileirar uma Pessoa
 4 - Consultar uma pessoa que esteja na posição prim
 5 - Exibir todos elementos da fila (desenfileirar e enfileirar novamente)
 6 - Inverter a Fila passar da fila para a pilha e depois inverter passar da pilha pra fila
 
 TADS DA PILHA:
 * 7 - Criar uma Pilha Vazia
 * 8 - Empilhar uma Pessoa na Pilha
 * 9 - Desempilhar uma pessoa da Pilha
 * 10 - Consultar quem esta no topo da pilha
 * 11 - Exibir os elementos da pilha 
 * 12 - Inverter uma Pilha
  
 */
 

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

typedef struct { int cod;
	             char Nome[40];
	             char Tel[15];  //(dd) 9xxxx-xxxx
                 char Data_nasc[11];   // dd/mm/yyyy
                 char email[50];
			 }PESSOA;

typedef struct cx{PESSOA elem;
                struct cx *prox;
                }CAIXA;
typedef CAIXA *Ponteiro;
        

typedef struct { Ponteiro inicio, fim;
                 int tamanho;
               }FILAD;
        
typedef struct { Ponteiro topo;
	            int tamanho;
			} PILHAD;
			
void criar_fila_vazia(FILAD *F) {
  F->inicio = (CAIXA *) malloc(sizeof(CAIXA));
  F->fim = F->inicio;
  F->fim->prox=NULL;
  F->tamanho = 0;
}

void criar_pilha_vazia(PILHAD *P) {
	P->topo = (Ponteiro) malloc(sizeof(CAIXA));
	P->topo->prox=NULL;
	P->tamanho = 0;
  }
  
 int verifica_fila_vazia(FILAD F) {
	 return (F.inicio == F.fim);
 }
 int verifica_pilha_vazia(PILHAD P) {
	 return (P.topo->prox==NULL);
 }

void enfileirar_pessoa_fila(FILAD *F, PESSOA X) {
   Ponteiro pa;
     pa = (Ponteiro) malloc(sizeof(CAIXA));
     pa->elem = X;
     pa->prox = F->fim->prox;
     F->fim->prox=pa;
     F->fim = pa;
	 F->tamanho++;	  
}

void desenfileirar_pessoa_fila(FILAD *F, PESSOA *X) {
  Ponteiro pa;
  if(verifica_fila_vazia(*F))
     printf("A FILA ESTA VAZIA - NADA PARA DESENFILEIRAR\n");
   else { pa = F->inicio->prox;
          if(pa==F->fim)
            F->fim = F->inicio;
         *X = pa->elem;
         F->inicio->prox = pa->prox;
         F->tamanho--;
         free(pa);
      }
}

void empilhar_pessoa_pilha(PILHAD *P, PESSOA X) {
	Ponteiro pa;
	 pa = (Ponteiro) malloc(sizeof(CAIXA));
	 pa->elem = X;
	 pa->prox = P->topo->prox;
	 P->topo->prox = pa;
	 P->tamanho++;
	
}

void desempilhar_pessoa_pilha(PILHAD *P, PESSOA *X) {
   Ponteiro pa;
	if(verifica_pilha_vazia(*P))
	   printf("A PILHA ESTA VAZIA - NADA PARA DESEMPILHAR\n");
	 else { pa = P->topo->prox; 
		    *X = pa->elem;
		    P->topo->prox = pa->prox;
		    P->tamanho--;
		    free(pa);
		   }
}
void ler_pessoa(PESSOA *X) {
	printf("Entre com o código da pessoa: \n");
	scanf("%d", &X->cod);
	getchar();
	printf("Entre com o Nome da Pessoa\n");
	fgets(X->Nome, 40, stdin);
	printf("Entre com Telefone da Pessoa\n");
	fgets(X->Tel, 16, stdin);
}


void exibir_pessoa(PESSOA P) {
   printf("============  PESSOA cod %d =============\n", P.cod);
   printf(" NOME: %s\n", P.Nome);
   printf(" Telefone: %s\n", P.Tel);	
   printf("=============================================\n");
}

void exibir_pessoas_da_fila(FILAD *F) {
  PESSOA x;
  FILAD FA;
	if(verifica_fila_vazia(*F))
	   printf("A FILA ESTA VAZIA - NADA PARA EXIBIR\n");
	  else { printf("EXIBE PESSOAS DA FILA:\n");
		     criar_fila_vazia(&FA);
		     while(!verifica_fila_vazia(*F)) {
		      desenfileirar_pessoa_fila(&(*F),&x);
		      exibir_pessoa(x);
		      enfileirar_pessoa_fila(&FA,x);
		    }criar_fila_vazia(&(*F)
		    );
		     while(!verifica_fila_vazia(FA)){
		           desenfileirar_pessoa_fila(&FA, &x);
		           enfileirar_pessoa_fila(&(*F), x);
		          }
		    
		   }  	  
  }

void MENU() {
	printf("***********  M E N U *************\n");
	printf("1 - Enfileirar uma Pessoa na Fila\n");
    printf("2 - Desenfileirar uma Pessoa aa Fila\n");
    printf("3 - Consultar uma Pessoa na Fila\n");  //só quem está na posição inicio
    printf("4 - Exibir todos elementos da fila\n");
    printf("5 - Inverter a Fila\n");
    printf("6 - Empilhar uma Pessoa na Pilha\n");
    printf("7 - Desempilhar uma Pessoa da Pilha\n");
    printf("8 - Consultar uma Pessoa da Pilha\n"); //só pode consultar a pessoa no topo
    printf("9 - Exibir todos elementos da Pilha\n");
    printf("10 - Inverter a Pilha\n");
    printf("11 - Sair do Programa\n");
    printf("Entre com a opcao desejada: ");
   }
   
int main() {
  PILHAD PH, PHA;
  FILAD F, FA;
  PESSOA P;
  int op;
  char n[] = {"N I N G U E M !!"};
  criar_fila_vazia(&F);
  criar_pilha_vazia(&PH);
 do{ MENU();
	 scanf("%d", &op);
	 switch (op) {
		 case 1: ler_pessoa(&P);
		         enfileirar_pessoa_fila(&F, P);
		    break;
		 case 2: strcpy(P.Nome, n);
		         strcpy(P.Tel," ");
		         desenfileirar_pessoa_fila(&F, &P);
		         printf("PESSOA DESENFILEIRADA: \n");
		         exibir_pessoa(P);
		    break; 
		 case 3: if(verifica_fila_vazia(F))
		           printf("FILA ESTA VAZIA - NAO TEM PESSOA PARA EXIBIR\n");
		          else { printf("A PESSOA QUE ESTA NO INICIO DA FILA EH: \n");
		                 exibir_pessoa(F.inicio->prox->elem);
		                }
		    break;
		 case 4: exibir_pessoas_da_fila(&F);
		    break;
		 case 5:criar_pilha_vazia(&PHA);
		        while(!verifica_fila_vazia(F)){
					desenfileirar_pessoa_fila(&F, &P);
					empilhar_pessoa_pilha(&PHA, P);
				}
				printf("Exibindo a fila invertida\n");
				criar_fila_vazia(&F);
				while(!verifica_pilha_vazia(PHA)) {
					desempilhar_pessoa_pilha(&PHA, &P);
					exibir_pessoa(P);
					enfileirar_pessoa_fila(&F,P);
				}
		    break;
		 case 6: ler_pessoa(&P);
		         empilhar_pessoa_pilha(&PH, P);
		    break;
		 case 7: strcpy(P.Nome, n);
		         strcpy(P.Tel," ");
		         desempilhar_pessoa_pilha(&PH, &P);
		         printf("PESSOA DESEMPILHADA: \n");
		         exibir_pessoa(P);
		    break;
		 case 8: if(verifica_pilha_vazia(PH)){
		           printf("PILHA ESTA VAZIA - NAO TEM PESSOA PARA EXIBIR\n");
		           strcpy(P.Nome, n);
		           strcpy(P.Tel," ");
		         } else { printf("A PESSOA QUE ESTA NO TOPO DA PILHA EH: \n");
		                 exibir_pessoa(PH.topo->prox->elem);
		                }
		    break;
		 case 9:criar_pilha_vazia(&PHA);
		         printf("Pessoas que estao na pilhar por ordem de atendimento\n");
		         while(!(verifica_pilha_vazia(PH)))
		            { desempilhar_pessoa_pilha(&PH,&P);
					  exibir_pessoa(P);
					  empilhar_pessoa_pilha(&PHA, P);
				  }
				  while(!verifica_pilha_vazia(PHA)){
						desempilhar_pessoa_pilha(&PHA, &P);
						empilhar_pessoa_pilha(&PH, P);
					}
		    break;
		 case 10: criar_fila_vazia(&FA);
		           while(!(verifica_pilha_vazia(PH)))
		               { desempilhar_pessoa_pilha(&PH,&P);
				         enfileirar_pessoa_fila(&FA, P);
		 	           }
			      printf("Exibindo a pilha invertida\n");
			      criar_pilha_vazia(&PH);
			      while(!(verifica_fila_vazia(FA)))
		              { desenfileirar_pessoa_fila(&FA,&P);
				        exibir_pessoa(P);
				        empilhar_pessoa_pilha(&PH, P);
			          }
		    break;
		 default: printf("ENTRE COM A OPCAO VALIDA DE 1..11\n");
		    break;
         case 11:printf("OBRIGADO POR USAR NOSSO PRODUTO\n");
		    break;
        }
    }while(op!=11);

return 0;
}