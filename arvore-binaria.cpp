//Discentes: Bruna Kaori, Daniel Durante e Fernando de Souza

#include <iostream>
#include <string>

using namespace std;

// Definição da estrutura do aluno
struct Aluno {
    int matricula;
    string nome;
    string curso;
};

// Definição do nó da árvore binária
struct NO {
    Aluno dados; 
    NO* esq;
    NO* dir;
};

// ArvBin é um ponteiro para NO
typedef NO* ArvBin;

// Cria uma árvore vazia
ArvBin* cria_ArvBin() {
    ArvBin* raiz = new ArvBin;

    if (raiz != nullptr)
        *raiz = nullptr;

    return raiz;
}

// Libera todos os nós da árvore
void libera_NO(NO* no) {
    if (no == nullptr)
        return;

    libera_NO(no->esq);
    libera_NO(no->dir);

    delete no;
}

// Libera a estrutura da árvore
void libera_ArvBin(ArvBin* raiz) {
    if (raiz == nullptr)
        return;

    libera_NO(*raiz);  
    delete raiz;       
}

// Função auxiliar para inserir um novo aluno
bool insere_ArvBin(ArvBin* raiz, Aluno novoAluno) {
    if (raiz == nullptr)
        return false;

    NO* novo = new NO;
    novo->dados = novoAluno;
    novo->esq = nullptr;
    novo->dir = nullptr;

    if (*raiz == nullptr) {
        *raiz = novo;
        return true;
    }

    NO* atual = *raiz;

    while (true) {
        if (novoAluno.nome < atual->dados.nome) {
            if (atual->esq == nullptr) {
                atual->esq = novo;
                return true;
            }
            atual = atual->esq;
        }
        else {
            if (atual->dir == nullptr) {
                atual->dir = novo;
                return true;
            }
            atual = atual->dir;
        }
    }
}

// Função para percorrer a árvore em ordem e exibir os alunos
void emOrdem(NO* no) {
    if (no == nullptr)
        return;

    emOrdem(no->esq);
    cout << no->dados.nome << " - Matricula: " << no->dados.matricula 
         << " - Curso: " << no->dados.curso << endl;
    emOrdem(no->dir);
}

// Função para buscar um aluno pelo nome
NO* buscaAluno(NO* no, string nomeBusca) {
    if (no == nullptr)
        return nullptr;

    if (nomeBusca == no->dados.nome)
        return no;

    if (nomeBusca < no->dados.nome)
        return buscaAluno(no->esq, nomeBusca);
    else
        return buscaAluno(no->dir, nomeBusca);
}

int qtdAlunos(NO* no) { // Calcula a quantidade total de alunos na árvore
    if (no == nullptr)
        return 0;
    
    return 1 + qtdAlunos(no->esq) + qtdAlunos(no->dir);
}

int alturaArv(NO* no) { // Calcula a altura da árvore
    if (no == nullptr)
        return -1; 

    int altEsq = alturaArv(no->esq);
    int altDir = alturaArv(no->dir);

    if (altEsq > altDir)
        return altEsq + 1;
    else
        return altDir + 1;
}

// Função principal com Menu Interativo
int main() {
    ArvBin* raiz = cria_ArvBin();
    int opcao;

    do {
        cout << "========================================" << endl;
        cout << "MENU" << endl;
        cout << "1. Inserir Aluno" << endl;
        cout << "2. Buscar Aluno por Nome" << endl;
        cout << "3. Exibir Alunos em Ordem Alfabetica" << endl;
        cout << "4. Exibir Informacoes da Arvore" << endl;
        cout << "5. Sair" << endl;
        cout << "========================================" << endl;
        cout << "Escolha uma opcao: ";
        cin >> opcao;
        cin.ignore(); // Limpa o buffer do teclado

        cout << endl;

        switch (opcao) {
            case 1: {
                Aluno a;
                cout << "Inserir aluno" << endl;
                cout << "Matricula (apenas numeros): ";
                cin >> a.matricula;
                cin.ignore(); // Limpa o buffer 

                cout << "Nome: ";
                getline(cin, a.nome);

                cout << "Curso: ";
                getline(cin, a.curso);

                if (!insere_ArvBin(raiz, a)) {
                    cout << "\nErro ao inserir aluno." << endl;
                } else {
                    cout << "\nAluno inserido com sucesso!" << endl;
                }
                break;
            }
            case 2: {
                string nomeParaBuscar;
                cout << "Buscar Aluno" << endl;
                cout << "Digite o nome completo do aluno: ";
                getline(cin, nomeParaBuscar);

                NO* resultado = buscaAluno(*raiz, nomeParaBuscar);
                if (resultado != nullptr) {
                    cout << "\nAluno encontrado com sucesso!" << endl;
                    cout << "Nome: " << resultado->dados.nome << endl;
                    cout << "Matricula: " << resultado->dados.matricula << endl;
                    cout << "Curso: " << resultado->dados.curso << endl;
                } else {
                    cout << "\nAluno '" << nomeParaBuscar << "' nao encontrado." << endl;
                }
                break;
            }
            case 3:
                cout << "Listagem em ordem alfabetica" << endl;
                if (*raiz == nullptr) {
                    cout << "A arvore esta vazia." << endl;
                } else {
                    emOrdem(*raiz);
                }
                break;

            case 4:
                cout << "Informacoes da Arvore" << endl;
                cout << "Quantidade total de alunos: " << qtdAlunos(*raiz) << endl;
                cout << "Altura da arvore: " << alturaArv(*raiz) << endl;
                break;

            case 5:
                cout << "Saindo do programa" << endl;
                break;

            default:
                cout << "Opcao invalida! Tente novamente." << endl;
                break;
        }

    } while (opcao != 5);

    libera_ArvBin(raiz); // Libera a memória alocada para a árvore
    return 0;
}
