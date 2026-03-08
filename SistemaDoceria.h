#ifndef SISTEMADOCERIA_H
#define SISTEMADOCERIA_H

#include <string>
#include <vector>
#include <fstream>
#include "Produto.h"
#include "Bolo.h"
#include "Categoria.h"
#include "Doce.h"

using namespace std;

class SistemaDoceria{
    private:
        vector <Produto*> produtos;
    public:
        int pesquisar(string nome){ 
            vector<int> encontrados; // Vetor que armazena os índices dos produtos que possuem o nome pesquisado
            for(int i = 0; i< produtos.size(); i++){
                if (produtos[i]-> getNome() == nome){ // Verifica se o nome do produto atual é igual ao nome buscado
                    encontrados.push_back(i); // Guarda o índice do produto encontrado
                }
            }
            if (encontrados.empty()){ // Caso nenhum produto tenha sido encontrado
                return -1;
            }else if (encontrados.size() == 1){ // Caso apenas um produto tenha sido encontrado retorna o indice desse produto
                return encontrados[0];
            }else{ // Caso existam vários produtos com o mesmo nome
                cout<< "\nForam encontrados multiplos produtos com o nome "<< nome << ":\n";
                for (int idx :encontrados){ // Mostra todos os produtos encontrados e seus índices
                    cout << "--- [INDICE: "<< idx << "] ---\n";
                    produtos[idx]->exibir();
                }
                // Usuário escolhe qual dos produtos deseja selecionar e retorna o indice escolhido
                int escolha;
                cout << "Digite o indice do produto que deseja selecionar: ";
                cin>> escolha;
                return escolha;
            } 
        }

        void inserir(){
            int tipo;
            cout << "1 - Bolo\n2- Doce\nEscolha: ";
            cin >> tipo;

            string nome, categoriaNome, entrada;
            float preco;
            int quantidade;
            double peso;

            cout << "Nome: ";
             cin.ignore(); 
            getline(cin, nome);
            cout << "Preço: ";
            cin >> entrada;
            // Troca vírgula por ponto
            for(char &c : entrada){
                if(c == ','){
                    c = '.';
                }
            }
            // Converte para float e evita crashar
            try{
                preco = stof(entrada);
            }catch(...){
                cout << "Preco invalido!\n";
                return;
            }
            cout << "Quantidade: ";
            cin >> quantidade;
            cout << "Categoria: ";
            cin.ignore(); 
            getline(cin, categoriaNome);

            Categoria cat(categoriaNome);
            
            if (tipo == 1){
                string sabor;
                cout <<  "Sabor: ";
                cin.ignore();
                getline(cin, sabor);
                cout << "Peso(em kg): ";
                cin >> peso;
                produtos.push_back(new Bolo(nome, preco, quantidade, cat, sabor, peso));
                cout << "Bolo cadastrado com sucesso!\n";
            }else {
                bool diet;
                string tipo;
                cout << "Diet? (1 para sim, 0 para não)";
                cin >> diet;
                cout << "Tipo do doce: ";
                cin.ignore();
                getline(cin, tipo);
                produtos.push_back(new Doce(nome, preco, quantidade, cat, tipo, diet));
                cout << "Doce cadastrado com sucesso!\n";
            }
        } 
        void listar(){
            if (produtos.empty()){
                cout << "Nenhum produto cadastrado. \n";
                return;
            }
            for (int i = 0; i < produtos.size(); i++){
                cout << " \n--- Indice "<< i << " ---\n";
                produtos[i]->exibir();
            }
        }
        void exibirUm(){
            string nome ;
            cout << "Digite o nome para pesquisar: ";
            cin >> nome;
            int i = pesquisar(nome);
            if (i != -1 && i < produtos.size()){
                cout << "\n--- Produto Encontrado ---\n";
                produtos[i]->exibir();
            }else {
                cout << "Produto não encontrado ou indice invalido.\n";
            }
        }
        void alterar(){
            string nome;
            cout << "Digite o nome para alterar: ";
            cin.ignore();
            getline(cin, nome);

            int i = pesquisar(nome);

            if (i != -1 && i < produtos.size()){
                float p;
                int q;
                cout << "\n-- Alterando dados de: "<< produtos[i]->getNome()<< " --\n";
                cout << "\n Novo Preço: ";
                cin >> p;
                cout << "Nova Quantidade: ";
                cin >> q;
                produtos[i]->setPreco(p);
                produtos[i]->setQuantidade(q);

                Bolo* boloPtr = dynamic_cast<Bolo*>(produtos[i]);
                if(boloPtr != nullptr){
                    string novoSabor;
                    float novoPeso;
                    cout << "Novo sabor: ";
                    cin.ignore();
                    getline(cin, novoSabor);

                    cout << "Novo peso(em kg): ";
                    boloPtr->setSaborBolo(novoSabor);
                    boloPtr->setPesoBolo(novoPeso);
                }else {
                    Doce* docePtr = dynamic_cast<Doce*>(produtos[i]);
                    if (docePtr != nullptr){
                        bool novoDiet;
                        cout << "Novo diet? (1 para sim, 0 para não)";
                        cin >> novoDiet;
                        
                    }
                }
            }
        }

};


#endif