#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define MAX 100

typedef struct { int cod_pessoa;
	             char Nome_pessoa[40];
	             char Tel_pessoa[15];  //(dd) 9xxxx-xxxx
                 char Data_nasc[11];   // dd/mm/yyyy
                 char email[50];
			 }PESSOA;

typedef struct {PESSOA elem[MAX];
                int prim, ult;
                int tamanho;
                }FILAE;
                
typedef struct {PESSOA elem[MAX];
	            int topo;
	            int tamanho;
			} PILHAE;


                
 /* TADS da fila 
 1 - Criar uma Fila vazia;
 2 - Enfileirar uma Pessoa
 3 - Desenfileirar uma Pessoa
 4 - Consultar uma pessoa que esteja na posição prim
 5 - Exibir todos elementos da fila (desenfileirar e enfileirar novamente)
 6 - Inverter a Fila
 
 TADS DA PILHA:
 * 7 - Criar uma Pilha Vazia
 * 8 - Empilhar uma Pessoa na Pilha
 * 9 - Desempilhar uma pessoa da Pilha
 * 10 - Consultar quem esta no topo da pilha
 * 11 - Exibir os elementos da pilha 
 * 12 - Inverter uma Pilha
  
 */
 
 void criar_fila_vazia(FILAE *F) {
	F->prim = 0;
	F->ult = F->prim;
	F->tamanho = 0;
} 

 void criar_pilha_vazia(PILHAE *P){
	 P->topo = 0;
	 P->tamanho = 0;
 }

int verificar_pilha_vazia(PILHAE P) {
	return(P.topo == 0);
}
int verificar_pilha_cheia(PILHAE P) {
	return(P.topo == MAX);
}

void ler_pessoa(PESSOA *x) {
	 printf("Entre com o codigo da pessoa\n");
	 scanf("%d",&x->cod_pessoa);
	 getchar();
	 printf("Entre com o nome da Pessoa\n");
	 fgets(x->Nome_pessoa, 40,stdin);
     printf("Entre com o Telefone da Pessoa\n");
     fgets(x->Tel_pessoa, 15,stdin);
     printf("Entre com o Data de Nascimento da Pessoa\n");
     fgets(x->Data_nasc, 11,stdin);
     printf("Entre com o E-mail da Pessoa\n");
     fgets(x->email, 50,stdin);
}


int verificar_fila_cheia(FILAE F) {
	if(((F.ult+1) % MAX) == ((F.prim) % MAX))
	    return 1;
	  else return 0;
}
	 
 void enfileirar_pessoa_fila(FILAE *F, PESSOA x) {
	  if(verificar_fila_cheia(*F))
	     printf("A FILA ESTA CHEIA - NAO PODE ENFILEIRAR MAIS NINGUEM\n");
	  else{ F->elem[F->ult] = x;
		    F->ult = ((F->ult+1) % MAX);
		    F->tamanho++;
		   }		  
	  } 
	  
void empilhar_pessoa_pilha(PILHAE *P, PESSOA x) {
  if(verificar_pilha_cheia(*P)) {
	  printf("A Pilha esta Cheia nao pode mais empilhar\n");
  }
	else {
	       P->elem[P->topo] = x;
	       P->topo++;
	       P->tamanho++;
	      }
}
	 
 int verificar_fila_vazia(FILAE F) {
	 return(F.prim == F.ult);
 }	 
	 
 void desenfileirar_pessoa_fila(FILAE *F, PESSOA *x){
	 if(verificar_fila_vazia(*F))
	   printf("A FILA ESTA VAZIA - NAO PODE DESENFILEIRAR MAIS NINGUEM\n");
	 else { *x = F->elem[F->prim];
		    F->prim = ((F->prim+1) % MAX);
		    F->tamanho--;
	 }
 }
 
 void desempilhar_pessoa_pilha(PILHAE *P, PESSOA *X) {
	 if(verificar_pilha_vazia(*P))
	   printf("A PILHA ESTA VAZIA - NAO TEM COMO DESEMPILHAR\n");
	 else {  P->topo--;
		     *X = P->elem[P->topo];
		     P->tamanho--;
		  }
}
 
 
void exibe_pessoa(PESSOA x) {
	printf("PESSOA COM COD: %3d\n",x.cod_pessoa);
	printf("Nome = %s\n",x.Nome_pessoa);
	printf("Telefone = %s\n",x.Tel_pessoa);
	printf("Data Nascimento: %s\n",x.Data_nasc);
	printf("E - mail: %s\n",x.email);
	printf("===================================\n");
}

void MENU(){
	printf("ESCOLHA UMA DAS OPERACOES \n");
	printf("1 - Enfileirar Pessoa\n");
	printf("2 - Desenfileirar Pessoa\n");
	printf("3 - Consultar Pessoa na Fila\n");
	printf("4 - Exibir a Fila\n");
	printf("5 - Inverter a Fila\n");
	printf("6 - Empilhar uma pessoa na Pilha\n");
	printf("7 - Desempilhar uma Pessoa da Pilha\n");
	printf("8 - Consultar a pessoa que esta no topo da pilha\n");
	printf("9 - Exibir todos elementos da pilha\n");
	printf("10 - Inverter a Pilha\n");
	printf("11 - Encerrar o Trabalho\n");
	printf("opcao: \n");

 }			

int main() {
	PESSOA P;
	FILAE F, FA;
	PILHAE PH, PHA;
	int opcao;
	criar_fila_vazia(&F);
	criar_pilha_vazia(&PH);
	do{ MENU();
		scanf("%d", &opcao);
		switch (opcao) {
		  case 1: ler_pessoa(&P);
		          enfileirar_pessoa_fila(&F, P);
		      break;	
		  case 2: desenfileirar_pessoa_fila(&F, &P);
		          printf("A pessoa que sera atendida:\n");
		          exibe_pessoa(P);
		      break;
		  case 3: if(verificar_fila_vazia(F))
		            printf("A FILA ESTA VAZIA - NAO PODE CONSULTAR\n");
		          else {
		                printf("A Pessoa que se encontra na primeira posicao da Fila eh:\n");
		                exibe_pessoa(F.elem[F.prim]);
		               }
		      break;
		  case 4: criar_fila_vazia(&FA);
		          while(!verificar_fila_vazia(F)){
					  desenfileirar_pessoa_fila(&F, &P);
					  exibe_pessoa(P);
					  enfileirar_pessoa_fila(&FA, P);
					 }
					 criar_fila_vazia(&F);
					while(!verificar_fila_vazia(FA)){
					  desenfileirar_pessoa_fila(&FA, &P);
					  enfileirar_pessoa_fila(&F, P);
					 }
		      break;
		  case 5: criar_pilha_vazia(&PHA);
		           while(!verificar_fila_vazia(FA)){
					  desenfileirar_pessoa_fila(&FA, &P);
					  empilhar_pessoa_pilha(&PHA, P);
				    }
				    printf("Exibindo a fila invertida\n");
				    while(!verificar_pilha_vazia(PHA)) {
						desempilhar_pessoa_pilha(&PHA, &P);
						enfileirar_pessoa_fila(&F, P);
						exibe_pessoa(P);	
					}
		      break;
		  case 6: ler_pessoa(&P);
		           empilhar_pessoa_pilha(&PH, P);
		       break;
		  case 7: desempilhar_pessoa_pilha(&PH, &P);
		          printf("A Pessoa que foi desempilhada: \n");
		          exibe_pessoa(P);
		       break;
		  case 8: printf("A Pessoa que esta no topo da pilha:\n");
		          exibe_pessoa(PH.elem[PH.topo-1]);
		       break;
		  case 9:criar_pilha_vazia(&PHA);
		         printf("Pessoas que estao na pilhar por ordem de atendimento\n");
		         while(!(verificar_pilha_vazia(PH)))
		            { desempilhar_pessoa_pilha(&PH,&P);
					  exibe_pessoa(P);
					  empilhar_pessoa_pilha(&PHA, P);
				  }
				  while(!verificar_pilha_vazia(PHA)){
						desenpilhar_pessoa_pilha(&PHA, &P);
						empilhar_pessoa_pilha(&PH, P);
					}
		       break;
		  case 10 : criar_fila_vazia(&FA);
		           while(!(verificar_pilha_vazia(PH)))
		            { desempilhar_pessoa_pilha(&PH,&P);
					  enfileirar_pessoa_pilha(&FA, P);
					 }
					 printf("Exibindo a pilha invertida\n");
					 while(!(verificar_fila_vazia(FA)))
		            { desenfileirar_pessoa_fila(&fA,&P);
					  exibe_pessoa(P);
					  empilhar_pessoa_pilha(&PH, P);
					 }
		       break;
		  case 11: printf("Obrigado por usar nossos produtos\n");
		      break;
		  default: printf("Entre com a opcao correta (1..11)\n");
		      break;
		}
	}while(opcao!=11);
	return 0;
}