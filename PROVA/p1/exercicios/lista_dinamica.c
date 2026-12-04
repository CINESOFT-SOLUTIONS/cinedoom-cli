#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct{int cod;
	           char Nome[40];
	           char Tel[15];
	           char Email[50];
		   }PESSOA;
		   
typedef struct cx{ PESSOA elem;
                   struct cx *prox;
                  }CAIXA;
                  
typedef CAIXA *ponteiro;

typedef struct { ponteiro prim, ult;
                 int qtde;
                }Lista_enc;
                
typedef struct{ponteiro topo;
	           int qtde;
		      }Pilha_din;
		      
typedef struct {ponteiro inicio, fim;
	            int qtde;
			}Fila_din;	      

void criar_lista_vazia(Lista_enc *L) {
	L->prim = (CAIXA *)malloc(sizeof (CAIXA));
	L->ult = L->prim;
	L->ult->prox = NULL;
	L->qtde = 0;
}

void criar_fila_vazia(Fila_din *F) {
	ponteiro p;
	p = (ponteiro) malloc(sizeof (CAIXA));
	p->prox = NULL;
	F->inicio = p;
	F->fim = p;
	F->qtde = 0;
	p->prox = NULL;
}

void criar_pilha_vazia(Pilha_din *P){
	P->topo = (ponteiro)malloc(sizeof(CAIXA));
	P->topo->prox = NULL;
	P->qtde = 0;
}

void insere_pessoa_lista(Lista_enc *L, PESSOA x){
  ponteiro p, a;
  p = (ponteiro) malloc(sizeof (CAIXA));
  p->elem = x;
  a = L->prim;
  while((a!=L->ult)&&(x.cod>a->prox->elem.cod))
     a = a->prox;
  p->prox = a->prox;
  a->prox = p;
  if(a==L->ult)
    L->ult = p;
  L->qtde++;
}


void ler_pessoa(PESSOA *p){
	printf("Entre com o codigo da pessoa:\n");
	scanf("%d", &p->cod);
	getchar();
	printf("Entre com o nome da pessoa:\n");
	fgets(p->Nome, 40, stdin);
	getchar();
	printf("Entre com o telefone da pessoa:\n");
	fgets(p->Tel, 15, stdin);
	getchar();
	printf("Entre com o email da pessoa:\n");
	fgets(p->Email, 50, stdin);
	getchar();
}

void ler_pessoa2(PESSOA *p){
	  printf("Entre com o codigo da pessoa:\n");
	scanf("%d", &p->cod);
	getchar();
	printf("Entre com o nome da pessoa:\n");
	fgets(p->Nome, 40, stdin);
	getchar();
}

void empilhar_pessoa(Pilha_din *Pi, PESSOA x){
	ponteiro p;
	p = (ponteiro)malloc(sizeof(CAIXA));
	p->elem = x;
	p->prox = Pi->topo->prox;
	Pi->topo->prox = p;
	Pi->qtde++;
}

void desempilhar_Pessoa(Pilha_din *Pi, PESSOA *x){
	ponteiro p;
	if(Pi->topo->prox==NULL){
	   printf("A Pilha esta vazia - desempilhar\n");
	   x->cod = -1;
	 }else{p = Pi->topo->prox;
		  *x = p->elem;
		  Pi->topo->prox = p->prox;
		  Pi->qtde--;
		  free(p);
		 }
}

void enfileirar_pessoa(Fila_din *F, PESSOA x){
	ponteiro p;
	p=(ponteiro)malloc(sizeof (CAIXA));
	p->elem = x;
	p->prox = F->fim->prox;
	F->fim = p;
	F->qtde++;
}

void desenfileirar_pessoa(Fila_din *F, PESSOA *x){
	ponteiro p;
	if(F->inicio == F->fim){
	   printf("A Fila esta vazia - Desenfileirar\n");
	   x->cod = -1;
    } else{p=F->inicio->prox;
		  *x = p->elem;
		  F->inicio->prox = p->prox;
		  if(p==F->fim)
		    F->fim = F->inicio;
		  F->qtde--;
		  free(p);
		 }
}
	

void exibir_pessoa(PESSOA x) {
	printf("*********** cod = %3d **************\n", x.cod);
	printf("Nome: %s \n", x.Nome);
	printf("Telefone: %s \n", x.Tel);
	printf("Email: %s\n", x.Email);
	printf("*********** F I M **************\n");
}

void exibir_pessoa2(PESSOA x){
	printf("*********** cod = %3d **************\n", x.cod);
	printf("Nome: %s \n", x.Nome);
    printf("*********** F I M **************\n");
  }

void remover_pessoa_lista(Lista_enc *L,PESSOA *x){
	ponteiro a, p;
	if(L->prim == L->ult){
	  printf("Lista Vazia - Remove\n");
	  x->cod = -1;
	 }else{a = L->prim;
		   while((a!=L->ult)&&(x->cod>a->prox->elem.cod))
		     a = a->prox;
		   if((a==L->ult)||(x->cod!=a->prox->elem.cod)){
			  x->cod = -1;
			  printf("Pessoa nao encontrada - Remove\n");
			 }else{p=a->prox;
				   *x = p->elem;
				   a->prox = p->prox;
				   if(p==L->ult)
				      L->ult = a;
				   L->qtde--;
				   free(p);
				  }
				}
}

void MENU(){
	printf("****************  M E N U ****************\n");
	printf("1 - Inserir pessoa na lista\n");
	printf("2 - Remover uma pessoa da lista\n");
	printf("3 - Consultar uma pessoa na lista\n");
	printf("4 - Consultar uma pessoa pelo campo nome, na lista\n");
	printf("5 - Exibir a lista na ordem pelo campo nome\n");
	printf("6 - Exibir todas as pessoas da lista\n");
	printf("7 - Empilhar uma pessoa\n");
	printf("8 - Desempilhar uma pessoa\n");
	printf("9 - Enfileirar uma pessoa\n");
	printf("10 - Desenfileirar uma pessoa\n");
	printf("11 - Finalizar o programa\n");
	printf("****************  F I M ****************\n");
	printf("Entre com a opcao desejada: \n");
}

int main(){
	Lista_enc L;
	PESSOA P;
	ponteiro a;
	Pilha_din Pi;
	Fila_din F;
	int op;
	criar_lista_vazia(&L);
	criar_fila_vazia(&F);
	criar_pilha_vazia(&Pi);
	do{MENU();
	   scanf("%d", &op);
	   switch(op) {
		   case 1: ler_pessoa(&P);
			       insere_pessoa_lista(&L, P);
		      break;
		   case 2:printf("Entre com o cod que deseja remover\n");
			       scanf("%d", &P.cod);
			       getchar();
			       remover_pessoa_lista(&L, &P);
			       if(P.cod==-1)
			         printf("Pessoa nao encontrada para remocao\n");
			        else {printf("Pessoa removida com sucesso: \n");
						  exibir_pessoa(P);
						 }
		      break;
		   case 3:
		      break;
		   case 4:
		      break;
		   case 5:  a = L.prim;
		            if(L.prim==L.ult)
		              printf("LISTA VAZIA - Exibir Lista\n");
		            else{while(a!=L.ult){
						   printf("#########  EXIBIR LISTA #############\n");
						   exibir_pessoa(a->prox->elem);
						   a = a->prox;
						  }
						  printf("#########  FIM EXIBIR LISTA #############\n");
						 }
		      break;
		   case 6:
		      break;
		   case 7: ler_pessoa2(&P);
			        empilhar_pessoa(&Pi, P);
		      break;
		   case 8:desempilhar_Pessoa(&Pi, &P);
			        if(P.cod == -1)
			          printf("Pilha vazia \n");
			         else{ 
			               printf("Pessoa que foi desempilhada\n");
			               exibir_pessoa2(P);
			             }
		      break;
		   case 9: ler_pessoa2(&P);
			         enfileirar_pessoa(&F, P);
		      break;
		   case 10:desenfileirar_pessoa(&F, &P);
			         if(P.cod==-1){
						 printf("A fila esta vazia\n");
					   }else{
						     printf("Pessoa que foi atendida na fila\n");
			                 exibir_pessoa2(P);
			                }
		      break;
		   case 11:printf("Obrigado por usar nosso sistema\n");
		      break;
		   default: printf("Entre com a opcao valida de 1..11\n");
			    break;
		   
	   }
   }while(op!=11);
 return 0;
}