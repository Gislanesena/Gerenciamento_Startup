#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CLIENTES 100
#define MAX_NOME 100
#define MAX_ENDERECO 150
#define MAX_EMAIL 100
#define LIMITE_POLUICA 1000

typedef struct {
    char nome[MAX_NOME];
    char responsavel[MAX_NOME];
    char cnpj[15];
    char razao_social[MAX_NOME];
    char nome_fantasia[MAX_NOME];
    char telefone[15];
    char endereco[MAX_ENDERECO];
    char email[MAX_EMAIL];
    char data_abertura[11];
    float residuos_tratados;
    float custo_estimado;
    int atualizado;
} Cliente;

Cliente clientes[MAX_CLIENTES];
int total_clientes = 0;
int usuario_autenticado = 0;

// Protótipos
void login();
void menu();
void cadastrar_cliente();
void atualizar_residuos();
void gerar_relatorio();
void salvar_dados();
void carregar_dados();
void calcular_custo(Cliente *c);
const char* classificar_poluicao(float residuos);

// ================= MAIN =================
int main() {
    carregar_dados();

    while (!usuario_autenticado) {
        login();
    }

    menu();

    return 0;
}

// ================= LOGIN =================
void login() {
    char usuario[50], senha[50];

    printf("\n===== LOGIN =====\n");

    printf("Usuário: ");
    scanf("%s", usuario);

    printf("Senha: ");
    scanf("%s", senha);

    // Usuários válidos
    if (
        (strcmp(usuario, "admin") == 0 && strcmp(senha, "123") == 0) ||
        (strcmp(usuario, "funcionario") == 0 && strcmp(senha, "123") == 0)
    ) {
        usuario_autenticado = 1;
        printf("\nLogin realizado com sucesso!\n");
    } else {
        printf("\nUsuário ou senha inválidos! Tente novamente.\n");
    }
}

// ================= MENU =================
void menu() {
    int opcao;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Cadastrar Cliente\n");
        printf("2. Atualizar Resíduos\n");
        printf("3. Gerar Relatório\n");
        printf("4. Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        if (usuario_autenticado) {
            switch (opcao) {
                case 1: cadastrar_cliente(); break;
                case 2: atualizar_residuos(); break;
                case 3: gerar_relatorio(); break;
                case 4: salvar_dados(); printf("Saindo...\n"); break;
                default: printf("Opção inválida!\n");
            }
        } else {
            printf("Acesso negado!\n");
        }

    } while (opcao != 4);
}

// ================= CADASTRO =================
void cadastrar_cliente() {
    if (total_clientes >= MAX_CLIENTES) {
        printf("Limite de clientes atingido!\n");
        return;
    }

    Cliente c;

    printf("Nome do cliente: ");
    scanf(" %[^\n]", c.nome);

    printf("Nome do responsável: ");
    scanf(" %[^\n]", c.responsavel);

    printf("CNPJ: ");
    scanf("%s", c.cnpj);

    printf("Razão Social: ");
    scanf(" %[^\n]", c.razao_social);

    printf("Nome Fantasia: ");
    scanf(" %[^\n]", c.nome_fantasia);

    printf("Telefone: ");
    scanf("%s", c.telefone);

    printf("Endereço: ");
    scanf(" %[^\n]", c.endereco);

    printf("E-mail: ");
    scanf("%s", c.email);

    printf("Data de Abertura: ");
    scanf("%s", c.data_abertura);

    c.residuos_tratados = 0;
    c.custo_estimado = 0;
    c.atualizado = 0;

    clientes[total_clientes++] = c;

    printf("Cliente cadastrado com sucesso!\n");
}

// ================= ATUALIZAÇÃO =================
void atualizar_residuos() {

    if (total_clientes == 0) {
        printf("Nenhum cliente cadastrado!\n");
        return;
    }

    printf("\nClientes disponíveis:\n");
    for (int i = 0; i < total_clientes; i++) {
        printf("%d - %s\n", i, clientes[i].nome);
    }

    int index;
    printf("Escolha o índice do cliente: ");
    scanf("%d", &index);

    if (index < 0 || index >= total_clientes) {
        printf("Cliente inválido!\n");
        return;
    }

    printf("Informe os resíduos tratados (kg): ");
    scanf("%f", &clientes[index].residuos_tratados);

    calcular_custo(&clientes[index]);
    clientes[index].atualizado = 1;

    printf("Dados atualizados com sucesso!\n");
}

// ================= CÁLCULO =================
void calcular_custo(Cliente *c) {
    c->custo_estimado = c->residuos_tratados * 0.50;
}

// ================= RELATÓRIO =================
void gerar_relatorio() {

    if (total_clientes == 0) {
        printf("Nenhum cliente cadastrado!\n");
        return;
    }

    int encontrou = 0;

    printf("\n===== RELATÓRIO =====\n");

    for (int i = 0; i < total_clientes; i++) {

        if (clientes[i].atualizado == 0) {
            printf("Cliente %s não atualizado - ignorado\n", clientes[i].nome);
            continue;
        }

        encontrou = 1;

        printf("\nCliente: %s\n", clientes[i].nome);
        printf("Empresa: %s\n", clientes[i].razao_social);
        printf("Resíduos: %.2f kg\n", clientes[i].residuos_tratados);
        printf("Custo: R$ %.2f\n", clientes[i].custo_estimado);
        printf("Classificação: %s\n", classificar_poluicao(clientes[i].residuos_tratados));
    }

    if (!encontrou) {
        printf("Nenhum cliente atualizado.\n");
    }
}

// ================= CLASSIFICAÇÃO =================
const char* classificar_poluicao(float residuos) {
    if (residuos < LIMITE_POLUICA) {
        return "Baixa";
    } else if (residuos < 2 * LIMITE_POLUICA) {
        return "Média";
    } else {
        return "Alta";
    }
}

// ================= SALVAR =================
void salvar_dados() {

    FILE *file = fopen("clientes.txt", "w");

    if (!file) {
        printf("Erro ao salvar arquivo!\n");
        return;
    }

    for (int i = 0; i < total_clientes; i++) {
        fprintf(file, "%s,%s,%s,%s,%s,%s,%s,%s,%s,%.2f,%.2f,%d\n",
                clientes[i].nome,
                clientes[i].responsavel,
                clientes[i].cnpj,
                clientes[i].razao_social,
                clientes[i].nome_fantasia,
                clientes[i].telefone,
                clientes[i].endereco,
                clientes[i].email,
                clientes[i].data_abertura,
                clientes[i].residuos_tratados,
                clientes[i].custo_estimado,
                clientes[i].atualizado);
    }

    fclose(file);
    printf("Dados salvos com sucesso!\n");
}

// ================= CARREGAR =================
void carregar_dados() {

    FILE *file = fopen("clientes.txt", "r");

    if (!file) return;

    while (total_clientes < MAX_CLIENTES &&
           fscanf(file, "%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%f,%f,%d\n",
           clientes[total_clientes].nome,
           clientes[total_clientes].responsavel,
           clientes[total_clientes].cnpj,
           clientes[total_clientes].razao_social,
           clientes[total_clientes].nome_fantasia,
           clientes[total_clientes].telefone,
           clientes[total_clientes].endereco,
           clientes[total_clientes].email,
           clientes[total_clientes].data_abertura,
           &clientes[total_clientes].residuos_tratados,
           &clientes[total_clientes].custo_estimado,
           &clientes[total_clientes].atualizado) != EOF) {

        total_clientes++;
    }

    fclose(file);
    printf("%d clientes carregados.\n", total_clientes);
}