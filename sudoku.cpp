/*
    Trabalho M3 - SUDOKU
    Disciplina: Algoritmos e Programação - UNIVALI
    Professor:  Michael Douglas Cabral Alves

    Autores:    
    Matheus Corrêa Francelino
    Matheus Alexandre Pontioli
    
    Dezembro/2026
*/

#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {

    srand(time(NULL));

    // Matriz principal pré-definida (Sudoku completo).
    // A partir dela, o gabarito de cada partida é gerado aleatoriamente.

    int principal[9][9] = {
        {4, 9, 5, 2, 8, 7, 3, 6, 1},
        {7, 2, 8, 6, 1, 3, 4, 9, 5},
        {3, 6, 1, 9, 5, 4, 7, 2, 8},
        {6, 5, 3, 8, 4, 9, 2, 1, 7},
        {9, 8, 4, 1, 7, 2, 6, 5, 3},
        {2, 1, 7, 5, 3, 6, 9, 8, 4},
        {1, 3, 2, 4, 6, 5, 8, 7, 9},
        {5, 4, 6, 7, 9, 8, 1, 3, 2},
        {8, 7, 9, 3, 2, 1, 5, 4, 6}
    };

    int gabarito[9][9];
    int jogo[9][9];

    // Dificuldade: 1 = Fácil, 2 = Média, 3 = Difícil
    int dificuldade = 2;                // Média é a dificuldade padrão
    string nomeDificuldade = "Média";   // nome exibido na tela

    char opcao;
    int i, j;

    do {
        // ============================ MENU ============================
        system("clear");
        cout << "\n\t===== SUDOKU =====" << endl;
        cout << "\n\t1 - Jogar" << endl;
        cout << "\t2 - Dificuldade" << endl;
        cout << "\t3 - Sobre" << endl;
        cout << "\t4 - Fim" << endl;
        cout << "\n\tDificuldade atual: " << nomeDificuldade << endl;
        cout << "\n\tDigite o número da opção desejada: ";

        cin >> opcao;
        cin.ignore(1000, '\n');   // descarta o resto da linha digitada

        switch (opcao) {

            // ========================== JOGAR ==========================
            case '1': {

                // Gera a matriz gabarito a partir da principal
                // 0 = sem modificação, 1 = transposta, 2 = invertida por linha, 3 = invertida por coluna
                int operacao = rand() % 4;

                for (i = 0; i < 9; i++) {
                    for (j = 0; j < 9; j++) {
                        switch (operacao) {
                            case 0: // Sem modificação
                                gabarito[i][j] = principal[i][j];
                                break;
                            case 1: // Transposta
                                gabarito[i][j] = principal[j][i];
                                break;
                            case 2: // Invertida por linha
                                gabarito[i][j] = principal[8 - i][j];
                                break;
                            case 3: // Invertida por coluna
                                gabarito[i][j] = principal[i][8 - j];
                                break;
                        }
                    }
                }

                // Gera a matriz jogo
                // Começa com todas as posições vazias
                for (i = 0; i < 9; i++) {
                    for (j = 0; j < 9; j++) {
                        jogo[i][j] = 0;
                    }
                }

                // Quantidade de posições reveladas conforme a dificuldade
                int qtdReveladas;
                if (dificuldade == 1) {
                    qtdReveladas = 40;      // Fácil: 50% de 81
                } else if (dificuldade == 2) {
                    qtdReveladas = 32;      // Média: 40% de 81
                } else {
                    qtdReveladas = 28;      // Difícil: 35% de 81
                }
                int reveladas = 0;

                // Sorteia posições aleatórias;
                // a mesma posição nunca é copiada duas vezes
                while (reveladas < qtdReveladas) {
                    int lin = rand() % 9;
                    int col = rand() % 9;
                    if (jogo[lin][col] == 0) {
                        jogo[lin][col] = gabarito[lin][col];
                        reveladas++;
                    }
                }

                // Laço da partida
                int vazias = 81 - qtdReveladas;  // posições que faltam preencher
                int jogadas = 0;                 // tentativas feitas pelo jogador
                bool desistiu = false;
                string mensagem = "";            // aviso exibido abaixo do tabuleiro

                while (vazias > 0 && !desistiu) {

                    // Exibe a matriz jogo antes de pedir as coordenadas
                    system("clear");
                    cout << "\n\t===== SUDOKU =====" << endl;
                    cout << "\tDificuldade: " << nomeDificuldade
                         << "   |   Jogadas: " << jogadas
                         << "   |   Faltam: " << vazias << endl << endl;

                    cout << "\t        1 2 3   4 5 6   7 8 9" << endl;
                    cout << "\t      +-------+-------+-------+      |Números restantes:" << endl;
                    for (i = 0; i < 9; i++) {
                        cout << "\t    " << i + 1 << " | ";
                        for (j = 0; j < 9; j++) {
                            if (jogo[i][j] == 0) {
                                cout << ". ";            // posição vazia
                            } else {
                                cout << jogo[i][j] << " ";
                            }
                            if (j % 3 == 2) {
                                cout << "| ";            // divisória dos blocos 3x3
                            }
                        }
                        // Contador de números restantes
                        int quantidade = 0;
                        for (int l = 0; l < 9; l++) {
                            for (int c = 0; c < 9; c++) {
                                if (jogo[l][c] == i + 1) {
                                    quantidade++;
                                }
                            }
                        }
                        cout << "     |Número " << i + 1 << ": ";
                        if (quantidade == 9) {
                            cout << "completo";
                        } else {
                            cout << 9 - quantidade << " restantes";
                        }

                        cout << endl;
                        if (i % 3 == 2) {
                            cout << "\t      +-------+-------+-------+" << endl;
                        }
                    }

                    // Mostra o aviso da jogada anterior
                    if (mensagem != "") {
                        cout << "\n\t" << mensagem << endl;
                        mensagem = "";
                    }

                    int linha, coluna, numero;

                    // Instruções exibidas acima das perguntas
                    cout << "\n\tDigite valores de 1 a 9." << endl;
                    cout << "\tPara voltar ao menu, digite 0 a qualquer momento." << endl;

                    // Leitura da linha (0 volta ao menu)
                    cout << "\n\tLinha: ";
                    cin >> linha;
                    if (cin.fail()) {               // digitou algo que não é número
                        cin.clear();
                        cin.ignore(1000, '\n');
                        mensagem = "Entrada inválida! Digite apenas números.";
                        continue;
                    }
                    cin.ignore(1000, '\n');
                    if (linha == 0) {
                        desistiu = true;
                        continue;
                    }
                    if (linha < 1 || linha > 9) {
                        mensagem = "Linha inválida! Digite um valor de 1 a 9.";
                        continue;
                    }

                    // Leitura da coluna (0 volta ao menu)
                    cout << "\tColuna: ";
                    cin >> coluna;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        mensagem = "Entrada inválida! Digite apenas números.";
                        continue;
                    }
                    cin.ignore(1000, '\n');
                    if (coluna == 0) {
                        desistiu = true;
                        continue;
                    }
                    if (coluna < 1 || coluna > 9) {
                        mensagem = "Coluna inválida! Digite um valor de 1 a 9.";
                        continue;
                    }

                    // O jogador só pode escolher posições vazias
                    if (jogo[linha - 1][coluna - 1] != 0) {
                        mensagem = "Essa posição já está preenchida! Escolha uma posição vazia.";
                        continue;
                    }

                    // Leitura do número (0 volta ao menu)
                    cout << "\tNúmero: ";
                    cin >> numero;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(1000, '\n');
                        mensagem = "Entrada inválida! Digite apenas números.";
                        continue;
                    }
                    cin.ignore(1000, '\n');
                    if (numero == 0) {
                        desistiu = true;
                        continue;
                    }
                    if (numero < 1 || numero > 9) {
                        mensagem = "Número inválido! Digite um valor de 1 a 9.";
                        continue;
                    }

                    // Jogada válida
                    jogadas++;
                    if (numero == gabarito[linha - 1][coluna - 1]) {
                        jogo[linha - 1][coluna - 1] = numero;
                        vazias--;
                        mensagem = "Correto! Número inserido.";
                    } else {
                        mensagem = "Número incorreto para essa posição! Tente novamente.";
                    }
                }

                // Fim da partida
                system("clear");
                if (!desistiu) {
                    // Exibe o tabuleiro completo e a mensagem de vitória
                    cout << "\n\t      +-------+-------+-------+" << endl;
                    for (i = 0; i < 9; i++) {
                        cout << "\t      | ";
                        for (j = 0; j < 9; j++) {
                            cout << jogo[i][j] << " ";
                            if (j % 3 == 2) {
                                cout << "| ";
                            }
                        }
                        cout << endl;
                        if (i % 3 == 2) {
                            cout << "\t      +-------+-------+-------+" << endl;
                        }
                    }
                    cout << "\n\t===== PARABÉNS, VOCÊ VENCEU! =====" << endl;
                    cout << "\n\tDificuldade: " << nomeDificuldade << endl;
                    cout << "\tQuantidade de jogadas: " << jogadas << endl;
                } else {
                    cout << "\n\tPartida encerrada antes de completar o tabuleiro." << endl;
                    cout << "\tJogadas realizadas: " << jogadas << endl;
                }

                cout << "\n\tPressione Enter para retornar ao menu.\n\t";
                cin.ignore(1000, '\n');
                break;
            }

            // ======================= DIFICULDADE =======================
            case '2': {
                char opDificuldade;

                system("clear");
                cout << "\n\t===== DIFICULDADE =====" << endl;
                cout << "\n\tDificuldade atual: " << nomeDificuldade << endl;
                cout << "\n\t1 - Fácil   (50% dos valores revelados)" << endl;
                cout << "\t2 - Média   (40% dos valores revelados)" << endl;
                cout << "\t3 - Difícil (35% dos valores revelados)" << endl;
                cout << "\n\t0 - Voltar ao menu" << endl;
                cout << "\n\tDigite o número da opção desejada: ";

                cin >> opDificuldade;
                cin.ignore(1000, '\n');

                if (opDificuldade == '1') {
                    dificuldade = 1;
                    nomeDificuldade = "Fácil";
                } else if (opDificuldade == '2') {
                    dificuldade = 2;
                    nomeDificuldade = "Média";
                } else if (opDificuldade == '3') {
                    dificuldade = 3;
                    nomeDificuldade = "Difícil";
                }

                // Com 0, volta direto ao menu sem alterar nada
                if (opDificuldade != '0') {
                    if (opDificuldade >= '1' && opDificuldade <= '3') {
                        cout << "\n\tDificuldade alterada para: " << nomeDificuldade << endl;
                    } else {
                        cout << "\n\tOpção inválida! A dificuldade continua: "
                             << nomeDificuldade << endl;
                    }

                    cout << "\n\tPressione Enter para retornar ao menu.\n\t";
                    cin.ignore(1000, '\n');
                }
                break;
            }

            // ========================== SOBRE ==========================
            case '3':
                system("clear");
                cout << "\n\t===== SOBRE =====" << endl;
                cout << "\n\tEquipe de Desenvolvimento" << endl;
                cout << "\t\tMatheus Corrêa Francelino" << endl;
                cout << "\t\tMatheus Alexandre Pontioli" << endl;
                cout << "\n\tDisciplina de Algoritmos e Programação" << endl;
                cout << "\tProfessor Michael Douglas Cabral Alves" << endl;
                cout << "\n\tUniversidade do Vale do Itajaí" << endl;
                cout << "\tDezembro/2026" << endl;
                cout << "\n\tPressione Enter para retornar ao menu.\n\t";
                cin.ignore(1000, '\n');
                break;

            // =========================== FIM ===========================
            case '4':
                system("clear");
                cout << "\n\tO programa foi encerrado." << endl;
                cout << "\tObrigado por jogar!" << endl;
                break;

            default:
                cout << "\n\tOpção inválida! Pressione Enter para tentar novamente.\n\t";
                cin.ignore(1000, '\n');
                break;
        }

    } while (opcao != '4');   // o programa só termina pela opção "Fim"

    return 0;
}
