
// Sistema de Cadastro de Alunos de Academia
 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARQUIVO   "alunos_academia.dat"
#define RELATORIO "relatorio_academia.txt"

typedef struct {
    int   codigo;
    char  nome[50];
    char  plano[30];
    int   idade;
    float mensalidade;
    int   ativo;          
} AlunoAcademia;


//Leitura e validação de entrada

/*
 * Lê uma linha do stdin para 'destino'. Remove '\n' final. Se a
 * linha não coube no buffer, descarta o restante no stdin para não
 * contaminar a próxima pergunta. Retorna 0 em EOF, 1 caso contrário.
 */
static int lerLinha(char *destino, int tamanho) {
    if (fgets(destino, tamanho, stdin) == NULL) return 0;
    size_t len = strlen(destino);
    if (len > 0 && destino[len - 1] == '\n') {
        destino[len - 1] = '\0';
    } else {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { /* descarta */ }
    }
    return 1;
}

static void lerString(const char *prompt, char *destino, int tamanho) {
    printf("%s", prompt);
    if (!lerLinha(destino, tamanho)) destino[0] = '\0';
}

/* Re-pergunta até obter inteiro >= minimo. */
static int lerInteiroMin(const char *prompt, int minimo) {
    char linha[100];
    int  valor;
    for (;;) {
        printf("%s", prompt);
        if (fgets(linha, sizeof linha, stdin) == NULL) return minimo;
        size_t len = strlen(linha);
        if (len > 0 && linha[len - 1] == '\n') linha[len - 1] = '\0';
        if (sscanf(linha, "%d", &valor) == 1 && valor >= minimo) return valor;
        printf("Valor inválido. Informe um inteiro >= %d.\n", minimo);
    }
}

/* Re-pergunta até obter float >= minimo. */
static float lerFloatMin(const char *prompt, float minimo) {
    char  linha[100];
    float valor;
    for (;;) {
        printf("%s", prompt);
        if (fgets(linha, sizeof linha, stdin) == NULL) return minimo;
        size_t len = strlen(linha);
        if (len > 0 && linha[len - 1] == '\n') linha[len - 1] = '\0';
        if (sscanf(linha, "%f", &valor) == 1 && valor >= minimo) return valor;
        printf("Valor inválido. Informe um número >= %.2f.\n", minimo);
    }
}

static int lerOpcao(void) {
    char linha[100];
    int  opcao;
    if (fgets(linha, sizeof linha, stdin) == NULL) return -1;
    if (sscanf(linha, "%d", &opcao) != 1) return -1;
    return opcao;
}

/* Leitores usados em alterarAluno: string vazia = manter valor atual. */

static void lerStringOpcional(const char *prompt, char *destino, int tamanho) {
    char buffer[100];
    printf("%s (atual: %s): ", prompt, destino);
    if (!lerLinha(buffer, sizeof buffer)) return;
    if (strlen(buffer) > 0) {
        strncpy(destino, buffer, (size_t)tamanho - 1);
        destino[tamanho - 1] = '\0';
    }
}

static void lerInteiroOpcional(const char *prompt, int *campo, int minimo) {
    char linha[100];
    for (;;) {
        printf("%s (atual: %d): ", prompt, *campo);
        if (fgets(linha, sizeof linha, stdin) == NULL) return;
        size_t len = strlen(linha);
        if (len > 0 && linha[len - 1] == '\n') linha[len - 1] = '\0';
        if (strlen(linha) == 0) return;              /* manter */
        int v;
        if (sscanf(linha, "%d", &v) == 1 && v >= minimo) { *campo = v; return; }
        printf("Valor inválido. Informe um inteiro >= %d.\n", minimo);
    }
}

static void lerFloatOpcional(const char *prompt, float *campo, float minimo) {
    char linha[100];
    for (;;) {
        printf("%s (atual: %.2f): ", prompt, *campo);
        if (fgets(linha, sizeof linha, stdin) == NULL) return;
        size_t len = strlen(linha);
        if (len > 0 && linha[len - 1] == '\n') linha[len - 1] = '\0';
        if (strlen(linha) == 0) return;              /* manter */
        float v;
        if (sscanf(linha, "%f", &v) == 1 && v >= minimo) { *campo = v; return; }
        printf("Valor inválido. Informe um número >= %.2f.\n", minimo);
    }
}


//Acesso ao arquivo

/*
 * Retorna o status do código:
 *   0 = não existe
 *   1 = existe e está ativo
 *   2 = existe, mas o registro está inativo (logicamente excluído)
 */
static int statusCodigo(int codigo) {
    FILE *f = fopen(ARQUIVO, "rb");
    if (f == NULL) return 0;
    AlunoAcademia a;
    int status = 0;
    while (fread(&a, sizeof a, 1, f) == 1) {
        if (a.codigo == codigo) {
            status = a.ativo ? 1 : 2;
            break;
        }
    }
    fclose(f);
    return status;
}

static void exibirAluno(const AlunoAcademia *a) {
    printf("Código: %d\n", a->codigo);
    printf("Nome: %s\n", a->nome);
    printf("Plano: %s\n", a->plano);
    printf("Idade: %d\n", a->idade);
    printf("Mensalidade: R$ %.2f\n", a->mensalidade);
    printf("Status: %s\n", a->ativo ? "Ativo" : "Inativo");
    printf("-----------------------------\n");
}


//Operações do menu

static void cadastrarAluno(void) {
    AlunoAcademia novo;
    /* zera a struct inteira: padding e bytes após '\0' ficam determinísticos */
    memset(&novo, 0, sizeof novo);

    printf("\n--- Cadastrar Aluno ---\n");
    novo.codigo = lerInteiroMin("Código: ", 1);

    int st = statusCodigo(novo.codigo);
    if (st == 1) {
        printf("Erro: código %d já pertence a um aluno ativo.\n", novo.codigo);
        return;
    }
    if (st == 2) {
        printf("Erro: código %d pertence a um aluno inativo. "
               "Códigos não são reutilizados; use outro código.\n", novo.codigo);
        return;
    }

    lerString("Nome: ", novo.nome, sizeof novo.nome);
    lerString("Plano: ", novo.plano, sizeof novo.plano);
    novo.idade = lerInteiroMin("Idade: ", 1);
    novo.mensalidade = lerFloatMin("Mensalidade: ", 0.0f);
    novo.ativo = 1;

    FILE *f = fopen(ARQUIVO, "ab");
    if (f == NULL) {
        perror("Erro ao abrir arquivo para cadastro");
        return;
    }
    if (fwrite(&novo, sizeof novo, 1, f) != 1) {
        perror("Erro ao gravar registro");
    } else {
        printf("Aluno cadastrado com sucesso!\n");
    }
    fclose(f);
}

static void listarAlunos(void) {
    FILE *f = fopen(ARQUIVO, "rb");
    if (f == NULL) {
        printf("Nenhum registro (arquivo ainda não existe).\n");
        return;
    }
    AlunoAcademia a;
    int encontrou = 0;
    printf("\n--- Alunos Ativos ---\n");
    while (fread(&a, sizeof a, 1, f) == 1) {
        if (a.ativo) { exibirAluno(&a); encontrou = 1; }
    }
    if (!encontrou) printf("Nenhum aluno ativo cadastrado.\n");
    fclose(f);
}

static void buscarAluno(void) {
    int codigo = lerInteiroMin("Digite o código a buscar: ", 1);
    FILE *f = fopen(ARQUIVO, "rb");
    if (f == NULL) {
        printf("Arquivo não encontrado.\n");
        return;
    }
    AlunoAcademia a;
    int encontrou = 0;
    while (fread(&a, sizeof a, 1, f) == 1) {
        if (a.codigo == codigo) {
            printf("\n--- Registro Encontrado ---\n");
            exibirAluno(&a);           /* mostra também o status */
            encontrou = 1;
            break;
        }
    }
    if (!encontrou) printf("Aluno com código %d não encontrado.\n", codigo);
    fclose(f);
}

static void alterarAluno(void) {
    int codigo = lerInteiroMin("Código do aluno a alterar: ", 1);
    FILE *f = fopen(ARQUIVO, "r+b");
    if (f == NULL) {
        printf("Arquivo não encontrado ou não pode ser aberto.\n");
        return;
    }
    AlunoAcademia a;
    int encontrou = 0;
    while (fread(&a, sizeof a, 1, f) == 1) {
        if (a.codigo != codigo) continue;
        encontrou = 1;

        if (!a.ativo) {
            char resp[10];
            lerString("Registro inativo. Reativar durante a alteração? (S/N): ",
                      resp, sizeof resp);
            if (resp[0] != 'S' && resp[0] != 's') {
                printf("Alteração cancelada.\n");
                break;
            }
            a.ativo = 1;
        }

        printf("Deixe em branco para manter o valor atual.\n");
        lerStringOpcional("Nome", a.nome,  sizeof a.nome);
        lerStringOpcional("Plano", a.plano, sizeof a.plano);
        lerInteiroOpcional("Idade", &a.idade,       1);
        lerFloatOpcional  ("Mensalidade", &a.mensalidade, 0.0f);

        if (fseek(f, -(long)sizeof a, SEEK_CUR) != 0) {
            perror("Erro no fseek");
            break;
        }
        if (fwrite(&a, sizeof a, 1, f) != 1) {
            perror("Erro ao regravar registro");
        } else {
            printf("Aluno alterado com sucesso!\n");
        }
        break;
    }
    if (!encontrou) printf("Aluno com código %d não encontrado.\n", codigo);
    fclose(f);
}

static void excluirAluno(void) {
    int codigo = lerInteiroMin("Código do aluno a excluir: ", 1);
    FILE *f = fopen(ARQUIVO, "r+b");
    if (f == NULL) {
        printf("Arquivo não encontrado ou não pode ser aberto.\n");
        return;
    }
    AlunoAcademia a;
    int encontrou = 0;
    while (fread(&a, sizeof a, 1, f) == 1) {
        if (a.codigo != codigo) continue;
        encontrou = 1;
        if (!a.ativo) { printf("Este aluno já está inativo.\n"); break; }

        a.ativo = 0;
        if (fseek(f, -(long)sizeof a, SEEK_CUR) != 0) {
            perror("Erro no fseek");
            break;
        }
        if (fwrite(&a, sizeof a, 1, f) != 1) {
            perror("Erro ao gravar exclusão");
        } else {
            printf("Aluno excluído logicamente com sucesso!\n");
        }
        break;
    }
    if (!encontrou) printf("Aluno com código %d não encontrado.\n", codigo);
    fclose(f);
}

static void exportarRelatorio(void) {
    FILE *entrada = fopen(ARQUIVO, "rb");
    if (entrada == NULL) {
        printf("Nenhum dado para exportar.\n");
        return;
    }
    FILE *saida = fopen(RELATORIO, "w");
    if (saida == NULL) {
        perror("Erro ao criar relatório");
        fclose(entrada);
        return;
    }
    fprintf(saida, "Relatório de Alunos Ativos - Academia\n");
    fprintf(saida, "-------------------------------------\n");

    AlunoAcademia a;
    int total = 0;
    while (fread(&a, sizeof a, 1, entrada) == 1) {
        if (!a.ativo) continue;
        fprintf(saida, "Código: %d\n",      a.codigo);
        fprintf(saida, "Nome: %s\n",        a.nome);
        fprintf(saida, "Plano: %s\n",       a.plano);
        fprintf(saida, "Idade: %d\n",       a.idade);
        fprintf(saida, "Mensalidade: R$ %.2f\n", a.mensalidade);
        fprintf(saida, "-------------------------------------\n");
        total++;
    }
    fprintf(saida, "Total de alunos ativos: %d\n", total);

    fclose(entrada);
    fclose(saida);
    printf("Relatório exportado para '%s' (%d alunos ativos).\n", RELATORIO, total);
}

static void estatisticas(void) {
    FILE *f = fopen(ARQUIVO, "rb");
    if (f == NULL) { printf("Arquivo não encontrado.\n"); return; }
    if (fseek(f, 0, SEEK_END) != 0) {
        perror("Erro no fseek");
        fclose(f);
        return;
    }
    long tamanho = ftell(f);
    if (tamanho < 0) {
        perror("Erro no ftell");
        fclose(f);
        return;
    }
    int total = (int)(tamanho / (long)sizeof(AlunoAcademia));
    rewind(f);

    AlunoAcademia a;
    int ativos = 0;
    while (fread(&a, sizeof a, 1, f) == 1) if (a.ativo) ativos++;
    fclose(f);

    printf("\n--- Estatísticas ---\n");
    printf("Total de registros : %d\n", total);
    printf("Ativos: %d\n", ativos);
    printf("Inativos : %d\n", total - ativos);
}


//Menu
static void exibirMenu(void) {
    printf("\n===== ACADEMIA - CADASTRO =====\n");
    printf("1. Cadastrar\n");
    printf("2. Listar\n");
    printf("3. Buscar\n");
    printf("4. Alterar\n");
    printf("5. Excluir\n");
    printf("6. Exportar relatório\n");
    printf("7. Estatísticas\n");
    printf("0. Sair\n");
    printf("Opção: ");
}

int main(void) {
    int opcao;
    do {
        exibirMenu();
        opcao = lerOpcao();
        switch (opcao) {
            case 1: cadastrarAluno(); break;
            case 2: listarAlunos(); break;
            case 3: buscarAluno(); break;
            case 4: alterarAluno(); break;
            case 5: excluirAluno(); break;
            case 6: exportarRelatorio(); break;
            case 7: estatisticas(); break;
            case 0: printf("Saindo...\n"); break;
            default: printf("Opção inválida!\n");
        }
    } while (opcao != 0);
    return 0;
}