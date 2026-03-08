#ifndef SISTEMADOCERIA_H
#define SISTEMADOCERIA_H

#include <string>
#include <vector>
#include <fstream>
#include <locale>
#include "Produto.h"
#include "Bolo.h"
#include "Categoria.h"
#include "Doce.h"

using namespace std;

class SistemaDoceria{
    private:
        vector <Produto*> produtos; // vetor que armazena todos os produtos

    public:

        int pesquisar(string nome){ 
            vector<int> encontrados; // guarda índices dos produtos encontrados

            for(int i = 0; i< produtos.size(); i++){ // percorre o vetor
                if (produtos[i]-> getNome() == nome){
                    encontrados.push_back(i); // salva índice encontrado
                }
            }

            if (encontrados.empty()){
                return -1; // nenhum produto encontrado

            }else if (encontrados.size() == 1){
                return encontrados[0]; // retorna o único índice

            }else{
                cout<< "\nForam encontrados multiplos produtos com o nome "<< nome << ":\n";

                for (int idx :encontrados){ // percorre vetor de índices
                    cout << "--- [INDICE: "<< idx << "] ---\n";
                    produtos[idx]->exibir();
                }

                int escolha;
                cout << "Digite o indice do produto que deseja selecionar: ";
                cin >> escolha;

                if(escolha >= 0 && escolha < produtos.size()){
                    return escolha; // retorna índice escolhido
                }else{
                    return -1;
                }
            } 
        }

        void inserir(){

            int tipo;
            cout << "1 - Bolo\n2 - Doce\nEscolha: ";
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

            for(char &c : entrada){ // troca vírgula por ponto
                if(c == ','){
                    c = '.';
                }
            }

            try{
                preco = stof(entrada); // converte para float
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
                getline(cin, sabor);

                cout << "Peso(em kg): ";
                cin >> peso;

                produtos.push_back(new Bolo(nome, preco, quantidade, cat, sabor, peso)); 
                // adiciona bolo ao vetor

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
                // adiciona doce ao vetor

                cout << "Doce cadastrado com sucesso!\n";
            }
        } 

        void listar(){

            if (produtos.empty()){ // verifica se vetor está vazio
                cout << "Nenhum produto cadastrado. \n";
                return;
            }

            for (int i = 0; i < produtos.size(); i++){
                cout << " \n--- Indice "<< i << " ---\n";
                produtos[i]->exibir(); // acessa elemento pelo índice
            }
        }

        void exibirUm(){

            string nome ;

            cout << "Digite o nome para pesquisar: ";
            cin.ignore();
            getline(cin, nome);

            int i = pesquisar(nome);

            if (i != -1 && i < produtos.size()){
                cout << "\n--- Produto Encontrado ---\n";
                produtos[i]->exibir();
            }else {
                cout << "Produto não encontrado.\n";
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

                cout << "\nNovo Preço: ";
                cin >> p;

                cout << "Nova Quantidade: ";
                cin >> q;

                produtos[i]->setPreco(p);
                produtos[i]->setQuantidade(q);

                Bolo* boloPtr = dynamic_cast<Bolo*>(produtos[i]); 
                // verifica se o produto é um Bolo

                if(boloPtr != nullptr){

                    string novoSabor;
                    float novoPeso;

                    cout << "Novo sabor: ";
                    cin.ignore();
                    getline(cin, novoSabor);

                    cout << "Novo peso(em kg): ";
                    cin >> novoPeso;

                    boloPtr->setSaborBolo(novoSabor);
                    boloPtr->setPesoBolo(novoPeso);

                }else {

                    Doce* docePtr = dynamic_cast<Doce*>(produtos[i]); 
                    // verifica se é Doce

                    if (docePtr != nullptr){

                        string novoTipo;
                        bool novoDiet;

                        cout << "Novo diet? (1 para sim, 0 para não): ";
                        cin >> novoDiet;

                        cout << "Novo tipo do doce: ";
                        cin.ignore();
                        getline(cin, novoTipo);

                        docePtr->setIfDiet(novoDiet);
                        docePtr->setTipoDeDoce(novoTipo);
                    }
                }

                cout << "Produto alterado com sucesso!\n";

            }else{
                cout << "Produto não encontrado.\n";
            }
        }

        void remover(){

            string nome;

            cout << "Nome para remover: ";
            cin.ignore();
            getline(cin, nome);

            int i = pesquisar(nome);

            if (i != -1 && i < produtos.size()){

                delete produtos[i]; // libera memória
                produtos.erase(produtos.begin() + i); // remove do vetor

                cout << "Removido com sucesso!\n";

            } else {
                cout << "Produto não encontrado.\n";
            }
        }

        void relatorio(){

            cout << "\n=== RELATORIO DE ESTOQUE ===\n";
            cout << "Total de produtos cadastrados: "<< produtos.size()<<"\n";

            int totalItens = 0;
            float valorTotalEstoque = 0.0;

            for(auto p : produtos){ // percorre vetor (range-based for)
                totalItens += p->getQuantidade();
                valorTotalEstoque += (p->getPreco() * p->getQuantidade());
            }

            cout << "Total de itens no estoque: "<< totalItens<<"\n";
            cout << "Valor total do estoque: "<< valorTotalEstoque<<"\n";
        }

        void salvar(){

            ofstream arq("dados.txt");

            if(arq.is_open()){
                for(auto p : produtos){ // percorre vetor
                    p->salvarDados(arq); // cada produto salva seus dados
                }

                arq.close();
                cout << "Dados salvos com sucesso!\n";
            }
        }

        void carregar(){

            ifstream arq("dados.txt");

            if(!arq.is_open()){
                cout << "Nenhum arquivo encontrado.\n";
                return;
            }

            string tipo, nome, catNome;
            string tempPreco, tempQtd;

            while(getline(arq, tipo, ';')){ // lê dados do arquivo

                getline(arq, nome, ';');
                getline(arq, tempPreco, ';');
                getline(arq, tempQtd, ';');
                getline(arq, catNome, ';');

                float preco = stof(tempPreco);
                int qtd = stoi(tempQtd);

                Categoria cat(catNome);

                if (tipo == "Bolo"){

                    string sabor, tempPeso;

                    getline(arq, sabor, ';');
                    getline(arq, tempPeso);

                    float peso = stof(tempPeso);

                    produtos.push_back(new Bolo(nome, preco, qtd, cat, sabor, peso));
                    // adiciona bolo ao vetor

                } else if(tipo == "Doce"){

                    string tempDiet, tipoDoce;

                    getline(arq, tempDiet, ';');
                    getline(arq, tipoDoce);

                    bool diet = stoi(tempDiet);

                    produtos.push_back(new Doce(nome, preco, qtd, cat, tipoDoce, diet));
                    // adiciona doce ao vetor
                }
            }

            arq.close();
            cout << "Dados carregados com sucesso!\n";
        }
};

#endif