#include <iostream>
#include <string>
#include <fstream>
#include "Categoria.h"

#pragma once

using namespace std;

class Produto{
    protected:
        string nome; // aqui tbm é composição tecnicamente mas n conta
        float preco;
        int quantidade;
        Categoria categoria; // composição
    public:
        Produto() {}

        Produto(string n, float p, int q, Categoria c){
            nome = n;
            preco = p;
            quantidade = q;
            categoria = c;
        }

        void setNome(string n){
            nome = n;
        }

        void setPreco(float p){
            preco = p;
        }

        void setQuantidade(int q){
            quantidade = q;
        }

        void setCategoria(Categoria c){
            categoria = c;
        }

        string getNome(){
            return nome;
        }

        float getPreco(){
            return preco;
        }

        int getQuantidade(){
            return quantidade;
        }

        Categoria getCategoria(){
            return categoria;
        }

        virtual void exibir(){ //classe a ser sobrescrita
            cout <<"Nome: "<< nome << endl;
            cout <<"Preco: "<< preco << endl;
            cout <<"Quantidade: "<< quantidade << endl;
            cout <<"Categoria: " << categoria.getNome()/*vai pegar o nome de categoria*/ << endl;
        }

        virtual string getTipo(){
            return "Produto";
        } // retornar a classe q estamos usando
        
        virtual void salvarDados(ofstream& arq) {/*o "&" indica a posição do arquivo (passagem por referencia),
            se não usassemos ele criaria uma cópia do arquivo)*/
            arq << getTipo() << ";" << nome << ";" << preco << ";" << quantidade << ";" << categoria.getNome() << ";";
            // aqui ele escreve os dados no dados txt por isso usa "arq" q criamos ao inves do cout
        }
        virtual ~Produto() {} // destrutor, já q estamos usando ponteiro para evitar vazamento de memória ;)

};