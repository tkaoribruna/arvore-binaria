// Discentes: Bruna Kaori, Daniel Durante e Fernando de Souza
// Programa de arvore binaria de busca para cadastro de alunos.
// Os comentarios foram escritos de forma didatica para facilitar o estudo.

#include <iostream>
#include <string>
#include <limits>

using namespace std;

// Estrutura que representa um aluno.
// Ela armazena os dados principais que serao guardados na arvore.
struct Aluno {
    // Numero de matricula do aluno.
    int matricula;
    // Nome completo do aluno.
    string nome;
    // Curso do aluno.
    string curso;
};

// Estrutura de um no da arvore binaria.
// Cada no guarda um aluno e dois ponteiros para os filhos esquerdo e direito.
struct NO {
    // Dados do aluno armazenado neste no.
    Aluno dados;
    // Ponteiro para a subarvore esquerda.
    NO* esq;
    // Ponteiro para a subarvore direita.
    NO* dir;
};

// ArvBin e um apelido para ponteiro de NO.
// Isso facilita a leitura quando falamos da raiz da arvore.
typedef NO* ArvBin;

// Cria uma arvore vazia.
// A funcao aloca memoria para o ponteiro da raiz e o inicializa com nullptr.
ArvBin* cria_ArvBin() {
    // Reserva memoria para guardar o endereco da raiz.
    ArvBin* raiz = new ArvBin;

    // Se a alocacao funcionou, a arvore comeca vazia.
    if (raiz != nullptr)
        *raiz = nullptr;

    // Retorna o endereco do ponteiro da raiz.
    return raiz;
}

// Libera recursivamente todos os nos da arvore.
// A ordem e importante: primeiro os filhos, depois o no atual.
void libera_NO(NO* no) {
    // Se o no nao existir, nao ha nada para liberar.
    if (no == nullptr)
        return;

    // Libera toda a subarvore da esquerda.
    libera_NO(no->esq);
    // Libera toda a subarvore da direita.
    libera_NO(no->dir);

    // Depois de liberar os filhos, libera o no atual.
    delete no;
}

// Libera a estrutura completa da arvore.
// Primeiro libera os nos e depois libera o ponteiro da raiz.
void libera_ArvBin(ArvBin* raiz) {
    // Se o ponteiro da arvore nao existir, nao ha nada para fazer.
    if (raiz == nullptr)
        return;

    // Libera todos os nos ligados a raiz.
    libera_NO(*raiz);
    // Libera o ponteiro que guardava a raiz.
    delete raiz;
}

// Insere um aluno na arvore de acordo com a ordem alfabetica do nome.
// Se o nome for menor, vai para a esquerda; se for maior ou igual, vai para a direita.
bool insere_ArvBin(ArvBin* raiz, Aluno novoAluno) {
    // Se a arvore nao existir, a operacao falha.
    if (raiz == nullptr)
        return false;

    // Cria um novo no para armazenar o aluno.
    NO* novo = new NO;
    // Copia os dados recebidos para dentro do no.
    novo->dados = novoAluno;
    // Inicialmente, o novo no nao tem filhos.
    novo->esq = nullptr;
    novo->dir = nullptr;

    // Se a arvore estiver vazia, o novo no vira a raiz.
    if (*raiz == nullptr) {
        *raiz = novo;
        return true;
    }

    // Comeca a procura a partir da raiz atual.
    NO* atual = *raiz;

    // Continua andando pela arvore ate encontrar um lugar vazio.
    while (true) {
        // Se o nome novo vier antes do nome atual, desce para a esquerda.
        if (novoAluno.nome < atual->dados.nome) {
            // Se a esquerda estiver vazia, insere aqui.
            if (atual->esq == nullptr) {
                atual->esq = novo;
                return true;
            }

            // Caso contrario, continua andando pela subarvore esquerda.
            atual = atual->esq;
        }
        else {
            // Se nao vier antes, a insercao vai para a direita.
            if (atual->dir == nullptr) {
                atual->dir = novo;
                return true;
            }

            // Caso a direita ja esteja ocupada, continua descendo.
            atual = atual->dir;
        }
    }
}

// Percorre a arvore em ordem crescente: esquerda, no atual e direita.
// Esse tipo de percurso mostra os nomes em ordem alfabetica.
void emOrdem(NO* no) {
    // Se o no for nulo, significa que chegamos ao fim desse ramo.
    if (no == nullptr)
        return;

    // Primeiro visita toda a subarvore esquerda.
    emOrdem(no->esq);

    // Depois mostra o aluno armazenado no no atual.
    cout << no->dados.nome << " - Matricula: " << no->dados.matricula
         << " - Curso: " << no->dados.curso << endl;

    // Por fim visita a subarvore direita.
    emOrdem(no->dir);
}

// Busca um aluno pelo nome, usando a propriedade da arvore binaria de busca.
// Se o nome buscado for menor, a busca vai para a esquerda; se for maior, para a direita.
NO* buscaAluno(NO* no, string nomeBusca) {
    // Se o ponteiro for nulo, o aluno nao foi encontrado nesse caminho.
    if (no == nullptr)
        return nullptr;

    // Se o nome do no atual for exatamente o que procuramos, encontramos o aluno.
    if (nomeBusca == no->dados.nome)
        return no;

    // Se o nome buscado vier antes do nome atual, busca no lado esquerdo.
    if (nomeBusca < no->dados.nome)
        return buscaAluno(no->esq, nomeBusca);

    // Caso contrario, busca no lado direito.
    return buscaAluno(no->dir, nomeBusca);
}

// Conta quantos alunos existem na arvore.
// O total e a soma do no atual com tudo que existe na esquerda e na direita.
int qtdAlunos(NO* no) {
    // Uma arvore vazia nao possui alunos.
    if (no == nullptr)
        return 0;

    // Conta o no atual e todos os nos abaixo dele.
    return 1 + qtdAlunos(no->esq) + qtdAlunos(no->dir);
}

// Calcula a altura da arvore.
// Aqui a altura e medida em numero de arestas, entao uma arvore vazia vale -1.
int alturaArv(NO* no) {
    // Se o no for nulo, a altura desse ramo e -1.
    if (no == nullptr)
        return -1;

    // Calcula a altura da subarvore esquerda.
    int altEsq = alturaArv(no->esq);
    // Calcula a altura da subarvore direita.
    int altDir = alturaArv(no->dir);

    // A altura do no atual e a maior entre esquerda e direita, mais 1.
    if (altEsq > altDir)
        return altEsq + 1;
    else
        return altDir + 1;
}

// Funcao principal com menu interativo.
int main() {
    // Cria a arvore vazia antes de iniciar o menu.
    ArvBin* raiz = cria_ArvBin();
    // Variavel que guarda a opcao digitada pelo usuario.
    int opcao;

    // O menu se repete ate o usuario escolher sair.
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
        // Le a opcao informada pelo usuario.
        cin >> opcao;
        // Limpa o restante da linha para permitir leituras com getline depois.
        cin.ignore();

        cout << endl;

        // Escolhe a acao de acordo com a opcao digitada.
        switch (opcao) {
            case 1: {
                // Estrutura temporaria para armazenar os dados do aluno.
                Aluno a;
                cout << "Inserir aluno" << endl;
                cout << "Matricula (apenas numeros): ";
                // Le a matricula do aluno e repete ate receber um numero valido.
                while (!(cin >> a.matricula)) {
                    cout << "Erro: digite apenas numeros para a matricula." << endl;
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Matricula (apenas numeros): ";
                }
                // Limpa o buffer para poder ler textos completos logo em seguida.
                cin.ignore();

                cout << "Nome: ";
                // Le o nome completo, incluindo espacos.
                getline(cin, a.nome);

                cout << "Curso: ";
                // Le o curso completo, incluindo espacos.
                getline(cin, a.curso);

                // Tenta inserir o aluno na arvore.
                if (!insere_ArvBin(raiz, a)) {
                    cout << "\nErro ao inserir aluno." << endl;
                }
                else {
                    cout << "\nAluno inserido com sucesso!" << endl;
                }
                break;
            }
            case 2: {
                // Guarda o nome que sera procurado.
                string nomeParaBuscar;
                cout << "Buscar Aluno" << endl;
                cout << "Digite o nome completo do aluno: ";
                // Le o nome completo informado pelo usuario.
                getline(cin, nomeParaBuscar);

                // Executa a busca a partir da raiz da arvore.
                NO* resultado = buscaAluno(*raiz, nomeParaBuscar);

                // Se encontrar, mostra os dados do aluno.
                if (resultado != nullptr) {
                    cout << "\nAluno encontrado com sucesso!" << endl;
                    cout << "Nome: " << resultado->dados.nome << endl;
                    cout << "Matricula: " << resultado->dados.matricula << endl;
                    cout << "Curso: " << resultado->dados.curso << endl;
                }
                else {
                    // Se nao encontrar, informa ao usuario.
                    cout << "\nAluno '" << nomeParaBuscar << "' nao encontrado." << endl;
                }
                break;
            }
            case 3:
                // Mostra a listagem alfabetica dos alunos.
                cout << "Listagem em ordem alfabetica" << endl;
                // Se a arvore estiver vazia, avisa o usuario.
                if (*raiz == nullptr) {
                    cout << "A arvore esta vazia." << endl;
                }
                else {
                    // Caso contrario, percorre e imprime todos os alunos.
                    emOrdem(*raiz);
                }
                break;

            case 4:
                // Mostra informacoes gerais sobre a estrutura.
                cout << "Informacoes da Arvore" << endl;
                // Exibe a quantidade total de alunos cadastrados.
                cout << "Quantidade total de alunos: " << qtdAlunos(*raiz) << endl;
                // Exibe a altura da arvore.
                cout << "Altura da arvore: " << alturaArv(*raiz) << endl;
                break;

            case 5:
                // Opcao para encerrar o programa.
                cout << "Saindo do programa" << endl;
                break;

            default:
                // Se o usuario digitar uma opcao invalida, entra aqui.
                cout << "Opcao invalida! Tente novamente." << endl;
                break;
        }

        // O programa continua enquanto a opcao nao for 5.
    } while (opcao != 5);

    // Libera toda a memoria alocada antes de encerrar o programa.
    libera_ArvBin(raiz);
    return 0;
}
