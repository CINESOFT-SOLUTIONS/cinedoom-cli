/*

PROVA 01 – Controle de imóveis e atendimento 
de clientes
Matricula: 202605511   Aluno: Kayque Vicente Silva
Matricula: 202600700    Aluno: Yury Nogueira de Oliveira Silva
Funcionalidade 1 – Lista linear estática (2,5 pontos)
Implemente uma lista linear estática para armazenar até 100 imóveis da imobiliária.
A função deverá receber os dados de um novo imóvel e inseri-lo na lista em ordem crescente de código,
não permitindo códigos duplicados.
Caso a lista esteja cheia, deverá ser apresentada uma mensagem de erro.
Funcionalidade 2 – Lista linear dinâmica (2,5 pontos)
Implemente uma lista simplesmente encadeada contendo os clientes da imobiliária.
Desenvolva uma função que remova um cliente da lista a partir do CPF informado, atualizando 
corretamente os encadeamentos e liberando a memória utilizada.
Funcionalidade 3 – Pilha estática (2,5 pontos)
A imobiliária mantém um histórico dos imóveis consultados por um corretor.
Implemente uma pilha estática com capacidade para 50 consultas. Desenvolva uma função que retire e 
apresente os dados do último imóvel consultado, obedecendo ao princípio LIFO.
Funcionalidade 4 – Fila dinâmica (2,5 pontos)
Os clientes que chegam à imobiliária são colocados em uma fila de atendimento.
Implemente uma função que retire o primeiro cliente da fila, apresente seus dados e atualize os 
ponteiros de início e fim da estrutura

*/

void inserirImovel(Imovel lista[], int *qtd, Imovel novo) {
    int i;

    if (*qtd == 100) {
        printf("Lista cheia!\n");
        return;
    }

    for (i = 0; i < *qtd; i++) {
        if (lista[i].codigo == novo.codigo) {
            printf("Codigo duplicado!\n");
            return;
        }
    }

    i = *qtd;

    while (i > 0 && lista[i - 1].codigo > novo.codigo) {
        lista[i] = lista[i - 1];
        i--;
    }

    lista[i] = novo;
    (*qtd)++;
}
