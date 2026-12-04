#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct    {int cod;
                   char nome[40];
                   char data_nasc[11];
                   char tel[16];
                  } PESSOA;
                      
typedef struct cx {    PESSOA elem;
	                   struct cx *prox;
                       } CAIXA;
                       
typedef CAIXA * ponteiro;

typedef struct { ponteiro prim, ult;
                 int qtde;
                 }AGENDA;
                 
void inicializa_agenda(AGENDA *A)
	{  A->prim =(CAIXA *) malloc (sizeof(CAIXA));
       A->ult = A->prim;
       A->prim->prox = NULL;
       A->qtde=0;
	}
	
int verifica_agenda_vazia(AGENDA A) {
	return(A.prim==A.ult);
}
	
void inserir_elemento(AGENDA *A, PESSOA X)
   { ponteiro p, q;
     
     q = (ponteiro) malloc(sizeof(CAIXA));
     q->elem = X;
     
     p=A->prim;
     while((p!=A->ult)&&(X.cod>p->prox->elem.cod))
        p=p->prox;
     q->prox=p->prox;
     p->prox=q;
     A->qtde++;
     if(p==A->ult)
         A->ult=q;
   }
   
   void remover_elemento(AGENDA *A, PESSOA *X) {
	   ponteiro p, q;
	   if(verifica_agenda_vazia(*A))
	     printf("A AGENDA ESTA VAZIA - NADA A REMOVER\n");
	   else {p = A->prim;
	         while((p!=A->ult)&&(X->cod>p->prox->elem.cod))
	             p=p->prox;
	         if((p==A->ult)||(X->cod!=p->prox->elem.cod))
	           {printf("\n ELEMENTO PROCURADO NAO ESTA NA LISTA\n");
		        strcpy(X->nome,"NINGUEM");
		       } else
		              {q=p->prox;
			           *X = q->elem;
			            p->prox=q->prox;
			            if(q==A->ult)
			               A->ult=p;
			            A->qtde--;
			            free(q);
		              }
             }
       }
   
   void ler_pessoa(PESSOA *X) {
	printf("Entre com o código da pessoa: \n");
	scanf("%d", &X->cod);
	getchar();
	printf("Entre com o Nome da Pessoa\n");
	fgets(X->nome, 40, stdin);
	getchar();
	printf("Entre com Telefone da Pessoa\n");
	fgets(X->tel, 16, stdin);
}

void Exibe_Pessoa(PESSOA P) {
   printf("============  PESSOA cod %d =============\n", P.cod);
   printf(" NOME: %s\n", P.nome);
   printf(" Telefone: %s\n", P.tel);	
   printf("=============================================\n");
}

   void exibe_agenda(AGENDA A) {
	   ponteiro p;
	   p=A.prim;
	   if(verifica_agenda_vazia(A))
	     printf("A Agenda esta vazia\n");
	   else { p=p->prox;
		      printf("************ RELACAO DAS PESSOAS NA AGENDA  *************\n");
		      while(p!=NULL){
		        Exibe_Pessoa(p->elem);
	            p=p->prox;
	           }
	         printf("****************  F I M  D A   A G E N D A   ****************\n");
	      }
   }

   void exibe_agendaR(AGENDA A)
       { ponteiro p;
		     printf("\n ********");
	         printf("\n * Cab  *");
	         printf("\n * List *");
	         printf("\n ***<>***");
	         printf("\n     V   ");
		     p=A.prim->prox;
		    while(p!=NULL)
		     { printf("\n ********");
	           printf("\n * %3d  *",p->elem.cod);
	           printf("\n *      *");
	           printf("\n ***<>***");
	           printf("\n     V   ");
	           p=p->prox;
	        }
	  }
   
   void procura_elemento(AGENDA A,PESSOA X)
    { ponteiro p;
	  p=A.prim;
	  while ((p!=A.ult)&&(X.cod>p->prox->elem.cod))
	     p=p->prox;
	  if((p==A.ult)||(X.cod!=p->prox->elem.cod))
	     printf("\n Elemento de cod = %d nao existe na lista\n",X.cod);
	   else Exibe_Pessoa(p->prox->elem);
	   
	 }
	 
	 void procura_pessoa(AGENDA A, PESSOA X) {
		ponteiro p;
	    p=A.prim;
	    while ((p!=A.ult)&& (strcmp(X.nome, p->prox->elem.nome)!=0))
	      p=p->prox;
	    if(p==A.ult)
	      printf("A pessoa com nome %s nao se encontra cadastrado na agenda\n", X.nome);
	     else Exibe_Pessoa(p->prox->elem);
	   }
   
   void MENU() {
	printf("* * * ** M E N U ** * * * *\n");
	printf("+ + + + + + + + + + + + + +\n");
	printf("1 - Inserir Pessoa na Agenda\n");
	printf("2 - Alterar Pessoa na Agenda\n");
	printf("3 - Remover Pessoa da Agenda\n");
	printf("4 - Consultar Pessoa na Agenda\n");
	printf("5 - Exibir 1 Pessoa da Agenda\n");
	printf("6 - Exibir todas Pessoas da Agenda\n");
	printf("7 - Exibir todas Pessoas da Agenda Resumida\n");
	printf("8 - Sair da Agenda\n");
	printf("Opcao:   ");
}	 
        
   
   int main()
   { AGENDA A;
     PESSOA X;
     int op;
     inicializa_agenda(&A);
     do { MENU();
          scanf("%d",&op);
          switch (op) {
            case 1: ler_pessoa(&X);
                    inserir_elemento(&A, X);
                    break;
            case 2:
               break;
            
            case 3: printf("\nEntre com o cod que deseja remover\n");
                    scanf("%d", &X.cod);
                    remover_elemento(&A, &X);
                    printf("\nPESSOA REMOVIDA COM SUCESSO\n");
                    Exibe_Pessoa(X);
                    break;
                    
            case 4: printf("\nEntre com o codigo que deseja consultar\n");
                     scanf("%d",&X.cod);
                     procura_elemento(A,X);
                     
                    break;
            case 5: printf("Entre com o nome da pessoa que deseja exibir\n");
                    getchar();
                    fgets(X.nome, 40, stdin);
                    procura_pessoa(A, X);
                    break;
            case 6: exibe_agenda(A);
                    break;
            case 7: exibe_agendaR(A);
                    printf("\n FINAL DA LISTA\n ");
                  break;
            default: printf("Entre com a opcao correta de 1..7\n");
                  break;
            case 8: printf("\n Obrigado por usar nosso produto\n");
                    break;
            }
         }while (op!=8);
         
      return 0;
  }