#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// ============================
// ESTRUTURAS
// ============================

struct CasdrastoMatricula {
    int matricula;
    int codigo;
    int dia;
    int mes;
    int ano;
};

struct CastroLivro {
    int codigo;
    char titulo[100];
    char autor[80];
    char editora[60];
    int ano_publicacao;
    int exemplares_disponiveis;
};

struct CastroUsuario {
    int matricula;
    char nome[100];
    char curso[50];
    char telefone[15];
    int dia;
    int mes;
    int ano;
};

// ============================
// PROTOTIPOS DE FUNCOES
// ============================

char* localarquivo(int arq);
void cadastrolivro(char* Local);
void cadastroUsuario(char* Local);
void realizarEmprestimo(char* Local);
void realizarDevolucao(char* Local);
void emprestimosAtivos(char* Local);
void pesquisarLivro(char* Local);
void pesquisarUsuario(char* Local);
void relatorioUsuariosAtrasados(char* Local);
void buscaAvancadaLivros(char* Local);
void renovarEmprestimo(char* Local);

// ============================
// FUNCAO PRINCIPAL
// ============================

int main() {
    int opcao, localarq = 1;
    char* Local = localarquivo(localarq);

    do {
        system("cls");
        printf("\n=================================\n");
        printf("        MENU DE BIBLIOTECA       \n");
        printf("=================================\n");
        printf("Local do arquivo: %s\n\n", Local);

        printf("[1] Cadastros\n");
        printf("[2] Emprestimos\n");
        printf("[3] Pesquisar\n");
        printf("[4] Relatorios\n");
        printf("[0] Sair do sistema\n\n");

        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        if (opcao == 0) break;

        switch (opcao) {

            // ==========================
            // 1 - CADASTROS
            // ==========================
            case 1:
                system("cls");
                printf("\n========= CADASTROS =========\n");
                printf("[1] Cadastrar livros\n");
                printf("[2] Cadastrar usuarios\n");
                printf("[0] Voltar\n");
                printf("=================================\n");
                printf("Escolha uma opcao: ");
                scanf("%d", &opcao);

                if (opcao == 1) {
                    localarq = 1;
                    Local = localarquivo(localarq);
                    cadastrolivro(Local);
                } else if (opcao == 2) {
                    localarq = 2;
                    Local = localarquivo(localarq);
                    cadastroUsuario(Local);
                }
                break;

            // ==========================
            // 2 - EMPRESTIMOS
            // ==========================
            case 2:
                system("cls");
                printf("\n======= EMPRESTIMOS =======\n");
                printf("[1] Realizar emprestimo\n");
                printf("[2] Realizar devolucao\n");
                printf("[3] Listar emprestimos ativos\n");
                printf("[4] Renovar emprestimo\n");
                printf("[0] Voltar\n");
                printf("=============================\n");
                printf("Escolha uma opcao: ");
                scanf("%d", &opcao);

                localarq = 3;
                Local = localarquivo(localarq);

                if (opcao == 1) realizarEmprestimo(Local);
                else if (opcao == 2) realizarDevolucao(Local);
                else if (opcao == 3) emprestimosAtivos(Local);
                else if (opcao == 4) renovarEmprestimo(Local);
                break;

            // ==========================
            // 3 - PESQUISAR
            // ==========================
            case 3:
                system("cls");
                printf("\n=========== PESQUISAR ===========\n");
                printf("[1] Pesquisar usuarios\n");
                printf("[2] Pesquisar livros\n");
                printf("[0] Voltar\n");
                printf("=================================\n");
                printf("Escolha uma opcao: ");
                scanf("%d", &opcao);

                if (opcao == 1) {
                    localarq = 2;
                    Local = localarquivo(localarq);
                    pesquisarUsuario(Local);
                } else if (opcao == 2) {
                    localarq = 1;
                    Local = localarquivo(localarq);
                    pesquisarLivro(Local);
                }
                break;

            // ==========================
            // 4 - RELATORIOS
            // ==========================
            case 4:
                system("cls");
                printf("\n=========== RELATORIOS ===========\n");
                printf("[1] Usuarios com emprestimos atrasados\n");
                printf("[2] Busca avancada de livros\n");
                printf("[0] Voltar\n");
                printf("===================================\n");
                printf("Escolha uma opcao: ");
                scanf("%d", &opcao);

                if (opcao == 1) {
                    localarq = 3;
                    Local = localarquivo(localarq);
                    relatorioUsuariosAtrasados(Local);
                } else if (opcao == 2) {
                    localarq = 1;
                    Local = localarquivo(localarq);
                    buscaAvancadaLivros(Local);
                }
                break;

            // ==========================
            // OPCAO INVALIDA
            // ==========================
            default:
                printf("Opcao invalida! Tente novamente.\n");
                break;
        }

        printf("\n");
        system("pause");

    } while (opcao != 0);

    printf("Saindo do sistema...\n");
    return 0;
}

// ============================
// FUNCOES DE SUPORTE
// ============================

char* localarquivo(int arq) {
    switch(arq) {
        case 1: return "C:/Biblioteca/Dados/livros.txt";
        case 2: return "C:/Biblioteca/Dados/usuarios.txt";
        case 3: return "C:/Biblioteca/Dados/emprestimos.txt";
        default: return "C:/Biblioteca/Dados/default.txt";
    }
}






// ============================
// FUNCAO DE CADASTRO DE LIVROS
// ============================

void cadastrolivro(char* Local) {
    struct CastroLivro novo, atual;
    int quantia;

    printf("\n==================================\n");
    printf("======= CADASTRO DE LIVROS =======\n");
    printf("==================================\n \n");

    printf("Quantos livros deseja cadastrar? ");
    scanf("%d", &quantia);

    for (int i = 0; i < quantia; i++) {
        FILE* arquivo = fopen(Local, "r");
        FILE* temp = fopen("C:/Biblioteca/Dados/temp.txt", "w");

        if (temp == NULL) {
            printf("Erro ao criar arquivo temporario.\n");
            return;
        }

        bool encontrado = false;

        printf("\n ==== Livro %d ====\n \n", i + 1);
        printf("Codigo do livro: ");
        scanf("%d", &novo.codigo);

        printf("Digite o titulo: ");
        scanf(" %99[^\n]", novo.titulo);
        getchar();

        printf("Digite o autor: ");
        scanf(" %79[^\n]", novo.autor);
        getchar();

        printf("Digite a editora: ");
        scanf(" %59[^\n]", novo.editora);
        getchar();

        printf("Ano de publicacao: ");
        scanf("%d", &novo.ano_publicacao);

        novo.exemplares_disponiveis = 1;

        if (arquivo == NULL) {
            // Arquivo ainda nao existe
            fprintf(temp, "%d;%s;%s;%s;%d;%d\n",
                    novo.codigo, novo.titulo, novo.autor,
                    novo.editora, novo.ano_publicacao,
                    novo.exemplares_disponiveis);
        } else {
            // Copia registros existentes e ajusta se ja existe
            while (fscanf(arquivo, "%d;%99[^;];%79[^;];%59[^;];%d;%d",
                          &atual.codigo,
                          atual.titulo,
                          atual.autor,
                          atual.editora,
                          &atual.ano_publicacao,
                          &atual.exemplares_disponiveis) == 6) {
                if (atual.codigo == novo.codigo) {
                    printf("Livro ja existe! Adicionando a exemplares...\n");
                    atual.exemplares_disponiveis += 1;
                    encontrado = true;
                }

                fprintf(temp, "%d;%s;%s;%s;%d;%d\n",
                        atual.codigo, atual.titulo, atual.autor,
                        atual.editora, atual.ano_publicacao,
                        atual.exemplares_disponiveis);
            }

            if (!encontrado) {
                // Adiciona novo livro
                fprintf(temp, "%d;%s;%s;%s;%d;%d\n",
                        novo.codigo, novo.titulo, novo.autor,
                        novo.editora, novo.ano_publicacao,
                        novo.exemplares_disponiveis);
            }
        }

        if (arquivo != NULL) fclose(arquivo);
        fclose(temp);

        remove(Local);
        rename("C:/Biblioteca/Dados/temp.txt", Local);

        printf("Livro cadastrado/atualizado!\n");
    }
}

// ============================
// FUNCAO DE CADASTRO DE USUARIOS
// ============================

void cadastroUsuario(char* Local) {
    struct CastroUsuario novo;
    bool encontrado;
    int quantia;
    
    printf("\n==================================\n");
    printf("====== CADASTRO DE USUARIOS ======\n");
    printf("==================================\n \n");


    printf("Quantos usuarios deseja cadastrar? ");
    scanf("%d", &quantia);

    FILE* arquivo = fopen(Local, "r");

    struct CastroUsuario lista[500];
    int total = 0;

    if (arquivo != NULL) {
        while (fscanf(arquivo, "%d;%99[^;];%49[^;];%14[^;];%d;%d;%d",
                      &lista[total].matricula,
                      lista[total].nome,
                      lista[total].curso,
                      lista[total].telefone,
                      &lista[total].dia,
                      &lista[total].mes,
                      &lista[total].ano) == 7) {
            total++;
        }
        fclose(arquivo);
    }

    for (int i = 0; i < quantia; i++) {
   printf("\n====== Cadastro %d ======\n", i + 1);

        printf("Matricula do usuario: ");
        scanf("%d", &novo.matricula);

        printf("Nome completo: ");
        scanf(" %99[^\n]", novo.nome);

        printf("Curso: ");
        scanf(" %49[^\n]", novo.curso);

        printf("Telefone: ");
        scanf(" %14[^\n]", novo.telefone);

        printf("Dia: ");
        scanf("%d", &novo.dia);

        printf("Mes: ");
        scanf("%d", &novo.mes);

        printf("Ano: ");
        scanf("%d", &novo.ano);

        encontrado = false;

        for (int j = 0; j < total; j++) {
            if (lista[j].matricula == novo.matricula) {
                encontrado = true;
                printf("Usuario ja cadastrado! Deseja alterar?\n");
                printf("1 - Sim\n2 - Nao\n");
                int opcao;
                scanf("%d", &opcao);

                if (opcao == 1) {
                    lista[j] = novo;
                }
                break;
            }
        }

        if (!encontrado) {
            lista[total] = novo;
            total++;
        }
    }

    FILE* temp = fopen("C:/Biblioteca/Dados/temp.txt", "w");

    if (temp == NULL) {
        printf("ERRO ao salvar dados.\n");
        return;
    }

    for (int i = 0; i < total; i++) {
        fprintf(temp, "%d;%s;%s;%s;%d;%d;%d\n",
                lista[i].matricula,
                lista[i].nome,
                lista[i].curso,
                lista[i].telefone,
                lista[i].dia,
                lista[i].mes,
                lista[i].ano);
    }

    fclose(temp);
    remove(Local);
    rename("C:/Biblioteca/Dados/temp.txt", Local);

    printf("\nTodos os usuarios foram cadastrados/atualizados com sucesso!\n");
}

// ============================
// FUNCAO PARA REALIZAR EMPRESTIMO
// ============================

void realizarEmprestimo(char* Local) {
    struct CasdrastoMatricula EmprestimoAt, EmprestimoNV;

    FILE* arquivo = fopen(Local, "a");
    FILE* lerarq = fopen(Local, "r");

    if (arquivo == NULL || lerarq == NULL) {
        printf("Erro ao abrir o arquivo de emprestimos.\n");
        return;
    }

    printf("\n===================================\n");
    printf("======= REALIZAR EMPRESTIMO =======\n");
    printf("===================================\n \n");

    printf("Matricula do usuario: ");
    scanf("%d", &EmprestimoNV.matricula);

    printf("Codigo do livro: ");
    scanf("%d", &EmprestimoNV.codigo);

    // DATA ATUAL
    time_t agora;
    time(&agora);
    struct tm dataAtual = *localtime(&agora);

    // DATA DE ENTREGA (+7 dias)
    struct tm dataEntrega = dataAtual;
    dataEntrega.tm_mday += 7;
    mktime(&dataEntrega);

    // =============================
    //  ACHAR O MAIOR CODIGO
    // =============================

    int codigoLido, maiorCodigo = 0;
    int dia, mes, ano;
    int diaDev, mesDev, anoDev;
    char status[16];

    while (fscanf(lerarq, "%d;%d;%d;%d;%d;%d;%d;%d;%d;%15[^;\n]",
                  &codigoLido,
                  &EmprestimoAt.matricula,
                  &EmprestimoAt.codigo,
                  &dia, &mes, &ano,
                  &diaDev, &mesDev, &anoDev,
                  status) == 10) {
        if (codigoLido > maiorCodigo)
            maiorCodigo = codigoLido;
    }

    int novoCodigo = maiorCodigo + 1;
    rewind(lerarq);

    // =============================
    // VERIFICAR EMPRESTIMO ATIVO
    // =============================

    bool temEmprestimoAtivo = false;

    while (fscanf(lerarq, "%d;%d;%d;%d;%d;%d;%d;%d;%d;%15[^;\n]",
                  &codigoLido,
                  &EmprestimoAt.matricula,
                  &EmprestimoAt.codigo,
                  &dia, &mes, &ano,
                  &diaDev, &mesDev, &anoDev,
                  status) == 10) {
        if (EmprestimoNV.matricula == EmprestimoAt.matricula &&
            strcmp(status, "ativo") == 0) {
            temEmprestimoAtivo = true;
            break;
        }
    }

    if (temEmprestimoAtivo) {
        printf("\nO usuario ja possui emprestimo ativo.\n");
        printf("Deseja fazer outro?\n1 - Sim\n2 - Nao\n> ");
        int escolha;
        scanf("%d", &escolha);

        if (escolha == 2) {
            printf("Emprestimo cancelado.\n");
            fclose(lerarq);
            fclose(arquivo);
            return;
        }
    }

    // =============================
    // ESCREVER NOVO EMPRESTIMO
    // =============================

    fprintf(arquivo, "%d;%d;%d;%d;%d;%d;%d;%d;%d;%s\n",
            novoCodigo,
            EmprestimoNV.matricula,
            EmprestimoNV.codigo,
            dataAtual.tm_mday,
            dataAtual.tm_mon + 1,
            dataAtual.tm_year + 1900,
            dataEntrega.tm_mday,
            dataEntrega.tm_mon + 1,
            dataEntrega.tm_year + 1900,
            "ativo");

    printf("\nEmprestimo realizado com sucesso!\n");
    printf("Codigo do emprestimo: %d\n", novoCodigo);

    fclose(lerarq);
    fclose(arquivo);
}


// ============================
// FUNCAO PARA REALIZAR DEVOLUCAO
// ============================

void realizarDevolucao(char* Local) {
    FILE* arquivo = fopen(Local, "r");
    FILE* temp = fopen("C:/Biblioteca/Dados/temp.txt", "w");

    if (arquivo == NULL || temp == NULL) {
        printf("Erro ao abrir arquivos de devolucao.\n");
        return;
    }

    int codigoDev;
    
    printf("\n===================================\n");
    printf("======== REALIZAR DEVOLUCAO ========\n");
    printf("====================================\n \n");



    printf("Codigo do emprestimo: ");
    scanf("%d", &codigoDev);

    int codigo, matricula, codLivro;
    int dia, mes, ano;
    int diaDev, mesDev, anoDev;
    char status[16];
    bool encontrado = false;

    while (fscanf(arquivo, "%d;%d;%d;%d;%d;%d;%d;%d;%d;%15[^;\n]",
                  &codigo, &matricula, &codLivro,
                  &dia, &mes, &ano,
                  &diaDev, &mesDev, &anoDev,
                  status) == 10) {

        if (codigo == codigoDev) {
            encontrado = true;

            if (strcmp(status, "devolvido") == 0) {
                printf("Este emprestimo ja foi devolvido antes.\n");
            } else {
                printf("Devolucao registrada com sucesso!\n");
                strcpy(status, "devolvido");
            }
        }

        fprintf(temp, "%d;%d;%d;%d;%d;%d;%d;%d;%d;%s\n",
                codigo, matricula, codLivro,
                dia, mes, ano,
                diaDev, mesDev, anoDev,
                status);
    }

    if (!encontrado)
        printf("Codigo de emprestimo nao encontrado.\n");

    fclose(arquivo);
    fclose(temp);
    remove(Local);
    rename("C:/Biblioteca/Dados/temp.txt", Local);
}

// ============================
// FUNCAO PARA LISTAR EMPRESTIMOS ATIVOS
// ============================

void emprestimosAtivos(char* Local) {
    FILE* arquivo = fopen(Local, "r");

    if (arquivo == NULL) {
        printf("Erro ao abrir arquivo de emprestimos.\n");
        return;
    }

    int codigo, matricula, codLivro;
    int dia, mes, ano;
    int diaDev, mesDev, anoDev;
    char status[16];
    bool achou = false;

    printf("===================================\n");
    printf("======= EMPRESTIMOS ATIVOS ========\n");
    printf("===================================\n \n");

    while (fscanf(arquivo, "%d;%d;%d;%d;%d;%d;%d;%d;%d;%15[^;\n]",
                  &codigo, &matricula, &codLivro,
                  &dia, &mes, &ano,
                  &diaDev, &mesDev, &anoDev,
                  status) == 10) {

        if (strcmp(status, "ativo") == 0) {
            achou = true;
            printf("Codigo emprestimo: %d\n", codigo);
            printf("Matricula usuario: %d\n", matricula);
            printf("Codigo do livro : %d\n", codLivro);
            printf("Data emprestimo: %02d/%02d/%04d\n", dia, mes, ano);
            printf("Devolver ate  : %02d/%02d/%04d\n", diaDev, mesDev, anoDev);
            printf("---------------------------------\n");
        }
    }

    if (!achou)
        printf("Nenhum emprestimo ativo encontrado.\n");

    fclose(arquivo);
}

// ============================
// FUNCAO PARA PESQUISAR LIVROS
// ============================

void pesquisarLivro(char* Local) {
    FILE* arquivo = fopen(Local, "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo de livros.\n");
        return;
    }

    int codigoBuscado;

    printf("\n===================================\n");
    printf("====== PESQUISAR DE LIVROS ========\n");
    printf("===================================\n \n");

    printf("Digite o codigo do livro: ");
    scanf("%d", &codigoBuscado);

    int codigo, ano, quantidade;
    char titulo[100], autor[100], editora[100];
    int encontrado = 0;

    while (fscanf(arquivo, "%d;%99[^;];%99[^;];%99[^;];%d;%d\n",
                  &codigo, titulo, autor, editora, &ano, &quantidade) == 6) {

        if (codigo == codigoBuscado) {
            printf("\n=== LIVRO ENCONTRADO ===\n");
            printf("Codigo: %d\n", codigo);
            printf("Titulo: %s\n", titulo);
            printf("Autor: %s\n", autor);
            printf("Editora: %s\n", editora);
            printf("Ano: %d\n", ano);
            printf("Quantidade: %d\n", quantidade);
            encontrado = 1;
            break;
        }
    }

    if (!encontrado)
        printf("Nenhum livro encontrado com este codigo.\n");

    fclose(arquivo);
}

// ============================
// FUNCAO PARA PESQUISAR USUARIOS
// ============================

void pesquisarUsuario(char* Local) {
    FILE* arquivo = fopen(Local, "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo de usuarios.\n");
        return;
    }

    printf("\n====================================\n");
    printf("======= PESQUISA DE USUARIOS =======\n");
    printf("====================================\n \n");

    int matriculaBuscada;
    printf("Digite a matricula do usuario: ");
    scanf("%d", &matriculaBuscada);

    int matricula, dia, mes, ano;
    char nome[100], curso[100], telefone[20];
    int encontrado = 0;

    while (fscanf(arquivo, "%d;%99[^;];%99[^;];%19[^;];%d;%d;%d\n",
                  &matricula, nome, curso, telefone, &dia, &mes, &ano) == 7) {

        if (matricula == matriculaBuscada) {
            printf("\n=== USUARIO ENCONTRADO ===\n");
            printf("Matricula: %d\n", matricula);
            printf("Nome: %s\n", nome);
            printf("Curso: %s\n", curso);
            printf("Telefone: %s\n", telefone);
            printf("Cadastro: %02d/%02d/%04d\n", dia, mes, ano);
            encontrado = 1;
            break;
        }
    }

    if (!encontrado)
        printf("Nenhum usuario encontrado com essa matricula.\n");

    fclose(arquivo);
}

// ============================
// RELATORIO DE USUARIOS ATRASADOS
// ============================

void relatorioUsuariosAtrasados(char* Local) {
    FILE* arquivo = fopen(Local, "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir arquivo de emprestimos.\n");
        return;
    }

    time_t agora = time(NULL);
    struct tm dataAtual = *localtime(&agora);

    int codigo, matricula, codLivro;
    int dia, mes, ano;
    int diaDev, mesDev, anoDev;
    char status[16];
    bool encontrou = false;

    printf("\n==================================\n");
    printf("====== USUARIOS COM ATRASO =======\n");
    printf("==================================\n \n");

    while (fscanf(arquivo, "%d;%d;%d;%d;%d;%d;%d;%d;%d;%15[^;\n]",
                  &codigo, &matricula, &codLivro,
                  &dia, &mes, &ano,
                  &diaDev, &mesDev, &anoDev,
                  status) == 10) {

        if (strcmp(status, "ativo") == 0) {
            struct tm dt = {0};
            dt.tm_mday = diaDev;
            dt.tm_mon  = mesDev - 1;
            dt.tm_year = anoDev - 1900;

            time_t limite = mktime(&dt);

            if (limite < agora) {
                printf("Matricula %d esta atrasada! (Devia devolver: %02d/%02d/%04d)\n",
                       matricula, diaDev, mesDev, anoDev);
                encontrou = true;
            }
        }
    }

    if (!encontrou)
        printf("Nenhum usuario atrasado.\n");

    fclose(arquivo);
}

// ============================
// BUSCA AVANCADA DE LIVROS
// ============================



void buscaAvancadaLivros(char* Local) {
    FILE* arquivo = fopen(Local, "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir arquivo de livros.\n");
        return;
    }

    char termo[100];

    printf("\n================================\n");
    printf("=== BUSCA AVANCADA DE LIVROS ===\n");
    printf("================================\n \n");

    printf("Digite termo de busca (titulo, autor, editora ou ano): ");
    scanf(" %99[^\n]", termo);

    int codigo, ano, qtd;
    char titulo[100], autor[80], editora[60];
    bool achou = false;

    printf("\n====== RESULTADOS DA BUSCA ======\n");

    while (fscanf(arquivo, "%d;%99[^;];%79[^;];%59[^;];%d;%d",
                  &codigo, titulo, autor, editora, &ano, &qtd) == 6) {

        if (strstr(titulo, termo) ||
            strstr(autor, termo) ||
            strstr(editora, termo) ||
            ano == atoi(termo)) {
            achou = true;
            printf("Codigo: %d, Nome: %s, Autor(a): %s, Quantidade disponivel: %d\n", 
            codigo, titulo, autor, qtd);
        }
    }

    if (!achou)
        printf("Nenhum resultado encontrado.\n");

    fclose(arquivo);
}

// ============================
// RENOVACAO DE EMPRESTIMO
// ============================



void renovarEmprestimo(char* Local) {
    FILE* arquivo = fopen(Local, "r");
    FILE* temp = fopen("C:/Biblioteca/Dados/temp.txt", "w");

    if (!arquivo || !temp) {
        printf("Erro ao abrir arquivos.\n");
        return;
    }

    int codigoBuscado;

    printf("\n====================================\n");
    printf("===== RENOVACAO DE EMPRESTIMOS =====\n");
    printf("====================================\n \n");

    printf("Codigo do emprestimo para renovar: ");
    scanf("%d", &codigoBuscado);

    int codigo, matricula, codLivro;
    int dia, mes, ano, diaDev, mesDev, anoDev;
    char status[16];
    bool renovado = false;

    while (fscanf(arquivo, "%d;%d;%d;%d;%d;%d;%d;%d;%d;%15[^;\n]",
                  &codigo, &matricula, &codLivro,
                  &dia, &mes, &ano,
                  &diaDev, &mesDev, &anoDev,
                  status) == 10) {

        if (codigo == codigoBuscado && strcmp(status, "ativo") == 0) {
            struct tm dt = {0};
            dt.tm_mday = diaDev + 7;
            dt.tm_mon  = mesDev - 1;
            dt.tm_year = anoDev - 1900;
            mktime(&dt);

            diaDev = dt.tm_mday;
            mesDev = dt.tm_mon + 1;
            anoDev = dt.tm_year + 1900;

            renovado = true;
            printf("Renovado! Nova data: %02d/%02d/%04d\n", diaDev, mesDev, anoDev);
        }

        fprintf(temp, "%d;%d;%d;%d;%d;%d;%d;%d;%d;%s\n",
                codigo, matricula, codLivro,
                dia, mes, ano,
                diaDev, mesDev, anoDev,
                status);
    }

    if (!renovado)
        printf("Emprestimo nao encontrado ou ja devolvido.\n");

    fclose(arquivo);
    fclose(temp);
    remove(Local);
    rename("C:/Biblioteca/Dados/temp.txt", Local);
}
