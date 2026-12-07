#include <stdio.h>
#include <stdlib.h>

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

void *crescerVetor(void *vetor, int *capacidade, int tamElem);
void *encolherVetor(void *vetor, int qntd, int *capacidade, int tamElem);
void *carregarVetor(const char *nomeArq, int *qntd, int *capacidade, int tamElem);
int salvarVetor(const char *nomeArq, void *vetor, int qntd, int tamElem);

void menuPessoa(Pessoa **pessoas, int *qntdPessoas, int *capPessoas, Vendas *vendas, int qntdVendas);
void menuVelas(Velas **velas, int *qntdVelas, int *capVelas, Vendas *vendas, int qntdVendas);
void menuVendas(Vendas **vendas, int *qntdVendas, int *capVendas, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas);
void listarPessoas(Pessoa p[], int qntd);
void listarVelas(Velas p[], int qntd);
void menuConsultaVendas(Vendas *vendas, int qntdVendas, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas);
void menuRelatorios(Vendas *vendas, int qntdVendas, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas);

void cadastrarVenda(Vendas **ptrVendas, int *qntdVendas, int *capVendas, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas);
void alterarVenda(Vendas *vendas, int qntdVendas, Velas *velas, int qntdVelas);
void consultarVenda(Vendas *vendas, int qntdVendas, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas);
void removerVenda(Vendas **ptrVendas, int *qntdVendas, int *capVendas);

void consultarVendasPorData(Vendas *vendas, int qntdVendas, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas);
void consultarVendasPorCPF(Vendas *vendas, int qntdVendas, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas);
void consultarVendasPorVela(Vendas *vendas, int qntdVendas, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas);

void relatorioPorData(Vendas *vendas, int qntdVendas, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas);
void relatorioPorCliente(Vendas *vendas, int qntdVendas, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas);
void relatorioPorTipoCera(Vendas *vendas, int qntdVendas, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas);

int proximoIDVenda(Vendas *vendas, int qntdVendas);
int lerInt(void);
float lerFloat(void);
void limparLinha(void);
int meuStrlen(char s[]);
int meuStrcmp(char a[], char b[]);
void meuStrcpy(char destino[], char origem[]);
int dataSoDigitos(char data[]);
void separarData(char data[], int *d, int *m, int *a);
int dataParaInt(char data[]);
void lerDataValida(char data[]);
void mostrarVenda(Vendas v, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas);
void gravarVendaRelatorio(FILE *arq, Vendas v, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas);
int buscarPessoa(Pessoa *pessoas, int qntdPessoas, char cpf[]);
int buscarVela(Velas *velas, int qntdVelas, int id);
const char *nomeCera(char tipo);

void cadastrarPessoa(Pessoa **ptrPessoas, int *qntdPessoas, int *capPessoas);
void alterarPessoa(Pessoa *pessoas, int qntdPessoas, Vendas *vendas, int qntdVendas);
void consultarPessoa(Pessoa *pessoas, int qntdPessoas);
void removerPessoa(Pessoa **ptrPessoas, int *qntdPessoas, int *capPessoas, Vendas *vendas, int qntdVendas);

void cadastrarVela(Velas **ptrVelas, int *qntdVelas, int *capVelas);
void alterarVela(Velas *velas, int qntdVelas);
void consultarVela(Velas *velas, int qntdVelas);
void removerVela(Velas **ptrVelas, int *qntdVelas, int *capVelas, Vendas *vendas, int qntdVendas);

int main(){
    int capPessoas, capVelas, capVendas;
    int qntdPessoas, qntdVelas, qntdVendas;
    int opcao;

    Pessoa *pessoas = (Pessoa *) carregarVetor("pessoas.bin", &qntdPessoas, &capPessoas, sizeof(Pessoa));
    Velas  *velas   = (Velas *)  carregarVetor("velas.bin",   &qntdVelas,   &capVelas,   sizeof(Velas));
    Vendas *vendas  = (Vendas *) carregarVetor("vendas.bin",  &qntdVendas,  &capVendas,  sizeof(Vendas));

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
        opcao = lerInt();

        switch(opcao){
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
            menuConsultaVendas(vendas, qntdVendas, pessoas, qntdPessoas, velas, qntdVelas);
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

    if(!salvarVetor("pessoas.bin", pessoas, qntdPessoas, sizeof(Pessoa)) ||
       !salvarVetor("velas.bin",   velas,   qntdVelas,   sizeof(Velas))  ||
       !salvarVetor("vendas.bin",  vendas,  qntdVendas,  sizeof(Vendas))){
        printf("Erro ao salvar os dados nos arquivos!\n");
    }

    free(pessoas);
    free(velas);
    free(vendas);
    pessoas = NULL;
    velas = NULL;
    vendas = NULL;

    return 0;
}

void *crescerVetor(void *vetor, int *capacidade, int tamElem){
    const int BLOCO = 5;
    void *novo = realloc(vetor, (*capacidade + BLOCO) * tamElem);

    if(novo != NULL){
        *capacidade += BLOCO;
    }
    return novo;
}

void *encolherVetor(void *vetor, int qntd, int *capacidade, int tamElem){
    const int BLOCO = 5;
    if(*capacidade > BLOCO && *capacidade - qntd >= BLOCO){
        void *novo = realloc(vetor, (*capacidade - BLOCO) * tamElem);

        if(novo != NULL){
            *capacidade -= BLOCO;
            return novo;
        }
    }
    return vetor;
}

void *carregarVetor(const char *nomeArq, int *qntd, int *capacidade, int tamElem){
    const int BLOCO = 5;
    FILE *arq = fopen(nomeArq, "rb");
    void *vetor;
    *qntd = 0;

    if(arq != NULL){
        fseek(arq, 0, SEEK_END);
        *qntd = (int)(ftell(arq) / (long)tamElem);
        rewind(arq);
    }

    *capacidade = *qntd + BLOCO;
    vetor = calloc(*capacidade, tamElem);

    if(vetor != NULL && arq != NULL){
        if((int)fread(vetor, tamElem, *qntd, arq) != *qntd){
            printf("Aviso: %s esta corrompido, dados nao carregados.\n", nomeArq);
            *qntd = 0;
        }
    }

    if(arq != NULL){
        fclose(arq);
    }
    return vetor;
}

int salvarVetor(const char *nomeArq, void *vetor, int qntd, int tamElem){
    FILE *arq = fopen(nomeArq, "wb");

    if(arq == NULL){
        return 0;
    }

    if(qntd > 0 && (int)fwrite(vetor, tamElem, qntd, arq) != qntd){
        fclose(arq);
        return 0;
    }

    fclose(arq);
    return 1;
}

void menuPessoa(Pessoa **pessoas, int *qntdPessoas, int *capPessoas, Vendas *vendas, int qntdVendas){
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
        opcao = lerInt();

        switch(opcao){
            case 1:
                cadastrarPessoa(pessoas, qntdPessoas, capPessoas);
                break;
            case 2:
                alterarPessoa(*pessoas, *qntdPessoas, vendas, qntdVendas);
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

    }while(opcao != 5);
}

void menuVelas(Velas **velas, int *qntdVelas, int *capVelas, Vendas *vendas, int qntdVendas){
    int opcao;

    do{
        printf("\n========================================\n");
        printf("          GERENCIAR VELAS\n");
        printf("========================================\n");
        printf("1 - Cadastrar vela\n");
        printf("2 - Alterar vela\n");
        printf("3 - Consultar vela\n");
        printf("4 - Remover vela\n");
        printf("5 - Voltar\n");
        printf("Escolha uma opcao: ");
        opcao = lerInt();

        switch(opcao){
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

    }while(opcao != 5);
}
void menuVendas(Vendas **vendas, int *qntdVendas, int *capVendas, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas){
    int opcao;

    do{
        printf("\n========================================\n");
        printf("          GERENCIAR VENDAS\n");
        printf("========================================\n");
        printf("1 - Cadastrar venda\n");
        printf("2 - Alterar venda\n");
        printf("3 - Consultar venda\n");
        printf("4 - Remover venda\n");
        printf("5 - Voltar\n");
        printf("Escolha uma opcao: ");
        opcao = lerInt();

        switch(opcao){
            case 1:
                cadastrarVenda(vendas, qntdVendas, capVendas, pessoas, qntdPessoas, velas, qntdVelas);
                break;

            case 2:
                alterarVenda(*vendas, *qntdVendas, velas, qntdVelas);
                break;

            case 3:
                consultarVenda(*vendas, *qntdVendas, pessoas, qntdPessoas, velas, qntdVelas);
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

    }while(opcao != 5);
}
void listarPessoas(Pessoa p[], int qntd){
    if(qntd == 0){
        printf("Nenhuma pessoa cadastrada\n");
    }
    else{
        for(int i = 0; i < qntd; i++){
            printf("\nPessoa %d\n", i + 1);
            printf("CPF: %s\n", p[i].CPF);
            printf("Tipo: %c\n", p[i].Tipo);
            printf("Nome: %s\n", p[i].Nome);
            printf("Email: %s\n", p[i].Email);
            printf("Telefone: %s\n", p[i].Tel);
        }
    }
}
void listarVelas(Velas p[], int qntd){
    if(qntd == 0){
        printf("Nenhuma vela cadastrada\n");
    }
    else{
        for(int i = 0; i < qntd; i++){
            printf("\nVela %d\n", i + 1);
            printf("Tipo de Cera: %c\n", p[i].TipoC);
            printf("Nome: %s\n", p[i].NomeV);
            printf("ID da Vela: %d\n", p[i].IDVela);
            printf("Preco: %.2f\n", p[i].Preco);
        }
    }
}
void menuConsultaVendas(Vendas *vendas, int qntdVendas, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas){
    int opcao;

    do{
        printf("\n========================================\n");
        printf("          CONSULTA DE VENDAS\n");
        printf("========================================\n");
        printf("1 - Consultar por Data da Compra\n");
        printf("2 - Consultar por CPF do Cliente\n");
        printf("3 - Consultar por ID da Vela\n");
        printf("4 - Consultar Todas as Vendas\n");
        printf("5 - Voltar\n");
        printf("Escolha uma opcao: ");
        opcao = lerInt();

        switch(opcao){
            case 1:
                consultarVendasPorData(vendas, qntdVendas, pessoas, qntdPessoas, velas, qntdVelas);
                break;

            case 2:
                consultarVendasPorCPF(vendas, qntdVendas, pessoas, qntdPessoas, velas, qntdVelas);
                break;

            case 3:
                consultarVendasPorVela(vendas, qntdVendas, pessoas, qntdPessoas, velas, qntdVelas);
                break;

            case 4:
                if(qntdVendas == 0){
                    printf("Nenhuma venda cadastrada!\n");
                }else{
                    for(int i = 0; i < qntdVendas; i++){
                        mostrarVenda(vendas[i], pessoas, qntdPessoas, velas, qntdVelas);
                    }
                }
                break;

            case 5:
                printf("\nVoltando...\n");
                break;

            default:
                printf("\nOpcao invalida!\n");
                break;
        }

    }while(opcao != 5);
}
void menuRelatorios(Vendas *vendas, int qntdVendas, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas){
    int opcao;

    do{
        printf("\n========================================\n");
        printf("              RELATORIOS\n");
        printf("========================================\n");
        printf("1 - Vendas a partir de uma data\n");
        printf("2 - Compras por cliente\n");
        printf("3 - Vendas por tipo de cera\n");
        printf("4 - Voltar\n");
        printf("Escolha uma opcao: ");
        opcao = lerInt();

        switch(opcao){
            case 1:
                relatorioPorData(vendas, qntdVendas, pessoas, qntdPessoas, velas, qntdVelas);
                break;

            case 2:
                relatorioPorCliente(vendas, qntdVendas, pessoas, qntdPessoas, velas, qntdVelas);
                break;

            case 3:
                relatorioPorTipoCera(vendas, qntdVendas, pessoas, qntdPessoas, velas, qntdVelas);
                break;

            case 4:
                printf("\nVoltando...\n");
                break;

            default:
                printf("\nOpcao invalida!\n");
                break;
        }

    }while(opcao != 4);
}

void cadastrarPessoa(Pessoa **ptrPessoas, int *qntdPessoas, int *capPessoas){
    Pessoa *pessoas = *ptrPessoas;
    int pos = *qntdPessoas;
    char cpf[15];

    printf("Digite o CPF sem tracos '-' e pontos '.' (ex: 12345678900): ");
    while(1){
        scanf(" %14s", cpf);
        if(meuStrlen(cpf)!=11){
            printf("CPF invalido!\nDigite novamente: ");
        }else break;
    }

    for(int i = 0; i < *qntdPessoas; i++){
        if(meuStrcmp(pessoas[i].CPF, cpf) == 0){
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

    meuStrcpy(pessoas[pos].CPF, cpf);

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
        if(meuStrlen(pessoas[pos].Tel)!=11){  
            printf("Numero invalido!\nDigite novamente: ");
        }else break;
    }
    (*qntdPessoas)++;
    printf("Pessoa cadastrada com sucesso!\n");
}

void alterarPessoa(Pessoa *pessoas, int qntdPessoas, Vendas *vendas, int qntdVendas){
    char cpf[15], novoTipo;
    int pos, temVendas = 0;

    if(qntdPessoas == 0){
        printf("Nenhuma pessoa cadastrada!\n");
        return;
    }

    printf("Digite o CPF da pessoa sem tracos '-' e pontos '.' (ex: 12345678900): ");
    while(1){
        scanf(" %14s", cpf);
        if(meuStrlen(cpf)!=11){
            printf("CPF invalido!\nDigite novamente: ");
        }else break;
    }

    pos = buscarPessoa(pessoas, qntdPessoas, cpf);
    if(pos == -1){
        printf("Pessoa nao encontrada!\n");
        return;
    }

    for(int i = 0; i < qntdVendas; i++){
        if(meuStrcmp(vendas[i].CPFC, cpf) == 0){
            temVendas = 1;
            break;
        }
    }

    printf("Digite o novo tipo (C - Cliente, V - Vendedor): ");
    while(1){
        scanf(" %c", &novoTipo);
        if(novoTipo=='C' || novoTipo=='V'){
            break;
        }else{
            printf("Tipo de pessoa invalido!\nDigite novamente: ");
        }
    }

    if(temVendas && novoTipo != 'C'){
        printf("Nao e possivel alterar: esta pessoa possui vendas e precisa continuar como Cliente!\n");
        return;
    }
    pessoas[pos].Tipo = novoTipo;

    printf("Digite o novo nome: ");
    scanf(" %49[^\n]", pessoas[pos].Nome);

    printf("Digite o novo email: ");
    scanf(" %49s", pessoas[pos].Email);

    printf("Digite o novo telefone sem caracteres especiais e espacos (ex: 00123456789): ");
    while(1){
        scanf(" %14s", pessoas[pos].Tel);
        if(meuStrlen(pessoas[pos].Tel)!=11){
            printf("Telefone invalido!\nDigite novamente: ");
        }else break;
    }
    printf("Pessoa alterada com sucesso!\n");
}

void consultarPessoa(Pessoa *pessoas, int qntdPessoas){
    char cpf[15];

    if(qntdPessoas == 0){
        printf("Nenhuma pessoa cadastrada!\n");
        return;
    }
    printf("Digite o CPF da pessoa sem tracos '-' e pontos '.' (ex: 12345678900): ");
    while(1){
        scanf(" %14s", cpf);
        if(meuStrlen(cpf)!=11){
            printf("CPF invalido!\nDigite novamente: ");
        }else break;
    }
    for(int i = 0; i < qntdPessoas; i++){
        if(meuStrcmp(pessoas[i].CPF, cpf) == 0){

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

void removerPessoa(Pessoa **ptrPessoas, int *qntdPessoas, int *capPessoas, Vendas *vendas, int qntdVendas){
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
        if(meuStrlen(cpf)!=11){
            printf("CPF invalido!\nDigite novamente: ");
        }else break;
    }
    for(int i = 0; i < *qntdPessoas; i++){
        if(meuStrcmp(pessoas[i].CPF, cpf) == 0){
            pos = i;
            break;
        }
    }
    if(pos == -1){
        printf("Pessoa nao encontrada!\n");
        return;
    }
    for(int i = 0; i < qntdVendas; i++){
        if(meuStrcmp(vendas[i].CPFC, cpf) == 0){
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

void cadastrarVela(Velas **ptrVelas, int *qntdVelas, int *capVelas){
    Velas *velas = *ptrVelas;
    int pos = *qntdVelas, id;

    printf("Digite o ID da vela: ");
    while(1){
        id = lerInt();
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
        velas[pos].Preco = lerFloat();
        if(velas[pos].Preco <= 0){
            printf("Preco invalido!\nDigite novamente: ");
        }else break;
    }

    (*qntdVelas)++;
    printf("Vela cadastrada com sucesso!\n");
}

void alterarVela(Velas *velas, int qntdVelas){
    int id;
    float novoPreco;

    if(qntdVelas == 0){
        printf("Nenhuma vela cadastrada!\n");
        return;
    }
    printf("Digite o ID da vela: ");
    while(1){
        id = lerInt();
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
                novoPreco = lerFloat();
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

void consultarVela(Velas *velas, int qntdVelas){
    int id;
    if(qntdVelas == 0){
        printf("Nenhuma vela cadastrada!\n");
        return;
    }
    printf("Digite o ID da vela: ");
    while(1){
        id = lerInt();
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

void removerVela(Velas **ptrVelas, int *qntdVelas, int *capVelas, Vendas *vendas, int qntdVendas){
    Velas *velas = *ptrVelas;
    int id, pos = -1;

    if(*qntdVelas == 0){
        printf("Nenhuma vela cadastrada!\n");
        return;
    }
    printf("Digite o ID da vela a remover: ");
    while(1){
        id = lerInt();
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

int proximoIDVenda(Vendas *vendas, int qntdVendas){
    int maior = 0;

    for(int i = 0; i < qntdVendas; i++){
        if(vendas[i].IDVenda > maior){
            maior = vendas[i].IDVenda;
        }
    }

    return maior + 1;
}

void limparLinha(void){
    int c;

    do{
        c = getchar();
    }while(c != '\n' && c != EOF);
}

int lerInt(void){
    int valor;

    while(scanf("%d", &valor) != 1){
        if(feof(stdin)){
            exit(1);
        }
        limparLinha();
        printf("Valor invalido! Digite um numero inteiro: ");
    }
    return valor;
}

float lerFloat(void){
    float valor;

    while(scanf("%f", &valor) != 1){
        if(feof(stdin)){
            exit(1);
        }
        limparLinha();
        printf("Valor invalido! Digite um numero: ");
    }
    return valor;
}

int meuStrlen(char s[]){
    int i = 0;

    while(s[i] != '\0'){
        i++;
    }
    return i;
}

int meuStrcmp(char a[], char b[]){
    int i = 0;

    while(a[i] != '\0' && a[i] == b[i]){
        i++;
    }
    return a[i] - b[i];
}

void meuStrcpy(char destino[], char origem[]){
    int i = 0;

    while(origem[i] != '\0'){
        destino[i] = origem[i];
        i++;
    }
    destino[i] = '\0';
}

int dataSoDigitos(char data[]){
    int posicoes[] = {0, 1, 3, 4, 6, 7, 8, 9};

    for(int i = 0; i < 8; i++){
        if(data[posicoes[i]] < '0' || data[posicoes[i]] > '9'){
            return 0;
        }
    }
    return 1;
}

void separarData(char data[], int *d, int *m, int *a){
    *d = (data[0] - '0') * 10 + (data[1] - '0');
    *m = (data[3] - '0') * 10 + (data[4] - '0');
    *a = (data[6] - '0') * 1000 + (data[7] - '0') * 100 + (data[8] - '0') * 10 + (data[9] - '0');
}

int dataParaInt(char data[]){
    int d, m, a;

    separarData(data, &d, &m, &a);

    return a * 10000 + m * 100 + d;
}
void lerDataValida(char data[]) {
    int d, m, a, extra;
    int valida;
    int diasNoMes[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    do {
        valida = 1;
        scanf(" %10s", data);
        extra = getchar();
        if(extra != '\n' && extra != EOF){
            limparLinha();
            data[0] = '\0';
        }
        if(meuStrlen(data) != 10 || data[2] != '/' || data[5] != '/'){
            valida = 0;
        }else if(!dataSoDigitos(data)){
            valida = 0;
        }else{
            separarData(data, &d, &m, &a);
            if(a < 1900 || a > 2100 || m < 1 || m > 12 || d < 1){
                valida = 0;
            }else{
                if((a % 4 == 0 && a % 100 != 0) || (a % 400 == 0)){
                    diasNoMes[2] = 29;
                }else{
                    diasNoMes[2] = 28;
                }
                if(d > diasNoMes[m]){
                    valida = 0;
                }
            }
        }
        if(!valida){
            printf("Data invalida! Digite novamente (dd/mm/aaaa): ");
        }
    }while(!valida);
}

int buscarPessoa(Pessoa *pessoas, int qntdPessoas, char cpf[]){
    for(int i = 0; i < qntdPessoas; i++){
        if(meuStrcmp(pessoas[i].CPF, cpf) == 0){
            return i;
        }
    }
    return -1;
}

int buscarVela(Velas *velas, int qntdVelas, int id){
    for(int i = 0; i < qntdVelas; i++){
        if(velas[i].IDVela == id){
            return i;
        }
    }
    return -1;
}

const char *nomeCera(char tipo){
    if(tipo == 'P'){
        return "Parafina";
    }
    if(tipo == 'S'){
        return "Soja";
    }
    if(tipo == 'A'){
        return "Abelha";
    }
    return "Desconhecida";
}

void mostrarVenda(Vendas v, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas){
    int posPessoa = buscarPessoa(pessoas, qntdPessoas, v.CPFC);
    int posVela = buscarVela(velas, qntdVelas, v.IDVela);

    printf("\nID da Venda: %d\n", v.IDVenda);
    printf("Data: %s\n", v.Data);
    printf("Quantidade: %d\n", v.QntdVendida);
    printf("Valor Total: R$ %.2f\n", v.ValorT);

    if(posPessoa != -1){
        printf("Cliente: %s (CPF: %s)\n", pessoas[posPessoa].Nome, pessoas[posPessoa].CPF);
    }
    else{
        printf("Cliente: nao encontrado (CPF: %s)\n", v.CPFC);
    }

    if(posVela != -1){
        printf("Vela: %s (ID: %d | Cera: %s | Preco: R$ %.2f)\n", velas[posVela].NomeV, velas[posVela].IDVela,
               nomeCera(velas[posVela].TipoC), velas[posVela].Preco);
    }
    else{
        printf("Vela: nao encontrada (ID: %d)\n", v.IDVela);
    }
}

void gravarVendaRelatorio(FILE *arq, Vendas v, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas){
    int posPessoa = buscarPessoa(pessoas, qntdPessoas, v.CPFC);
    int posVela = buscarVela(velas, qntdVelas, v.IDVela);

    fprintf(arq, "----------------------------------------\n");
    fprintf(arq, "VENDA %d\n", v.IDVenda);
    fprintf(arq, "  Data ................: %s\n", v.Data);
    fprintf(arq, "  Quantidade ..........: %d\n", v.QntdVendida);
    fprintf(arq, "  Valor total .........: R$ %.2f\n", v.ValorT);

    fprintf(arq, "  Cliente\n");
    if(posPessoa != -1){
        fprintf(arq, "    CPF ...............: %s\n", pessoas[posPessoa].CPF);
        fprintf(arq, "    Nome ..............: %s\n", pessoas[posPessoa].Nome);
        fprintf(arq, "    Email .............: %s\n", pessoas[posPessoa].Email);
        fprintf(arq, "    Telefone ..........: %s\n", pessoas[posPessoa].Tel);
    }
    else{
        fprintf(arq, "    (cliente nao encontrado, CPF %s)\n", v.CPFC);
    }

    fprintf(arq, "  Vela\n");
    if(posVela != -1){
        fprintf(arq, "    ID ................: %d\n", velas[posVela].IDVela);
        fprintf(arq, "    Nome ..............: %s\n", velas[posVela].NomeV);
        fprintf(arq, "    Tipo de cera ......: %s\n", nomeCera(velas[posVela].TipoC));
        fprintf(arq, "    Preco unitario ....: R$ %.2f\n", velas[posVela].Preco);
    }
    else{
        fprintf(arq, "    (vela nao encontrada, ID %d)\n", v.IDVela);
    }
}

void cadastrarVenda(Vendas **ptrVendas, int *qntdVendas, int *capVendas, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas){
    Vendas *vendas = *ptrVendas;
    Vendas v;
    int posCliente = -1, posVela = -1;

    printf("Digite o CPF do cliente sem tracos '-' e pontos '.' (ex: 12345678900): ");
    while(1){
        scanf(" %14s", v.CPFC);
        if(meuStrlen(v.CPFC)!=11){
            printf("CPF invalido\nDigite novamente: ");
        }else break;
    }
    for(int i = 0; i < qntdPessoas; i++){
        if(meuStrcmp(pessoas[i].CPF, v.CPFC) == 0){
            posCliente = i;
            break;
        }
    }

    if(posCliente == -1){
        printf("Cliente nao cadastrado!\n");
        return;
    }

    if(pessoas[posCliente].Tipo != 'C'){
        printf("Essa pessoa nao e cliente!\n");
        return;
    }

    printf("Digite o ID da vela: ");
    while(1){
        v.IDVela = lerInt();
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
        v.QntdVendida = lerInt();
        if(v.QntdVendida<=0){
            printf("Quantidade invalida!\nDigite novamente: ");
        }else break;
    }

    printf("Digite a data (dd/mm/aaaa): ");
    lerDataValida(v.Data);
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

void alterarVenda(Vendas *vendas, int qntdVendas, Velas *velas, int qntdVelas){
    int id, qntd;
    int posVenda = -1, posVela = -1;
    char novaData[11];

    if(qntdVendas == 0){
        printf("Nenhuma venda cadastrada!\n");
        return;
    }

    printf("Digite o ID da venda: ");
    while(1){
        id = lerInt();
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

    printf("Digite a nova quantidade: ");
    while(1){
        qntd = lerInt();
        if(qntd<=0){
            printf("Quantidade invalida!\nDigite novamente: ");
        }else break;
    }

    printf("Digite a nova data (dd/mm/aaaa): ");
    lerDataValida(novaData);

    meuStrcpy(vendas[posVenda].Data, novaData);
    vendas[posVenda].QntdVendida = qntd;
    vendas[posVenda].ValorT = velas[posVela].Preco * qntd;

    printf("Venda alterada! Novo total: R$ %.2f\n", vendas[posVenda].ValorT);
}

void consultarVenda(Vendas *vendas, int qntdVendas, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas){
    int id;

    if(qntdVendas == 0){
        printf("Nenhuma venda cadastrada!\n");
        return;
    }

    printf("Digite o ID da venda: ");
    while(1){
        id = lerInt();
        if(id>=0){
            break;
        }else{
            printf("ID invalido\nDigite novamente: ");
        }
    }
    for(int i = 0; i < qntdVendas; i++){
        if(vendas[i].IDVenda == id){
            mostrarVenda(vendas[i], pessoas, qntdPessoas, velas, qntdVelas);
            return;
        }
    }

    printf("Venda nao encontrada!\n");
}

void removerVenda(Vendas **ptrVendas, int *qntdVendas, int *capVendas){
    Vendas *vendas = *ptrVendas;
    int id, pos = -1;

    if(*qntdVendas == 0){
        printf("Nenhuma venda cadastrada!\n");
        return;
    }

    printf("Digite o ID da venda a remover: ");
    while(1){
        id = lerInt();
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

void consultarVendasPorData(Vendas *vendas, int qntdVendas, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas){
    char data[11];
    int achou = 0;

    if(qntdVendas == 0){
        printf("Nenhuma venda cadastrada!\n");
        return;
    }

    printf("Digite a data (dd/mm/aaaa): ");
    lerDataValida(data);
    for(int i = 0; i < qntdVendas; i++){
        if(meuStrcmp(vendas[i].Data, data) == 0){
            mostrarVenda(vendas[i], pessoas, qntdPessoas, velas, qntdVelas);
            achou = 1;
        }
    }

    if(achou == 0){
        printf("Nenhuma venda nessa data.\n");
    }
}

void consultarVendasPorCPF(Vendas *vendas, int qntdVendas, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas){
    char cpf[15];
    int achou = 0;

    if(qntdVendas == 0){
        printf("Nenhuma venda cadastrada!\n");
        return;
    }

    printf("Digite o CPF do cliente sem tracos '-' e pontos '.' (ex: 12345678900): ");
    while(1){
        scanf(" %14s", cpf);
        if(meuStrlen(cpf)!=11){
            printf("CPF invalido!\nDigite novamente: ");
        }else break;
    }
    for(int i = 0; i < qntdVendas; i++){
        if(meuStrcmp(vendas[i].CPFC, cpf) == 0){
            mostrarVenda(vendas[i], pessoas, qntdPessoas, velas, qntdVelas);
            achou = 1;
        }
    }

    if(achou == 0){
        printf("Nenhuma venda para esse CPF.\n");
    }
}

void consultarVendasPorVela(Vendas *vendas, int qntdVendas, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas){
    int id, achou = 0;

    if(qntdVendas == 0){
        printf("Nenhuma venda cadastrada!\n");
        return;
    }

    printf("Digite o ID da vela: ");
    while(1){
        id = lerInt();
        if(id>=0){
            break;
        }else{
            printf("ID invalido\nDigite novamente: ");
        }
    }
    for(int i = 0; i < qntdVendas; i++){
        if(vendas[i].IDVela == id){
            mostrarVenda(vendas[i], pessoas, qntdPessoas, velas, qntdVelas);
            achou = 1;
        }
    }

    if(achou == 0){
        printf("Nenhuma venda para essa vela.\n");
    }
}

void relatorioPorData(Vendas *vendas, int qntdVendas, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas){
    char data[11];
    int achou = 0;
    float total = 0;
    FILE *arq;

    if(qntdVendas == 0){
        printf("Nenhuma venda cadastrada!\n");
        return;
    }

    printf("Digite a data inicial (dd/mm/aaaa): ");
    lerDataValida(data);

    arq = fopen("relatorio_data.txt", "w");
    if(arq == NULL){
        printf("Erro ao criar o arquivo do relatorio!\n");
        return;
    }

    fprintf(arq, "========================================\n");
    fprintf(arq, "  RELATORIO DE VENDAS A PARTIR DE %s\n", data);
    fprintf(arq, "========================================\n");

    for(int i = 0; i < qntdVendas; i++){
        if(dataParaInt(vendas[i].Data) >= dataParaInt(data)){
            gravarVendaRelatorio(arq, vendas[i], pessoas, qntdPessoas, velas, qntdVelas);
            total += vendas[i].ValorT;
            achou++;
        }
    }

    if(achou == 0){
        fprintf(arq, "\nNenhuma venda a partir dessa data.\n");
    }
    else{
        fprintf(arq, "----------------------------------------\n");
        fprintf(arq, "Total de vendas: %d\n", achou);
        fprintf(arq, "Valor total vendido: R$ %.2f\n", total);
    }

    fclose(arq);
    printf("Relatorio salvo em relatorio_data.txt (%d venda(s)).\n", achou);
}

void relatorioPorCliente(Vendas *vendas, int qntdVendas, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas){
    char cpf[15];
    int achou = 0, pos;
    float total = 0;
    FILE *arq;

    if(qntdVendas == 0){
        printf("Nenhuma venda cadastrada!\n");
        return;
    }

    printf("Digite o CPF do cliente sem tracos '-' e pontos '.' (ex: 12345678900): ");
    while(1){
        scanf(" %14s", cpf);
        if(meuStrlen(cpf)!=11){
            printf("CPF invalido!\nDigite novamente: ");
        }else break;
    }

    pos = buscarPessoa(pessoas, qntdPessoas, cpf);
    if(pos == -1){
        printf("Cliente nao encontrado!\n");
        return;
    }

    arq = fopen("relatorio_cliente.txt", "w");
    if(arq == NULL){
        printf("Erro ao criar o arquivo do relatorio!\n");
        return;
    }

    fprintf(arq, "========================================\n");
    fprintf(arq, "  RELATORIO DE COMPRAS DO CLIENTE\n");
    fprintf(arq, "========================================\n");
    fprintf(arq, "CPF ...................: %s\n", pessoas[pos].CPF);
    fprintf(arq, "Nome ..................: %s\n", pessoas[pos].Nome);
    fprintf(arq, "Email .................: %s\n", pessoas[pos].Email);
    fprintf(arq, "Telefone ..............: %s\n", pessoas[pos].Tel);

    for(int i = 0; i < qntdVendas; i++){
        if(meuStrcmp(vendas[i].CPFC, cpf) == 0){
            gravarVendaRelatorio(arq, vendas[i], pessoas, qntdPessoas, velas, qntdVelas);
            total += vendas[i].ValorT;
            achou++;
        }
    }

    if(achou == 0){
        fprintf(arq, "\nEsse cliente nao tem compras.\n");
    }
    else{
        fprintf(arq, "----------------------------------------\n");
        fprintf(arq, "Total de compras: %d\n", achou);
        fprintf(arq, "Valor total comprado: R$ %.2f\n", total);
    }

    fclose(arq);
    printf("Relatorio salvo em relatorio_cliente.txt (%d compra(s)).\n", achou);
}

void relatorioPorTipoCera(Vendas *vendas, int qntdVendas, Pessoa *pessoas, int qntdPessoas, Velas *velas, int qntdVelas){
    char tipo;
    int achou = 0, posVela;
    float total = 0;
    FILE *arq;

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

    arq = fopen("relatorio_tipo_cera.txt", "w");
    if(arq == NULL){
        printf("Erro ao criar o arquivo do relatorio!\n");
        return;
    }

    fprintf(arq, "========================================\n");
    fprintf(arq, "  RELATORIO DE VENDAS - CERA DE %s\n", nomeCera(tipo));
    fprintf(arq, "========================================\n");

    for(int i = 0; i < qntdVendas; i++){
        posVela = buscarVela(velas, qntdVelas, vendas[i].IDVela);
        if(posVela != -1 && velas[posVela].TipoC == tipo){
            gravarVendaRelatorio(arq, vendas[i], pessoas, qntdPessoas, velas, qntdVelas);
            total += vendas[i].ValorT;
            achou++;
        }
    }

    if(achou == 0){
        fprintf(arq, "\nNenhuma venda com esse tipo de cera.\n");
    }
    else{
        fprintf(arq, "----------------------------------------\n");
        fprintf(arq, "Total de vendas: %d\n", achou);
        fprintf(arq, "Valor total vendido: R$ %.2f\n", total);
    }

    fclose(arq);
    printf("Relatorio salvo em relatorio_tipo_cera.txt (%d venda(s)).\n", achou);
}