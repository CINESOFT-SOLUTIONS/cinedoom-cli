#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define TAM 100

typedef struct {char cpf[15];
                char nome[40];
                char data_nasc[11];
                char tel_cliente[15];
                char cidade[40];
                } CLIENTE;

typedef struct {CLIENTE elem[TAM];
                int prim, ult, quantidade;
               }LISTAE;
               
 /* criar lista vazia
    inserir cliente na lista
    remover cliente da lista
    consultar cliente na lista
    exibir a lista
    exibir nome e cidade de cada cliente
    
  */
  int verifica_lista_vazia(LISTAE L) {
	  return(L.prim==L.ult);
  }
  
  int verifica_lista_cheia(LISTAE L) {
	  return(L.ult==TAM);
  }
  
  void criar_lista_vazia(LISTAE *l) {
    l->prim = l->ult = l->quantidade = 0;
  
  }
  
  void ler_cliente(CLIENTE *C) {
     printf("Entre com o CPF do Cliente\n");
     scanf("%s",C->cpf);
   //  getchar();
     printf("Entre com o nome do Cliente\n");
     fgets(C->nome, 40, stdin);
     printf("Entre com a data de Nascimento do Cliente\n");
     fgets(C->data_nasc, 11, stdin);
     printf("Entre com o Telefone do Cliente\n");
     fgets(C->tel_cliente, 15, stdin);
     printf("Entre com a cidade do Cliente\n");
     fgets(C->cidade, 40, stdin);
  }
  
  void insere_cliente_lista(LISTAE *l, CLIENTE x){
    int p, pa;
    
    if(verifica_lista_cheia(*l) ) 
       printf("A Lista esta cheia não consegue inserir\n");
     else {p = l->prim;
           while((p<l->ult)&&(strcmp(x.nome, l->elem[p].nome)==1))
              p++;
           if(p==l->ult) {
             l->elem[p] = x;
            } else { pa=l->ult;
                     while(pa>p){
                        l->elem[pa]=l->elem[pa-1];
                        pa--;
                      }
                      l->elem[p] = x;
                     }
              l->quantidade++;
              l->ult++;
           }       
     }
     
 void remove_cliente_lista(LISTAE *l, CLIENTE *x) {
	 int p, pa;
	 if(verifica_lista_vazia(*l))
	    printf("A Lista esta vazia - nao tem clientes para remover\n");
	 else{p=l->prim;
		  while((p<l->ult)&&(strcmp(x->nome, l->elem[p].nome)==1))
		     p++;
		  if((p==l->ult)||(strcmp(x->nome,l->elem[p].nome)!=0))
		     printf("O nome = %s nao se encontra na lista para remover\n",x->nome);
		   else if(p==l->ult-1)
		          { *x = l->elem[p];
				   }else {*x = l->elem[p];
					       pa = p;
					       while(pa<l->ult-1)
					        { l->elem[pa] = l->elem[pa+1];
							  pa++;
							 }
						 }
				 l->quantidade--;
				 l->ult--;
				}
 }

void exibe_cliente(CLIENTE c) {
	printf("++++++++++++++++inicio++++++++++++++\n");
	printf("CPF : %s\n",c.cpf);
	printf("NOME : %s\n",c.nome);
	printf("CIDADE: %s\n",c.cidade);
    printf("++++++++++++++++fim++++++++++++++\n");
}

void exibe_lista(LISTAE l) {
	int p;
	if(verifica_lista_vazia(l))
	  printf("A Lista esta vazia não tem cliente para exibir\n");
	else {p = l.prim;
		  printf("============= Lista de Clientes =============\n");
		 while(p<l.ult) {
			 exibe_cliente(l.elem[p]);
			 p++;
		 }
		 printf("============= Final da Lista  =============\n");
	}
}

int main() {
	LISTAE L;
	CLIENTE C;
	int opcao;
	criar_lista_vazia(&L);
	do {//MENU();
		scanf("%d", &opcao);
		switch (opcao) {
			case 1: ler_cliente(&C);
			        insere_cliente_lista(&L, C);
			   break;
			case 2: printf("Entre com o nome que deseja remover\n");
			        fgets(C.nome, 40, stdin);
			        remove_cliente_lista(&L, &C);
		            printf("CLIENTE A SER REMOVIDO:\n");
		            exibe_cliente(C);
			   break;
			case 3: printf("Entre com o nome que deseja consultar\n");
			        fgets(C.nome, 40, stdin);
			       // consulta_cliente_lista(L, C);
			   break;
			case 4: exibe_lista(L);
			   break;
			   
			case 5: //inverte_lista(L);
			   break;
	        default: printf("Entre com a opcao valida (1..6)\n");
	           break;
	        case 6:printf("Obrigado por usar nossos produtos - volte sempre\n");
	           break;
	      }
	      
	   }while(opcao!=6);
	return 0;
}