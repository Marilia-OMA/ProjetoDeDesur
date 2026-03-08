#include <iostream>
#include <windows.h>
#include "SistemaDoceria.h"

using namespace std;

int main(){
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    setlocale(LC_ALL, "Portuguese");

    SistemaDoceria sistema;

    sistema.carregar();

    int op;

    do {
        cout << "\n====== MENU ======\n";
        cout << "1. Inserir\n";
        cout << "2. Listar todos\n";
        cout << "3. Exibir um (pesquisar por nome\n";
        cout << "4. Alterar (pesquisar por nome)\n";
        cout << "5. Remover (pesquisar por nome)\n";
        cout << "6. Exibir Relatorio\n";
        cout << "7. Sair\n";
        cout << "Escolha: ";
        cin >> op;

        if (cin.fail()) { //para caso alguém digitar letra ou palavra
            cin.clear(); 
            cin.ignore(10000, '\n'); 
            cout << "Entrada invalida! Por favor, digite um numero.\n";
            continue; 
        }

        switch (op){
            case 1: sistema.inserir(); break;
            case 2: sistema.listar(); break;
            case 3: sistema.exibirUm(); break;
            case 4: sistema.alterar(); break;
            case 5: sistema.remover(); break;
            case 6: sistema.relatorio(); break;
            case 7: cout << "Encerrando...\n"; break;
            default: cout << "Opcao Invalida!\n";
        }
    } while (op != 7);

    sistema.salvar();

    return 0;
}