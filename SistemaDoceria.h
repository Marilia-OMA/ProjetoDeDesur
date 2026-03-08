#ifndef SISTEMADOCERIA_H
#define SISTEMADOCERIA_H

#include <string>
#include <vector>
#include <fstream>
#include <locale>
#include <cctype>
#include "Produto.h"
#include "Bolo.h"
#include "Categoria.h"
#include "Doce.h"

using namespace std;

class SistemaDoceria{
    private:
        vector <Produto*> produtos; // vetor que armazena todos os produtos
    public:
        string minusculo(string s){ //função para transformar em minúsculo
            for(char &c : s){
                c = tolower(c);
            }
            return s;
        }
        int pesquisar(string nome){ 
            vector<int> encontrados; // Vetor que armazena os índices dos produtos que possuem o nome pesquisado
            for(int i = 0; i< produtos.size(); i++){
                if (minusculo(produtos[i]->getNome()) == minusculo(nome)){ // Verifica se o nome do produto atual é igual ao nome buscado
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
                cin >> escolha;
                if(escolha >= 0 && escolha < produtos.size()){
                    return escolha;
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
            // Troca vírgula por ponto
            for(char &c : entrada){
                if(c == ','){
                    c = '.';
                }
            }
            // Converte para float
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
                //cin.ignore();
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
                cout << "Operação cancelada ou produto não encontrado.\n";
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
                produtos.erase(produtos.begin() + i);// remove do vetor
                cout << "Removido com sucesso!\n";
            } else {
                cout << "Produto não encontrado ou indice invalido.\n";
            }
        }
        void relatorio(){
            cout << "\n=== RELATORIO DE ESTOQUE ===\n";
            cout << "Total de tipos de produtos cadastrados: "<< produtos.size()<<"\n";

            int totalItens = 0;
            float valorTotalEstoque = 0.0;

            for(auto p : produtos){ // percorre vetor
                totalItens += p->getQuantidade();
                valorTotalEstoque += (p->getPreco() * p->getQuantidade());
            }
            cout << "Total de itens fisicos no estoque: "<< totalItens<<"\n";
            cout << "Valor financeiro total do estoque: "<< valorTotalEstoque<<"\n";
            cout << "==============================\n"; 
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
                cout << "Nenhum arquivo de dados encontrado. Iniciando sistema vazio.\n";
                return;
            }
            string tipo, nome, catNome;
            string tempPreco, tempQtd;
            bool diet;
            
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