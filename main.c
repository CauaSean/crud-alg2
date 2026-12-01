#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct{
    char CPF[15], Tipo, Nome[50], Email[50], Tel[15];
}Pessoa;

typedef struct{
    char TipoC, NomeV[50];
    int IDVela;
    float Preco;
}Velas;

typedef struct{
    int IDVenda, IDVela, QntdVendida;
    float ValorT;
    char CPFC[15], Data[11];
}Vendas;

void *crescerVetor(void *vetor, int *capacidade, size_t tamElem);
void *encolherVetor(void *vetor, int qntd, int *capacidade, size_t tamElem);

void menuPessoa(Pessoa **pessoas, int *qntdPessoas, int *capPessoas, Vendas *vendas, int qntdVendas);
void menuVelas(Velas **velas, int *qntdVelas, int *capVelas, Vendas *vendas, int qntdVendas);
void menuVendas(Vendas **vendas, int *qntdVendas, int *capVendas, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas);
void listarPessoas(Pessoa p[], int qntd);
void listarVelas(Velas p[], int qntd);
void menuConsultaVendas(Vendas *vendas, int qntdVendas);
void menuRelatorios(Vendas *vendas, int qntdVendas, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas);

void cadastrarVenda(Vendas **ptrVendas, int *qntdVendas, int *capVendas, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas);
void alterarVenda(Vendas *vendas, int qntdVendas, Velas *velas, int qntdVelas);
void consultarVenda(Vendas *vendas, int qntdVendas);
void removerVenda(Vendas **ptrVendas, int *qntdVendas, int *capVendas);

void consultarVendasPorData(Vendas *vendas, int qntdVendas);
void consultarVendasPorCPF(Vendas *vendas, int qntdVendas);
void consultarVendasPorVela(Vendas *vendas, int qntdVendas);

void relatorioPorData(Vendas *vendas, int qntdVendas);
void relatorioPorCliente(Vendas *vendas, int qntdVendas, Pessoa *pessoas, int qntdPessoas);
void relatorioPorTipoCera(Vendas *vendas, int qntdVendas, Velas *velas, int qntdVelas);

int proximoIDVenda(Vendas *vendas, int qntdVendas);
int dataParaInt(char data[]);
void mostrarVenda(Vendas v);

void cadastrarPessoa(Pessoa **ptrPessoas, int *qntdPessoas, int *capPessoas);
void alterarPessoa(Pessoa *pessoas, int qntdPessoas);
void consultarPessoa(Pessoa *pessoas, int qntdPessoas);
void removerPessoa(Pessoa **ptrPessoas, int *qntdPessoas, int *capPessoas, Vendas *vendas, int qntdVendas);

void cadastrarVela(Velas **ptrVelas, int *qntdVelas, int *capVelas);
void alterarVela(Velas *velas, int qntdVelas);
void consultarVela(Velas *velas, int qntdVelas);
void removerVela(Velas **ptrVelas, int *qntdVelas, int *capVelas, Vendas *vendas, int qntdVendas);

int main(){
    int capPessoas = BLOCO, capVelas = BLOCO, capVendas = BLOCO;   
    int qntdPessoas = 0, qntdVelas = 0, qntdVendas = 0;            
    int opcao;

    Pessoa *pessoas = (Pessoa *) calloc(capPessoas, sizeof(Pessoa));
    Velas  *velas   = (Velas *)  calloc(capVelas,   sizeof(Velas));
    Vendas *vendas  = (Vendas *) calloc(capVendas,  sizeof(Vendas));

    if(pessoas == NULL || velas == NULL || vendas == NULL){
        printf("Erro: memoria insuficiente!\n");
        free(pessoas);   
        free(velas);
        free(vendas);
        return 1;
    }

    do{
        printf("========================================\n");
        printf("      SISTEMA DE VENDAS DE VELAS\n");
        printf("========================================\n");
        printf("1 - Gerenciar Pessoas\n");
        printf("2 - Gerenciar Velas\n");
        printf("3 - Gerenciar Vendas\n");
        printf("4 - Listar Pessoas\n");
        printf("5 - Listar Velas\n");
        printf("6 - Consultar Vendas\n");
        printf("7 - Relatorios\n");
        printf("8 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao){
        case 1:
            menuPessoa(&pessoas, &qntdPessoas, &capPessoas, vendas, qntdVendas);
            break;
        case 2:
            menuVelas(&velas, &qntdVelas, &capVelas, vendas, qntdVendas);
            break;
        case 3:
            menuVendas(&vendas, &qntdVendas, &capVendas, pessoas, qntdPessoas, velas, qntdVelas);
            break;
        case 4:
            listarPessoas(pessoas, qntdPessoas);
            break;
        case 5:
            listarVelas(velas, qntdVelas);
            break;
        case 6:
            menuConsultaVendas(vendas, qntdVendas);
            break;
        case 7:
            menuRelatorios(vendas, qntdVendas, pessoas, qntdPessoas, velas, qntdVelas);
            break;
        case 8:
            printf("Saindo do programa...\n");
            break;
        default:
            printf("Opcao invalida!\n");
            break;
        }
    }while(opcao != 8);

    free(pessoas);
    free(velas);
    free(vendas);
    pessoas = NULL;
    velas = NULL;
    vendas = NULL;

    return 0;
}

void *crescerVetor(void *vetor, int *capacidade, size_t tamElem)
{
    void *novo = realloc(vetor, (*capacidade + BLOCO) * tamElem);

    if(novo != NULL){
        *capacidade += BLOCO;
    }
    return novo;
}

void *encolherVetor(void *vetor, int qntd, int *capacidade, size_t tamElem)
{
    if(*capacidade > BLOCO && *capacidade - qntd >= BLOCO){
        void *novo = realloc(vetor, (*capacidade - BLOCO) * tamElem);

        if(novo != NULL){
            *capacidade -= BLOCO;
            return novo;
        }
    }
    return vetor;
}

void menuPessoa(Pessoa **pessoas, int *qntdPessoas, int *capPessoas, Vendas *vendas, int qntdVendas)
{
    int opcao;

    do
    {
        printf("\n========================================\n");
        printf("          GERENCIAR PESSOAS\n");
        printf("========================================\n");
        printf("1 - Cadastrar pessoa\n");
        printf("2 - Alterar pessoa\n");
        printf("3 - Consultar pessoa\n");
        printf("4 - Remover pessoa\n");
        printf("5 - Voltar\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch(opcao)
        {
            case 1:
                cadastrarPessoa(pessoas, qntdPessoas, capPessoas);
                break;
            case 2:
                alterarPessoa(*pessoas, *qntdPessoas);
                break;
            case 3:
                consultarPessoa(*pessoas, *qntdPessoas);
                break;
            case 4:
                removerPessoa(pessoas, qntdPessoas, capPessoas, vendas, qntdVendas);
                break;
            case 5:
                printf("\nVoltando...\n");
                break;
            default:
                printf("\nOpcao invalida!\n");
                break;
        }

    } while(opcao != 5);
}

void menuVelas(Velas **velas, int *qntdVelas, int *capVelas, Vendas *vendas, int qntdVendas)
{
    int opcao;

    do
    {
        printf("\n========================================\n");
        printf("          GERENCIAR VELAS\n");
        printf("========================================\n");
        printf("1 - Cadastrar vela\n");
        printf("2 - Alterar vela\n");
        printf("3 - Consultar vela\n");
        printf("4 - Remover vela\n");
        printf("5 - Voltar\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch(opcao)
        {
            case 1:
                cadastrarVela(velas, qntdVelas, capVelas);
                break;
            case 2:
                alterarVela(*velas, *qntdVelas);
                break;
            case 3:
                consultarVela(*velas, *qntdVelas);
                break;
            case 4:
                removerVela(velas, qntdVelas, capVelas, vendas, qntdVendas);
                break;
            case 5:
                printf("\nVoltando...\n");
                break;
            default:
                printf("\nOpcao invalida!\n");
                break;
        }

    } while(opcao != 5);
}
void menuVendas(Vendas **vendas, int *qntdVendas, int *capVendas, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas)
{
    int opcao;

    do
    {
        printf("\n========================================\n");
        printf("          GERENCIAR VENDAS\n");
        printf("========================================\n");
        printf("1 - Cadastrar venda\n");
        printf("2 - Alterar venda\n");
        printf("3 - Consultar venda\n");
        printf("4 - Remover venda\n");
        printf("5 - Voltar\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch(opcao)
        {
            case 1:
                cadastrarVenda(vendas, qntdVendas, capVendas, pessoas, qntdPessoas, velas, qntdVelas);
                break;

            case 2:
                alterarVenda(*vendas, *qntdVendas, velas, qntdVelas);
                break;

            case 3:
                consultarVenda(*vendas, *qntdVendas);
                break;

            case 4:
                removerVenda(vendas, qntdVendas, capVendas);
                break;

            case 5:
                printf("\nVoltando...\n");
                break;

            default:
                printf("\nOpcao invalida!\n");
                break;
        }

    } while(opcao != 5);
}
void listarPessoas(Pessoa p[], int qntd)
{
    if(qntd == 0){
        printf("Nenhuma pessoa cadastrada\n");
    }
    else{
        for(int i = 0; i < qntd; i++)
        {
            printf("\nPessoa %d\n", i + 1); 
            printf("CPF: %s\n", p[i].CPF);
            printf("Tipo: %c\n", p[i].Tipo);
            printf("Nome: %s\n", p[i].Nome);
            printf("Email: %s\n", p[i].Email);
            printf("Telefone: %s\n", p[i].Tel);
        }
    }
}
void listarVelas(Velas p[], int qntd)
{
    if(qntd == 0){
        printf("Nenhuma vela cadastrada\n");
    }
    else{
        for(int i = 0; i < qntd; i++)
        {
            printf("\nVela %d\n", i + 1);
            printf("Tipo de Cera: %c\n", p[i].TipoC);
            printf("Nome: %s\n", p[i].NomeV);
            printf("ID da Vela: %d\n", p[i].IDVela);
            printf("Preco: %.2f\n", p[i].Preco);
        }
    }
}
void menuConsultaVendas(Vendas *vendas, int qntdVendas)
{
    int opcao;

    do
    {
        printf("\n========================================\n");
        printf("          CONSULTA DE VENDAS\n");
        printf("========================================\n");
        printf("1 - Consultar por Data da Compra\n");
        printf("2 - Consultar por CPF do Cliente\n");
        printf("3 - Consultar por ID da Vela\n");
        printf("4 - Voltar\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch(opcao)
        {
            case 1:
                consultarVendasPorData(vendas, qntdVendas);
                break;

            case 2:
                consultarVendasPorCPF(vendas, qntdVendas);
                break;

            case 3:
                consultarVendasPorVela(vendas, qntdVendas);
                break;

            case 4:
                printf("\nVoltando...\n");
                break;

            default:
                printf("\nOpcao invalida!\n");
                break;
        }

    } while(opcao != 4);
}
void menuRelatorios(Vendas *vendas, int qntdVendas, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas)
{
    int opcao;

    do
    {
        printf("\n========================================\n");
        printf("              RELATORIOS\n");
        printf("========================================\n");
        printf("1 - Vendas a partir de uma data\n");
        printf("2 - Compras por cliente\n");
        printf("3 - Vendas por tipo de cera\n");
        printf("4 - Voltar\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch(opcao)
        {
            case 1:
                relatorioPorData(vendas, qntdVendas);
                break;

            case 2:
                relatorioPorCliente(vendas, qntdVendas, pessoas, qntdPessoas);
                break;

            case 3:
                relatorioPorTipoCera(vendas, qntdVendas, velas, qntdVelas);
                break;

            case 4:
                printf("\nVoltando...\n");
                break;

            default:
                printf("\nOpcao invalida!\n");
                break;
        }

    } while(opcao != 4);
}

void cadastrarPessoa(Pessoa **ptrPessoas, int *qntdPessoas, int *capPessoas)
{
    Pessoa *pessoas = *ptrPessoas;
    int pos = *qntdPessoas;
    char cpf[15];

    printf("Digite o CPF sem tracos '-' e pontos '.' (ex: 12345678900): ");
    while(1){
        scanf(" %14s", cpf);
        if(strlen(cpf)!=11){
            printf("CPF invalido!\nDigite novamente: ");
        }else break;
    }

    for(int i = 0; i < *qntdPessoas; i++){
        if(strcmp(pessoas[i].CPF, cpf) == 0){
            printf("CPF ja cadastrado!\n");
            return;
        }
    }

    if(*qntdPessoas == *capPessoas){
        Pessoa *novo = (Pessoa *) crescerVetor(pessoas, capPessoas, sizeof(Pessoa));
        if(novo == NULL){
            printf("Memoria insuficiente: pessoa nao cadastrada!\n");
            return;
        }
        *ptrPessoas = pessoas = novo;
        printf("(memoria ampliada: agora cabem %d pessoas)\n", *capPessoas);
    }

    strcpy(pessoas[pos].CPF, cpf);

    printf("Digite o tipo da pessoa (C - Cliente, V - Vendedor):");
    while(1){
        scanf(" %c", &pessoas[pos].Tipo);
        if(pessoas[pos].Tipo=='C' || pessoas[pos].Tipo=='V'){
            break;
        }else{
            printf("Tipo de pessoa invalido\nDigite novamente: ");
        }
    }
    printf("Digite o nome: ");
    scanf(" %49[^\n]", pessoas[pos].Nome);

    printf("Digite o email: ");
    scanf(" %49s", pessoas[pos].Email);

    printf("Digite o telefone sem carateres especias e espacos (ex: 00123456789): ");
    while(1){
        scanf(" %14s", pessoas[pos].Tel);
        if(strlen(pessoas[pos].Tel)<11){
            printf("Numero invalido!\nDigite novamente: ");
        }else break;
    }
    (*qntdPessoas)++;
    printf("Pessoa cadastrada com sucesso!\n");
}

void alterarPessoa(Pessoa *pessoas, int qntdPessoas)
{
    char cpf[15];

    if(qntdPessoas == 0){
        printf("Nenhuma pessoa cadastrada!\n");
        return;
    }

    printf("Digite o CPF da pessoa sem tracos '-' e pontos '.' (ex: 12345678900): ");
    while(1){
        scanf(" %14s", cpf);
        if(strlen(cpf)!=11){
            printf("CPF invalido!\nDigite novamente: ");
        }else break;
    }

    for(int i = 0; i < qntdPessoas; i++){
        if(strcmp(pessoas[i].CPF, cpf) == 0){

            printf("Digite o novo tipo (C - Cliente, V - Vendedor): ");
            while(1){
                scanf(" %c", &pessoas[i].Tipo);
                if(pessoas[i].Tipo=='C' || pessoas[i].Tipo=='V'){
                    break;
                }else{
                    printf("Tipo de pessoa invalido!\nDigite novamente: ");
                }
            }
            printf("Digite o novo nome: ");
            scanf(" %49[^\n]", pessoas[i].Nome);

            printf("Digite o novo email: ");
            scanf(" %49s", pessoas[i].Email);

            printf("Digite o novo telefone sem caracteres especiais e espacos (ex: 00123456789): ");
            while(1){
                scanf(" %14s", pessoas[i].Tel);
                if(strlen(pessoas[i].Tel)!=11){
                    printf("Telefone invalido!\nDigite novamente: ");
                }else break;
            }
            printf("Pessoa alterada com sucesso!\n");
            return;
        }
    }
    printf("Pessoa nao encontrada!\n");
}

void consultarPessoa(Pessoa *pessoas, int qntdPessoas)
{
    char cpf[15];

    if(qntdPessoas == 0){
        printf("Nenhuma pessoa cadastrada!\n");
        return;
    }
    printf("Digite o CPF da pessoa sem tracos '-' e pontos '.' (ex: 12345678900): ");
    while(1){
        scanf(" %14s", cpf);
        if(strlen(cpf)!=11){
            printf("CPF invalido!\nDigite novamente: ");
        }else break;
    }
    for(int i = 0; i < qntdPessoas; i++){
        if(strcmp(pessoas[i].CPF, cpf) == 0){

            printf("\nCPF: %s\n", pessoas[i].CPF);
            printf("Tipo: %c\n", pessoas[i].Tipo);
            printf("Nome: %s\n", pessoas[i].Nome);
            printf("Email: %s\n", pessoas[i].Email);
            printf("Telefone: %s\n", pessoas[i].Tel);

            return;
        }
    }
    printf("Pessoa nao encontrada!\n");
}

void removerPessoa(Pessoa **ptrPessoas, int *qntdPessoas, int *capPessoas, Vendas *vendas, int qntdVendas)
{
    Pessoa *pessoas = *ptrPessoas;
    char cpf[15];
    int pos = -1;  

    if(*qntdPessoas == 0){
        printf("Nenhuma pessoa cadastrada!\n");
        return;
    }
    printf("Digite o CPF da pessoa sem tracos '-' e pontos '.' (ex: 12345678900): ");
    while(1){
        scanf(" %14s", cpf);
        if(strlen(cpf)!=11){
            printf("CPF invalido!\nDigite novamente: ");
        }else break;
    }
    for(int i = 0; i < *qntdPessoas; i++){
        if(strcmp(pessoas[i].CPF, cpf) == 0){
            pos = i;
            break;
        }
    }
    if(pos == -1){
        printf("Pessoa nao encontrada!\n");
        return;
    }
    for(int i = 0; i < qntdVendas; i++){
        if(strcmp(vendas[i].CPFC, cpf) == 0){
            printf("Nao e possivel remover: pessoa possui vendas!\n");
            return;
        }
    }
    for(int i = pos; i < *qntdPessoas - 1; i++){
        pessoas[i] = pessoas[i + 1];
    }

    (*qntdPessoas)--;


    *ptrPessoas = (Pessoa *) encolherVetor(pessoas, *qntdPessoas, capPessoas, sizeof(Pessoa));

    printf("Pessoa removida com sucesso!\n");
}

void cadastrarVela(Velas **ptrVelas, int *qntdVelas, int *capVelas)
{
    Velas *velas = *ptrVelas;
    int pos = *qntdVelas, id;

    printf("Digite o ID da vela: ");
    while(1){
        scanf("%d", &id);
        if(id>=0){
            break;
        }else{
            printf("ID invalido!\nDigite novamente: ");
        }
    }
    for(int i = 0; i < *qntdVelas; i++){
        if(velas[i].IDVela == id){
            printf("ID ja cadastrado!\n");
            return;
        }
    }

    if(*qntdVelas == *capVelas){
        Velas *novo = (Velas *) crescerVetor(velas, capVelas, sizeof(Velas));
        if(novo == NULL){
            printf("Memoria insuficiente: vela nao cadastrada!\n");
            return;
        }
        *ptrVelas = velas = novo;
        printf("(memoria ampliada: agora cabem %d velas)\n", *capVelas);
    }

    velas[pos].IDVela = id;

    printf("Digite o tipo de cera (P - Parafina, S - Soja, A - Abelha): ");
    while(1){
        scanf(" %c", &velas[pos].TipoC);
        if(velas[pos].TipoC=='P' || velas[pos].TipoC=='S' || velas[pos].TipoC=='A'){
            break;
        }else{
            printf("Tipo de cera invalido!\nDigite novamente: ");
        }
    }

    printf("Digite o nome da vela: ");
    scanf(" %49[^\n]", velas[pos].NomeV);

    printf("Digite o preco: ");
    while(1){
        scanf("%f", &velas[pos].Preco);
        if(velas[pos].Preco <= 0){
            printf("Preco invalido!\nDigite novamente: ");
        }else break;
    }
    
    (*qntdVelas)++;
    printf("Vela cadastrada com sucesso!\n");
}

void alterarVela(Velas *velas, int qntdVelas)
{
    int id;
    float novoPreco;

    if(qntdVelas == 0){
        printf("Nenhuma vela cadastrada!\n");
        return;
    }
    printf("Digite o ID da vela: ");
    while(1){
        scanf("%d", &id);
        if(id>=0){
            break;
        }else{
            printf("ID invalido!\nDigite novamente: ");
        }
    }
    for(int i = 0; i < qntdVelas; i++){
        if(velas[i].IDVela == id){

            printf("Digite o novo preco: ");
            while(1){
                scanf("%f", &novoPreco);
                if(novoPreco <= 0){
                    printf("Preco invalido!\nDigite novamente: ");
                }else break;
            }
            

            printf("Digite o novo tipo de cera (P - Parafina, S - Soja, A - Abelha): ");
            while(1){
                scanf(" %c", &velas[i].TipoC);
                if(velas[i].TipoC=='P' || velas[i].TipoC=='S' || velas[i].TipoC=='A'){
                    break;
                }else{
                    printf("Tipo de cera invalido!\nDigite novamente: ");
                }
            }

            printf("Digite o novo nome: ");
            scanf(" %49[^\n]", velas[i].NomeV);

            velas[i].Preco = novoPreco;

            printf("Vela alterada com sucesso!\n");
            return;
        }
    }
    printf("Vela nao encontrada!\n");
}

void consultarVela(Velas *velas, int qntdVelas)
{
    int id;
    if(qntdVelas == 0){
        printf("Nenhuma vela cadastrada!\n");
        return;
    }
    printf("Digite o ID da vela: ");
    while(1){
        scanf("%d", &id);
        if(id>=0){
            break;
        }else{
            printf("ID invalido!\nDigite novamente: ");
        }
    }
    for(int i = 0; i < qntdVelas; i++){
        if(velas[i].IDVela == id){

            printf("\nID: %d\n", velas[i].IDVela);
            printf("Tipo de cera: %c\n", velas[i].TipoC);
            printf("Nome: %s\n", velas[i].NomeV);
            printf("Preco: %.2f\n", velas[i].Preco);

            return;
        }
    }
    printf("Vela nao encontrada!\n");
}

void removerVela(Velas **ptrVelas, int *qntdVelas, int *capVelas, Vendas *vendas, int qntdVendas)
{
    Velas *velas = *ptrVelas;
    int id, pos = -1;

    if(*qntdVelas == 0){
        printf("Nenhuma vela cadastrada!\n");
        return;
    }
    printf("Digite o ID da vela a remover: ");
    while(1){
        scanf("%d", &id);
        if(id>=0){
            break;
        }else{
            printf("ID invalido!\nDigite novamente: ");
        }
    }
    for(int i = 0; i < *qntdVelas; i++){
        if(velas[i].IDVela == id){
            pos = i;
            break;
        }
    }
    if(pos == -1){
        printf("Vela nao encontrada!\n");
        return;
    }
    for(int i = 0; i < qntdVendas; i++){
        if(vendas[i].IDVela == id){
            printf("Nao e possivel remover: vela possui vendas!\n");
            return;
        }
    }
    for(int i = pos; i < *qntdVelas - 1; i++){
        velas[i] = velas[i + 1];
    }
    (*qntdVelas)--;

    *ptrVelas = (Velas *) encolherVetor(velas, *qntdVelas, capVelas, sizeof(Velas));

    printf("Vela removida com sucesso!\n");
}

int proximoIDVenda(Vendas *vendas, int qntdVendas)
{
    int maior = 0;

    for(int i = 0; i < qntdVendas; i++){
        if(vendas[i].IDVenda > maior){
            maior = vendas[i].IDVenda;
        }
    }

    return maior + 1;
}

int dataParaInt(char data[])
{
    int d = 0, m = 0, a = 0;

    sscanf(data, "%d/%d/%d", &d, &m, &a);

    return a * 10000 + m * 100 + d;
}

void mostrarVenda(Vendas v)
{
    printf("\nID da Venda: %d\n", v.IDVenda);
    printf("Data: %s\n", v.Data);
    printf("CPF do Cliente: %s\n", v.CPFC);
    printf("ID da Vela: %d\n", v.IDVela);
    printf("Quantidade: %d\n", v.QntdVendida);
    printf("Valor Total: R$ %.2f\n", v.ValorT);
}

void cadastrarVenda(Vendas **ptrVendas, int *qntdVendas, int *capVendas, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas)
{
    Vendas *vendas = *ptrVendas;
    Vendas v;
    int posCliente = -1, posVela = -1;

    printf("Digite o CPF do cliente sem tracos '-' e pontos '.' (ex: 12345678900): ");
    while(1){
        scanf(" %14s", v.CPFC);
        if(strlen(v.CPFC)!=11){
            printf("CPF invalido\nDigite novamente: ");
        }else break;
    }
    for(int i = 0; i < qntdPessoas; i++){
        if(strcmp(pessoas[i].CPF, v.CPFC) == 0){
            posCliente = i;
            break;
        }
    }

    if(posCliente == -1){
        printf("Cliente nao cadastrado!\n");
        return;
    }

    printf("Digite o ID da vela: ");
    while(1){
        scanf("%d", &v.IDVela);
        if(v.IDVela>=0){
            break;
        }else{
            printf("ID invalido!\nDigite novamente: ");
        }
    }
    posVela = -1;

    for(int i = 0; i < qntdVelas; i++){
        if(velas[i].IDVela == v.IDVela){
            posVela = i;
            break;
        }
    }

    if(posVela == -1){
        printf("Vela nao cadastrada!\n");
        return;
    }

    printf("Digite a quantidade: ");
    while(1){
        scanf("%d", &v.QntdVendida);
        if(v.QntdVendida<=0){
            printf("Quantidade invalida!\nDigite novamente: ");
        }else break;
    }

    printf("Digite a data (dd/mm/aaaa): ");
    while(1){
        scanf(" %10s", v.Data);
        if(strlen(v.Data)!=10){
            printf("Data invalida!\nDigite novamente: ");
        }else break;
    }
    v.IDVenda = proximoIDVenda(vendas, *qntdVendas);
    v.ValorT = velas[posVela].Preco * v.QntdVendida;

    if(*qntdVendas == *capVendas){
        Vendas *novo = (Vendas *) crescerVetor(vendas, capVendas, sizeof(Vendas));
        if(novo == NULL){
            printf("Memoria insuficiente: venda nao cadastrada!\n");
            return;
        }
        *ptrVendas = vendas = novo;
        printf("(memoria ampliada: agora cabem %d vendas)\n", *capVendas);
    }

    vendas[*qntdVendas] = v;

    (*qntdVendas)++;

    printf("Venda cadastrada! ID: %d | Total: R$ %.2f\n", v.IDVenda, v.ValorT);
}

void alterarVenda(Vendas *vendas, int qntdVendas, Velas *velas, int qntdVelas)
{
    int id, qntd;
    int posVenda = -1, posVela = -1;

    if(qntdVendas == 0){
        printf("Nenhuma venda cadastrada!\n");
        return;
    }

    printf("Digite o ID da venda: ");
    while(1){
        scanf("%d", &id);
        if(id>=0){
            break;
        }else{
            printf("ID invalido\nDigite novamente: ");
        }
    }
    for(int i = 0; i < qntdVendas; i++){
        if(vendas[i].IDVenda == id){
            posVenda = i;
            break;
        }
    }

    if(posVenda == -1){
        printf("Venda nao encontrada!\n");
        return;
    }

    printf("Digite a nova quantidade: ");
    while(1){
        scanf("%d", &qntd);
        if(qntd<=0){
            printf("Quantidade invalida!\nDigite novamente: ");
        }else break;
    }

    printf("Digite a nova data (dd/mm/aaaa): ");
    while(1){
        scanf(" %10s", vendas[posVenda].Data);
        if(strlen(vendas[posVenda].Data)!=10){
            printf("Data invalida\nDigite novamente: ");
        }else break;
    }
    for(int i = 0; i < qntdVelas; i++){
        if(velas[i].IDVela == vendas[posVenda].IDVela){
            posVela = i;
            break;
        }
    }

    if(posVela == -1){
        printf("Vela nao encontrada!\n");
        return;
    }

    vendas[posVenda].QntdVendida = qntd;
    vendas[posVenda].ValorT = velas[posVela].Preco * qntd;

    printf("Venda alterada! Novo total: R$ %.2f\n", vendas[posVenda].ValorT);
}

void consultarVenda(Vendas *vendas, int qntdVendas)
{
    int id;

    if(qntdVendas == 0){
        printf("Nenhuma venda cadastrada!\n");
        return;
    }

    printf("Digite o ID da venda: ");
    while(1){
        scanf("%d", &id);
        if(id>=0){
            break;
        }else{
            printf("ID invalido\nDigite novamente: ");
        }
    }
    for(int i = 0; i < qntdVendas; i++){
        if(vendas[i].IDVenda == id){
            mostrarVenda(vendas[i]);
            return;
        }
    }

    printf("Venda nao encontrada!\n");
}

void removerVenda(Vendas **ptrVendas, int *qntdVendas, int *capVendas)
{
    Vendas *vendas = *ptrVendas;
    int id, pos = -1;

    if(*qntdVendas == 0){
        printf("Nenhuma venda cadastrada!\n");
        return;
    }

    printf("Digite o ID da venda a remover: ");
    while(1){
        scanf("%d", &id);
        if(id>=0){
            break;
        }else{
            printf("ID invalido\nDigite novamente: ");
        }
    }
    for(int i = 0; i < *qntdVendas; i++){
        if(vendas[i].IDVenda == id){
            pos = i;
            break;
        }
    }

    if(pos == -1){
        printf("Venda nao encontrada!\n");
        return;
    }

    for(int i = pos; i < *qntdVendas - 1; i++){
        vendas[i] = vendas[i + 1];
    }

    (*qntdVendas)--;

    *ptrVendas = (Vendas *) encolherVetor(vendas, *qntdVendas, capVendas, sizeof(Vendas));

    printf("Venda removida com sucesso!\n");
}

void consultarVendasPorData(Vendas *vendas, int qntdVendas)
{
    char data[11];
    int achou = 0;

    if(qntdVendas == 0){
        printf("Nenhuma venda cadastrada!\n");
        return;
    }

    printf("Digite a data (dd/mm/aaaa): ");
    while(1){
        scanf(" %10s", data);
        if(strlen(data)!=10){
            printf("Data invalida\nDigite novamente: ");
        }else break;
    }
    for(int i = 0; i < qntdVendas; i++){
        if(strcmp(vendas[i].Data, data) == 0){
            mostrarVenda(vendas[i]);
            achou = 1;
        }
    }

    if(achou == 0){
        printf("Nenhuma venda nessa data.\n");
    }
}

void consultarVendasPorCPF(Vendas *vendas, int qntdVendas)
{
    char cpf[15];
    int achou = 0;

    if(qntdVendas == 0){
        printf("Nenhuma venda cadastrada!\n");
        return;
    }

    printf("Digite o CPF do cliente sem tracos '-' e pontos '.' (ex: 12345678900): ");
    while(1){
        scanf(" %14s", cpf);
        if(strlen(cpf)!=11){
            printf("CPF invalido!\nDigite novamente: ");
        }else break;
    }
    for(int i = 0; i < qntdVendas; i++){
        if(strcmp(vendas[i].CPFC, cpf) == 0){
            mostrarVenda(vendas[i]);
            achou = 1;
        }
    }

    if(achou == 0){
        printf("Nenhuma venda para esse CPF.\n");
    }
}

void consultarVendasPorVela(Vendas *vendas, int qntdVendas)
{
    int id, achou = 0;

    if(qntdVendas == 0){
        printf("Nenhuma venda cadastrada!\n");
        return;
    }

    printf("Digite o ID da vela: ");
    while(1){
        scanf("%d", &id);
        if(id>=0){
            break;
        }else{
            printf("ID invalido\nDigite novamente: ");
        }
    }
    for(int i = 0; i < qntdVendas; i++){
        if(vendas[i].IDVela == id){
            mostrarVenda(vendas[i]);
            achou = 1;
        }
    }

    if(achou == 0){
        printf("Nenhuma venda para essa vela.\n");
    }
}

void relatorioPorData(Vendas *vendas, int qntdVendas)
{
    char data[11];
    int achou = 0;
    float total = 0;

    if(qntdVendas == 0){
        printf("Nenhuma venda cadastrada!\n");
        return;
    }

    printf("Digite a data inicial (dd/mm/aaaa): ");
    while(1){
        scanf(" %10s", data);
        if(strlen(data)!=10){
            printf("Data invalida!\nDigite novamente: ");
        }else break;
    }
    for(int i = 0; i < qntdVendas; i++){
        if(dataParaInt(vendas[i].Data) >= dataParaInt(data)){
            mostrarVenda(vendas[i]);
            total += vendas[i].ValorT;
            achou = 1;
        }
    }

    if(achou == 0){
        printf("Nenhuma venda a partir dessa data.\n");
    }
    else{
        printf("\nTotal vendido: R$ %.2f\n", total);
    }
}

void relatorioPorCliente(Vendas *vendas, int qntdVendas, Pessoa *pessoas, int qntdPessoas)
{
    char cpf[15];
    int achou = 0, pos = -1;
    float total = 0;

    if(qntdVendas == 0){
        printf("Nenhuma venda cadastrada!\n");
        return;
    }

    printf("Digite o CPF do cliente sem tracos '-' e pontos '.' (ex: 12345678900): ");
    while(1){
        scanf(" %14s", cpf);
        if(strlen(cpf)!=11){
            printf("CPF invalido!\nDigite novamente: ");
        }else break;
    }
    for(int i = 0; i < qntdPessoas; i++){
        if(strcmp(pessoas[i].CPF, cpf) == 0){
            pos = i;
            break;
        }
    }

    if(pos == -1){
        printf("Cliente nao encontrado!\n");
        return;
    }

    printf("\nCompras de %s\n", pessoas[pos].Nome);

    for(int i = 0; i < qntdVendas; i++){
        if(strcmp(vendas[i].CPFC, cpf) == 0){
            mostrarVenda(vendas[i]);
            total += vendas[i].ValorT;
            achou = 1;
        }
    }

    if(achou == 0){
        printf("Esse cliente nao tem compras.\n");
    }
    else{
        printf("\nTotal comprado: R$ %.2f\n", total);
    }
}

void relatorioPorTipoCera(Vendas *vendas, int qntdVendas, Velas *velas, int qntdVelas)
{
    char tipo;
    int achou = 0;
    float total = 0;

    if(qntdVendas == 0){
        printf("Nenhuma venda cadastrada!\n");
        return;
    }

    printf("Digite o tipo de cera (P - Parafina, S - Soja, A - Abelha): ");
    while(1){
        scanf(" %c", &tipo);
        if(tipo=='P' || tipo=='S' || tipo=='A'){
            break;
        }else{
            printf("Tipo de cera invalido!\nDigite novamente: ");
        }
    }
    for(int i = 0; i < qntdVendas; i++){
        for(int j = 0; j < qntdVelas; j++){
            if(velas[j].IDVela == vendas[i].IDVela && velas[j].TipoC == tipo){
                mostrarVenda(vendas[i]);
                total += vendas[i].ValorT;
                achou = 1;
                break;
            }
        }
    }

    if(achou == 0){
        printf("Nenhuma venda com esse tipo de cera.\n");
    }
    else{
        printf("\nTotal vendido: R$ %.2f\n", total);
    }
} 