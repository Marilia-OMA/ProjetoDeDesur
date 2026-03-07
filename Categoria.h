#ifndef CATEGORIA_H
#define CATEGORIA_H

#include <string>
using namespace std;

class Categoria{
    private:
        string nome;
    public:
        Categoria(){}

        Categoria(string n){
            nome = n;
        }
        void setNome(string n){
            nome = n;
        }
        string getNome(){
            return nome;
        }
};

#endif