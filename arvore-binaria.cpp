#include <iostream>
#include <string>

using namespace std;

struct Aluno {
    int matricula;
    string nome;
    string curso;
};

struct NO {
    Aluno aluno;
    NO* esq;
    NO* dir;
};

typedef NO* ArvBin;

ArvBin* cria_ArvBin() {
    ArvBin* raiz = new ArvBin;
    if (raiz != nullptr)
        *raiz = nullptr;
    return raiz;
}

void libera_NO(NO* no) {
    if (no == nullptr)
        return;
    libera_NO(no->esq);
    libera_NO(no->dir);
    delete no;
}

void libera_ArvBin(ArvBin* raiz) {
    if (raiz == nullptr)
        return;
    libera_NO(*raiz);
    delete raiz;
}

bool insere_ArvBin(ArvBin* raiz, const Aluno& aluno) {
    if (raiz == nullptr)
        return false;

    NO* novo = new NO;
    novo->aluno = aluno;
    novo->esq = nullptr;
    novo->dir = nullptr;

    if (*raiz == nullptr) {
        *raiz = novo;
        return true;
    }

    NO* atual = *raiz;
    NO* pai = nullptr;

    while (atual != nullptr) {
        pai = atual;
        if (aluno.nome < atual->aluno.nome) {
            atual = atual->esq;
        } else if (aluno.nome > atual->aluno.nome) {
            atual = atual->dir;
        } else {
            delete novo;
            return false;
        }
    }

    if (aluno.nome < pai->aluno.nome)
        pai->esq = novo;
    else
        pai->dir = novo;

    return true;
}

NO* busca_ArvBin(ArvBin* raiz, string nome) {
    if (raiz == nullptr || *raiz == nullptr)
        return nullptr;

    NO* atual = *raiz;
    while (atual != nullptr) {
        if (nome == atual->aluno.nome)
            return atual;
        if (nome < atual->aluno.nome)
            atual = atual->esq;
        else
            atual = atual->dir;
    }

    return nullptr;
}

void emOrdem(NO* no) {
    if (no == nullptr)
        return;
    emOrdem(no->esq);
    cout << "Matricula: " << no->aluno.matricula << " | Nome: " << no->aluno.nome << " | Curso: " << no->aluno.curso << "\n";
    emOrdem(no->dir);
}

int contaNos(NO* no) {
    if (no == nullptr)
        return 0;
    return 1 + contaNos(no->esq) + contaNos(no->dir);
}

int altura(NO* no) {
    if (no == nullptr)
        return 0;
    int alturaEsq = altura(no->esq);
    int alturaDir = altura(no->dir);
    return 1 + (alturaEsq > alturaDir ? alturaEsq : alturaDir);
}

void limpaEntrada() {
    char ch;
    while (cin.get(ch) && ch != '\n');
}

void aguardaTecla() {
    cout << "\nPressione ENTER para continuar...";
    limpaEntrada();
}

Aluno lerAluno() {
    Aluno aluno;
    cout << "Numero de matricula: ";
    cin >> aluno.matricula;
    limpaEntrada();
    cout << "Nome completo: ";
    char nomeBuffer[200];
    cin.getline(nomeBuffer, sizeof(nomeBuffer));
    aluno.nome = nomeBuffer;
    cout << "Curso: ";
    char cursoBuffer[200];
    cin.getline(cursoBuffer, sizeof(cursoBuffer));
    aluno.curso = cursoBuffer;
    return aluno;
}

int main() {
    ArvBin* raiz = cria_ArvBin();
    int opcao = 0;

    do {
        cout << "\n=== Cadastro de Alunos (Arvore Binaria) ===\n";
        cout << "1. Inserir aluno\n";
        cout << "2. Buscar aluno por nome\n";
        cout << "3. Exibir todos os alunos em ordem alfabetica\n";
        cout << "4. Exibir informacoes da arvore\n";
        cout << "5. Sair\n";
        cout << "Escolha uma opcao: ";
        cin >> opcao;
        limpaEntrada();

        switch (opcao) {
            case 1: {
                Aluno aluno = lerAluno();
                if (insere_ArvBin(raiz, aluno))
                    cout << "Aluno cadastrado com sucesso!\n";
                else
                    cout << "Erro: ja existe um aluno cadastrado com esse nome.\n";
                aguardaTecla();
                break;
            }
            case 2: {
                cout << "Nome do aluno para buscar: ";
                char nomeBuffer[200];
                cin.getline(nomeBuffer, sizeof(nomeBuffer));
                string nome = nomeBuffer;
                NO* resultado = busca_ArvBin(raiz, nome);
                if (resultado != nullptr) {
                    cout << "Aluno encontrado:\n";
                    cout << "Matricula: " << resultado->aluno.matricula << "\n";
                    cout << "Nome: " << resultado->aluno.nome << "\n";
                    cout << "Curso: " << resultado->aluno.curso << "\n";
                } else {
                    cout << "Aluno nao encontrado.\n";
                }
                aguardaTecla();
                break;
            }
            case 3: {
                if (*raiz == nullptr) {
                    cout << "Nenhum aluno cadastrado.\n";
                } else {
                    cout << "\nLista de alunos em ordem alfabetica:\n";
                    emOrdem(*raiz);
                }
                aguardaTecla();
                break;
            }
            case 4: {
                int total = contaNos(*raiz);
                int h = altura(*raiz);
                cout << "Quantidade total de alunos: " << total << "\n";
                cout << "Altura da arvore: " << h << "\n";
                aguardaTecla();
                break;
            }
            case 5:
                cout << "Saindo...\n";
                break;
            default:
                cout << "Opcao invalida. Tente novamente.\n";
                aguardaTecla();
                break;
        }
    } while (opcao != 5);

    libera_ArvBin(raiz);
    return 0;
}
